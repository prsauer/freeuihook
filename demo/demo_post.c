/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#include <uiohook/uiohook.h>
#include <stdio.h>
#include <windows.h>  /* For Sleep() */

static void post_key(uint16_t keycode, const char *name) {
    uiohook_event event = {0};

    /* Key press */
    event.type = EVENT_KEY_PRESSED;
    event.data.keyboard.keycode = keycode;
    event.time = GetTickCount64();

    printf("Posting %s press...\n", name);
    if (hook_post_event(&event) != UIOHOOK_SUCCESS) {
        fprintf(stderr, "Failed to post %s press\n", name);
        return;
    }

    Sleep(50);  /* Small delay between press and release */

    /* Key release */
    event.type = EVENT_KEY_RELEASED;
    event.time = GetTickCount64();

    printf("Posting %s release...\n", name);
    if (hook_post_event(&event) != UIOHOOK_SUCCESS) {
        fprintf(stderr, "Failed to post %s release\n", name);
        return;
    }

    Sleep(50);  /* Small delay before next key */
}

int main(void) {
    printf("freeuiohook Demo - Event Posting\n");
    printf("=================================\n\n");

    printf("This demo will post synthetic keyboard and mouse events.\n");
    printf("Open a text editor (like Notepad) to see the keyboard events.\n\n");

    printf("Waiting 3 seconds before posting events...\n");
    Sleep(3000);

    /* Post some keyboard events to type "Hello" */
    printf("\n--- Posting keyboard events to type 'Hello' ---\n");
    post_key(VC_SHIFT_L, "Shift");  /* Hold shift for capital H */
    post_key(VC_H, "H");
    post_key(VC_E, "e");
    post_key(VC_L, "l");
    post_key(VC_L, "l");
    post_key(VC_O, "o");
    post_key(VC_SPACE, "Space");

    printf("\n--- Posting mouse events ---\n");

    /* Get current cursor position */
    POINT cursor_pos;
    GetCursorPos(&cursor_pos);

    /* Post mouse movement */
    uiohook_event event = {0};
    event.type = EVENT_MOUSE_MOVED;
    event.data.mouse.x = cursor_pos.x + 100;
    event.data.mouse.y = cursor_pos.y + 100;
    event.time = GetTickCount64();

    printf("Moving mouse to (%d, %d)...\n", event.data.mouse.x, event.data.mouse.y);
    if (hook_post_event(&event) != UIOHOOK_SUCCESS) {
        fprintf(stderr, "Failed to post mouse move\n");
    }

    Sleep(500);

    /* Post mouse click */
    event.type = EVENT_MOUSE_CLICKED;
    event.data.mouse.button = MOUSE_BUTTON1;
    event.data.mouse.clicks = 1;
    event.time = GetTickCount64();

    printf("Clicking left mouse button...\n");
    if (hook_post_event(&event) != UIOHOOK_SUCCESS) {
        fprintf(stderr, "Failed to post mouse click\n");
    }

    Sleep(500);

    /* Post mouse wheel scroll */
    event.type = EVENT_MOUSE_WHEEL;
    event.data.wheel.type = WHEEL_VERTICAL;
    event.data.wheel.rotation = 3;  /* Scroll up 3 notches */
    event.data.wheel.direction = 1;
    event.time = GetTickCount64();

    printf("Scrolling mouse wheel up...\n");
    if (hook_post_event(&event) != UIOHOOK_SUCCESS) {
        fprintf(stderr, "Failed to post mouse wheel\n");
    }

    printf("\nDone posting events.\n");

    return 0;
}
