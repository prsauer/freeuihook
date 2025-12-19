/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#include <uiohook/uiohook.h>
#include "input_helper.h"
#include "../common/logger.h"
#include <windows.h>

/* Hook handles */
static HHOOK keyboard_hook = NULL;
static HHOOK mouse_hook = NULL;

/* Hook state */
static volatile bool hook_running = false;
static dispatcher_t dispatch_proc = NULL;

/* Critical section for thread safety */
static CRITICAL_SECTION hook_control_lock;
static bool lock_initialized = false;

/* Forward declarations */
static LRESULT CALLBACK keyboard_hook_proc(int nCode, WPARAM wParam, LPARAM lParam);
static LRESULT CALLBACK mouse_hook_proc(int nCode, WPARAM wParam, LPARAM lParam);
static void dispatch_event(uiohook_event *event);

void hook_set_dispatch_proc(dispatcher_t proc) {
    dispatch_proc = proc;
}

static void dispatch_event(uiohook_event *event) {
    if (dispatch_proc != NULL && event != NULL) {
        dispatch_proc(event);
    }
}

static LRESULT CALLBACK keyboard_hook_proc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        KBDLLHOOKSTRUCT *kbd = (KBDLLHOOKSTRUCT *)lParam;
        uiohook_event event = {0};

        /* Determine event type */
        switch (wParam) {
            case WM_KEYDOWN:
            case WM_SYSKEYDOWN:
                event.type = EVENT_KEY_PRESSED;
                break;
            case WM_KEYUP:
            case WM_SYSKEYUP:
                event.type = EVENT_KEY_RELEASED;
                break;
            default:
                return CallNextHookEx(keyboard_hook, nCode, wParam, lParam);
        }

        /* Fill in event data */
        event.time = GetTickCount64();
        event.mask = get_modifiers();

        bool extended = (kbd->flags & LLKHF_EXTENDED) != 0;
        event.data.keyboard.keycode = keycode_to_virtual(kbd->vkCode, kbd->scanCode, extended);
        event.data.keyboard.rawcode = (uint16_t)kbd->vkCode;
        event.data.keyboard.keychar = 0;

        /* For key pressed events, try to get the character */
        if (event.type == EVENT_KEY_PRESSED) {
            uint16_t ch = vkey_to_unicode(kbd->vkCode, kbd->scanCode);
            if (ch != 0) {
                /* Dispatch KEY_TYPED event */
                uiohook_event typed_event = event;
                typed_event.type = EVENT_KEY_TYPED;
                typed_event.data.keyboard.keychar = ch;
                dispatch_event(&typed_event);
            }
        }

        /* Dispatch the key pressed/released event */
        bool consumed = false;
        if (dispatch_proc != NULL) {
            consumed = dispatch_proc(&event);
        }

        if (consumed) {
            return 1;  /* Consume event */
        }
    }

    return CallNextHookEx(keyboard_hook, nCode, wParam, lParam);
}

static LRESULT CALLBACK mouse_hook_proc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        MSLLHOOKSTRUCT *mouse = (MSLLHOOKSTRUCT *)lParam;
        uiohook_event event = {0};

        /* Determine event type */
        switch (wParam) {
            case WM_LBUTTONDOWN:
                event.type = EVENT_MOUSE_PRESSED;
                event.data.mouse.button = MOUSE_BUTTON1;
                event.data.mouse.clicks = 1;
                break;
            case WM_LBUTTONUP:
                event.type = EVENT_MOUSE_RELEASED;
                event.data.mouse.button = MOUSE_BUTTON1;
                event.data.mouse.clicks = 1;
                break;
            case WM_RBUTTONDOWN:
                event.type = EVENT_MOUSE_PRESSED;
                event.data.mouse.button = MOUSE_BUTTON2;
                event.data.mouse.clicks = 1;
                break;
            case WM_RBUTTONUP:
                event.type = EVENT_MOUSE_RELEASED;
                event.data.mouse.button = MOUSE_BUTTON2;
                event.data.mouse.clicks = 1;
                break;
            case WM_MBUTTONDOWN:
                event.type = EVENT_MOUSE_PRESSED;
                event.data.mouse.button = MOUSE_BUTTON3;
                event.data.mouse.clicks = 1;
                break;
            case WM_MBUTTONUP:
                event.type = EVENT_MOUSE_RELEASED;
                event.data.mouse.button = MOUSE_BUTTON3;
                event.data.mouse.clicks = 1;
                break;
            case WM_XBUTTONDOWN:
                event.type = EVENT_MOUSE_PRESSED;
                event.data.mouse.button = (HIWORD(mouse->mouseData) == XBUTTON1) ? MOUSE_BUTTON4 : MOUSE_BUTTON5;
                event.data.mouse.clicks = 1;
                break;
            case WM_XBUTTONUP:
                event.type = EVENT_MOUSE_RELEASED;
                event.data.mouse.button = (HIWORD(mouse->mouseData) == XBUTTON1) ? MOUSE_BUTTON4 : MOUSE_BUTTON5;
                event.data.mouse.clicks = 1;
                break;
            case WM_MOUSEMOVE:
                event.type = EVENT_MOUSE_MOVED;
                break;
            case WM_MOUSEWHEEL: {
                event.type = EVENT_MOUSE_WHEEL;
                event.data.wheel.type = WHEEL_VERTICAL;
                short delta = (short)HIWORD(mouse->mouseData);
                event.data.wheel.rotation = delta / WHEEL_DELTA;
                event.data.wheel.direction = (delta > 0) ? 1 : -1;
                event.data.wheel.delta = delta;
                event.data.wheel.x = (int16_t)mouse->pt.x;
                event.data.wheel.y = (int16_t)mouse->pt.y;
                event.time = GetTickCount64();
                event.mask = get_modifiers();

                bool consumed = false;
                if (dispatch_proc != NULL) {
                    consumed = dispatch_proc(&event);
                }
                return consumed ? 1 : CallNextHookEx(mouse_hook, nCode, wParam, lParam);
            }
            case WM_MOUSEHWHEEL: {
                event.type = EVENT_MOUSE_WHEEL;
                event.data.wheel.type = WHEEL_HORIZONTAL;
                short delta = (short)HIWORD(mouse->mouseData);
                event.data.wheel.rotation = delta / WHEEL_DELTA;
                event.data.wheel.direction = (delta > 0) ? 1 : -1;
                event.data.wheel.delta = delta;
                event.data.wheel.x = (int16_t)mouse->pt.x;
                event.data.wheel.y = (int16_t)mouse->pt.y;
                event.time = GetTickCount64();
                event.mask = get_modifiers();

                bool consumed = false;
                if (dispatch_proc != NULL) {
                    consumed = dispatch_proc(&event);
                }
                return consumed ? 1 : CallNextHookEx(mouse_hook, nCode, wParam, lParam);
            }
            default:
                return CallNextHookEx(mouse_hook, nCode, wParam, lParam);
        }

        /* Fill in common event data for non-wheel events */
        if (wParam != WM_MOUSEWHEEL && wParam != WM_MOUSEHWHEEL) {
            event.time = GetTickCount64();
            event.mask = get_modifiers();
            event.data.mouse.x = (int16_t)mouse->pt.x;
            event.data.mouse.y = (int16_t)mouse->pt.y;

            /* Dispatch the event */
            bool consumed = false;
            if (dispatch_proc != NULL) {
                consumed = dispatch_proc(&event);
            }

            if (consumed) {
                return 1;  /* Consume event */
            }
        }
    }

    return CallNextHookEx(mouse_hook, nCode, wParam, lParam);
}

int hook_run(void) {
    logger_proc(LOG_LEVEL_INFO, "Starting hook");

    /* Initialize critical section */
    if (!lock_initialized) {
        InitializeCriticalSection(&hook_control_lock);
        lock_initialized = true;
    }

    EnterCriticalSection(&hook_control_lock);

    if (hook_running) {
        LeaveCriticalSection(&hook_control_lock);
        logger_proc(LOG_LEVEL_WARN, "Hook is already running");
        return UIOHOOK_FAILURE;
    }

    /* Install hooks */
    keyboard_hook = SetWindowsHookEx(WH_KEYBOARD_LL, keyboard_hook_proc, NULL, 0);
    if (keyboard_hook == NULL) {
        LeaveCriticalSection(&hook_control_lock);
        logger_proc(LOG_LEVEL_ERROR, "Failed to install keyboard hook: %ld", GetLastError());
        return UIOHOOK_ERROR_SET_WINDOWS_HOOK_EX;
    }

    mouse_hook = SetWindowsHookEx(WH_MOUSE_LL, mouse_hook_proc, NULL, 0);
    if (mouse_hook == NULL) {
        UnhookWindowsHookEx(keyboard_hook);
        keyboard_hook = NULL;
        LeaveCriticalSection(&hook_control_lock);
        logger_proc(LOG_LEVEL_ERROR, "Failed to install mouse hook: %ld", GetLastError());
        return UIOHOOK_ERROR_SET_WINDOWS_HOOK_EX;
    }

    hook_running = true;
    LeaveCriticalSection(&hook_control_lock);

    /* Dispatch hook enabled event */
    uiohook_event event = {0};
    event.type = EVENT_HOOK_ENABLED;
    event.time = GetTickCount64();
    dispatch_event(&event);

    logger_proc(LOG_LEVEL_INFO, "Hook installed successfully");

    /* Run message loop */
    MSG msg;
    int status = UIOHOOK_SUCCESS;
    while (hook_running && GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    /* Cleanup */
    EnterCriticalSection(&hook_control_lock);

    if (keyboard_hook != NULL) {
        UnhookWindowsHookEx(keyboard_hook);
        keyboard_hook = NULL;
    }
    if (mouse_hook != NULL) {
        UnhookWindowsHookEx(mouse_hook);
        mouse_hook = NULL;
    }

    hook_running = false;
    LeaveCriticalSection(&hook_control_lock);

    /* Dispatch hook disabled event */
    event.type = EVENT_HOOK_DISABLED;
    event.time = GetTickCount64();
    dispatch_event(&event);

    logger_proc(LOG_LEVEL_INFO, "Hook stopped");

    return status;
}

int hook_stop(void) {
    logger_proc(LOG_LEVEL_INFO, "Stopping hook");

    if (!lock_initialized) {
        return UIOHOOK_FAILURE;
    }

    EnterCriticalSection(&hook_control_lock);

    if (!hook_running) {
        LeaveCriticalSection(&hook_control_lock);
        logger_proc(LOG_LEVEL_WARN, "Hook is not running");
        return UIOHOOK_FAILURE;
    }

    hook_running = false;
    LeaveCriticalSection(&hook_control_lock);

    /* Post quit message to stop the message loop */
    PostQuitMessage(0);

    return UIOHOOK_SUCCESS;
}
