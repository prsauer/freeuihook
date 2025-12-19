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

static int post_keyboard_event(const keyboard_event_data *kbd, event_type type);
static int post_mouse_button_event(const mouse_event_data *mouse, event_type type);
static int post_mouse_move_event(const mouse_event_data *mouse);
static int post_mouse_wheel_event(const mouse_wheel_event_data *wheel);

int hook_post_event(uiohook_event *event) {
    if (event == NULL) {
        return UIOHOOK_FAILURE;
    }

    switch (event->type) {
        case EVENT_KEY_PRESSED:
        case EVENT_KEY_RELEASED:
        case EVENT_KEY_TYPED:
            return post_keyboard_event(&event->data.keyboard, event->type);

        case EVENT_MOUSE_PRESSED:
        case EVENT_MOUSE_RELEASED:
        case EVENT_MOUSE_CLICKED:
            return post_mouse_button_event(&event->data.mouse, event->type);

        case EVENT_MOUSE_MOVED:
        case EVENT_MOUSE_DRAGGED:
            return post_mouse_move_event(&event->data.mouse);

        case EVENT_MOUSE_WHEEL:
            return post_mouse_wheel_event(&event->data.wheel);

        default:
            logger_proc(LOG_LEVEL_WARN, "Unsupported event type for posting: %d", event->type);
            return UIOHOOK_FAILURE;
    }
}

static int post_keyboard_event(const keyboard_event_data *kbd, event_type type) {
    if (kbd == NULL) {
        return UIOHOOK_FAILURE;
    }

    DWORD vk_code = virtual_to_keycode(kbd->keycode);
    if (vk_code == 0) {
        logger_proc(LOG_LEVEL_WARN, "Unknown virtual keycode: %d", kbd->keycode);
        return UIOHOOK_FAILURE;
    }

    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = (WORD)vk_code;
    input.ki.wScan = (WORD)MapVirtualKey(vk_code, MAPVK_VK_TO_VSC);
    input.ki.dwFlags = 0;

    /* Set KEYEVENTF_EXTENDEDKEY for extended keys */
    switch (kbd->keycode) {
        case VC_CONTROL_R:
        case VC_ALT_R:
        case VC_META_R:
        case VC_INSERT:
        case VC_DELETE:
        case VC_HOME:
        case VC_END:
        case VC_PAGE_UP:
        case VC_PAGE_DOWN:
        case VC_UP:
        case VC_DOWN:
        case VC_LEFT:
        case VC_RIGHT:
        case VC_KP_DIVIDE:
        case VC_KP_ENTER:
            input.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
            break;
    }

    /* Set KEYEVENTF_KEYUP for key release */
    if (type == EVENT_KEY_RELEASED) {
        input.ki.dwFlags |= KEYEVENTF_KEYUP;
    }

    UINT result = SendInput(1, &input, sizeof(INPUT));
    if (result != 1) {
        logger_proc(LOG_LEVEL_ERROR, "SendInput failed for keyboard event: %ld", GetLastError());
        return UIOHOOK_FAILURE;
    }

    return UIOHOOK_SUCCESS;
}

static int post_mouse_button_event(const mouse_event_data *mouse, event_type type) {
    if (mouse == NULL) {
        return UIOHOOK_FAILURE;
    }

    INPUT input = {0};
    input.type = INPUT_MOUSE;

    /* Determine mouse button flag */
    DWORD down_flag = 0;
    DWORD up_flag = 0;

    switch (mouse->button) {
        case MOUSE_BUTTON1:
            down_flag = MOUSEEVENTF_LEFTDOWN;
            up_flag = MOUSEEVENTF_LEFTUP;
            break;
        case MOUSE_BUTTON2:
            down_flag = MOUSEEVENTF_RIGHTDOWN;
            up_flag = MOUSEEVENTF_RIGHTUP;
            break;
        case MOUSE_BUTTON3:
            down_flag = MOUSEEVENTF_MIDDLEDOWN;
            up_flag = MOUSEEVENTF_MIDDLEUP;
            break;
        case MOUSE_BUTTON4:
        case MOUSE_BUTTON5:
            down_flag = MOUSEEVENTF_XDOWN;
            up_flag = MOUSEEVENTF_XUP;
            input.mi.mouseData = (mouse->button == MOUSE_BUTTON4) ? XBUTTON1 : XBUTTON2;
            break;
        default:
            logger_proc(LOG_LEVEL_WARN, "Unknown mouse button: %d", mouse->button);
            return UIOHOOK_FAILURE;
    }

    /* Set the appropriate flag based on event type */
    if (type == EVENT_MOUSE_PRESSED) {
        input.mi.dwFlags = down_flag;
    } else if (type == EVENT_MOUSE_RELEASED) {
        input.mi.dwFlags = up_flag;
    } else if (type == EVENT_MOUSE_CLICKED) {
        /* For click events, send both down and up */
        input.mi.dwFlags = down_flag;
        UINT result = SendInput(1, &input, sizeof(INPUT));
        if (result != 1) {
            logger_proc(LOG_LEVEL_ERROR, "SendInput failed for mouse down: %ld", GetLastError());
            return UIOHOOK_FAILURE;
        }

        Sleep(10);  /* Small delay between down and up */

        input.mi.dwFlags = up_flag;
        result = SendInput(1, &input, sizeof(INPUT));
        if (result != 1) {
            logger_proc(LOG_LEVEL_ERROR, "SendInput failed for mouse up: %ld", GetLastError());
            return UIOHOOK_FAILURE;
        }
        return UIOHOOK_SUCCESS;
    }

    UINT result = SendInput(1, &input, sizeof(INPUT));
    if (result != 1) {
        logger_proc(LOG_LEVEL_ERROR, "SendInput failed for mouse button: %ld", GetLastError());
        return UIOHOOK_FAILURE;
    }

    return UIOHOOK_SUCCESS;
}

static int post_mouse_move_event(const mouse_event_data *mouse) {
    if (mouse == NULL) {
        return UIOHOOK_FAILURE;
    }

    INPUT input = {0};
    input.type = INPUT_MOUSE;

    /* Convert screen coordinates to absolute coordinates */
    int screen_width = GetSystemMetrics(SM_CXSCREEN);
    int screen_height = GetSystemMetrics(SM_CYSCREEN);

    input.mi.dx = (mouse->x * 65536) / screen_width;
    input.mi.dy = (mouse->y * 65536) / screen_height;
    input.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;

    UINT result = SendInput(1, &input, sizeof(INPUT));
    if (result != 1) {
        logger_proc(LOG_LEVEL_ERROR, "SendInput failed for mouse move: %ld", GetLastError());
        return UIOHOOK_FAILURE;
    }

    return UIOHOOK_SUCCESS;
}

static int post_mouse_wheel_event(const mouse_wheel_event_data *wheel) {
    if (wheel == NULL) {
        return UIOHOOK_FAILURE;
    }

    INPUT input = {0};
    input.type = INPUT_MOUSE;

    if (wheel->type == WHEEL_VERTICAL) {
        input.mi.dwFlags = MOUSEEVENTF_WHEEL;
    } else if (wheel->type == WHEEL_HORIZONTAL) {
        input.mi.dwFlags = MOUSEEVENTF_HWHEEL;
    } else {
        logger_proc(LOG_LEVEL_WARN, "Unknown wheel type: %d", wheel->type);
        return UIOHOOK_FAILURE;
    }

    /* Convert rotation to wheel delta */
    input.mi.mouseData = wheel->rotation * WHEEL_DELTA;

    UINT result = SendInput(1, &input, sizeof(INPUT));
    if (result != 1) {
        logger_proc(LOG_LEVEL_ERROR, "SendInput failed for mouse wheel: %ld", GetLastError());
        return UIOHOOK_FAILURE;
    }

    return UIOHOOK_SUCCESS;
}
