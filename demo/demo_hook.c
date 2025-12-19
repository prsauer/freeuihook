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
#include <stdarg.h>
#include <stdbool.h>

void logger(unsigned int level, const char *format, ...) {
    const char *level_str;
    switch (level) {
        case LOG_LEVEL_DEBUG: level_str = "DEBUG"; break;
        case LOG_LEVEL_INFO:  level_str = "INFO "; break;
        case LOG_LEVEL_WARN:  level_str = "WARN "; break;
        case LOG_LEVEL_ERROR: level_str = "ERROR"; break;
        default:              level_str = "UNKNOWN"; break;
    }

    va_list args;
    va_start(args, format);
    printf("[%s] ", level_str);
    vprintf(format, args);
    printf("\n");
    va_end(args);
}

const char *event_type_to_string(event_type type) {
    switch (type) {
        case EVENT_HOOK_ENABLED: return "HOOK_ENABLED";
        case EVENT_HOOK_DISABLED: return "HOOK_DISABLED";
        case EVENT_KEY_PRESSED: return "KEY_PRESSED";
        case EVENT_KEY_RELEASED: return "KEY_RELEASED";
        case EVENT_KEY_TYPED: return "KEY_TYPED";
        case EVENT_MOUSE_PRESSED: return "MOUSE_PRESSED";
        case EVENT_MOUSE_RELEASED: return "MOUSE_RELEASED";
        case EVENT_MOUSE_CLICKED: return "MOUSE_CLICKED";
        case EVENT_MOUSE_MOVED: return "MOUSE_MOVED";
        case EVENT_MOUSE_DRAGGED: return "MOUSE_DRAGGED";
        case EVENT_MOUSE_WHEEL: return "MOUSE_WHEEL";
        default: return "UNKNOWN";
    }
}

bool dispatcher(uiohook_event *event) {
    switch (event->type) {
        case EVENT_HOOK_ENABLED:
            printf("\n=== Hook enabled ===\n\n");
            break;

        case EVENT_HOOK_DISABLED:
            printf("\n=== Hook disabled ===\n\n");
            break;

        case EVENT_KEY_PRESSED:
        case EVENT_KEY_RELEASED:
            printf("[%s] keycode=%d (0x%04X), rawcode=%d, char=%c\n",
                   event_type_to_string(event->type),
                   event->data.keyboard.keycode,
                   event->data.keyboard.keycode,
                   event->data.keyboard.rawcode,
                   event->data.keyboard.keychar ? event->data.keyboard.keychar : ' ');

            /* Exit on ESC key */
            if (event->type == EVENT_KEY_PRESSED && event->data.keyboard.keycode == VC_ESCAPE) {
                printf("\nESC pressed, stopping hook...\n");
                hook_stop();
            }
            break;

        case EVENT_KEY_TYPED:
            printf("[KEY_TYPED] char='%c' (0x%04X)\n",
                   event->data.keyboard.keychar,
                   event->data.keyboard.keychar);
            break;

        case EVENT_MOUSE_PRESSED:
        case EVENT_MOUSE_RELEASED:
        case EVENT_MOUSE_CLICKED:
            printf("[%s] button=%d, clicks=%d, x=%d, y=%d\n",
                   event_type_to_string(event->type),
                   event->data.mouse.button,
                   event->data.mouse.clicks,
                   event->data.mouse.x,
                   event->data.mouse.y);
            break;

        case EVENT_MOUSE_MOVED:
        case EVENT_MOUSE_DRAGGED:
            /* Only print every 10th move event to avoid spam */
            static int move_count = 0;
            if (++move_count % 10 == 0) {
                printf("[%s] x=%d, y=%d\n",
                       event_type_to_string(event->type),
                       event->data.mouse.x,
                       event->data.mouse.y);
            }
            break;

        case EVENT_MOUSE_WHEEL:
            printf("[MOUSE_WHEEL] type=%s, rotation=%d, direction=%d, x=%d, y=%d\n",
                   event->data.wheel.type == WHEEL_VERTICAL ? "VERTICAL" : "HORIZONTAL",
                   event->data.wheel.rotation,
                   event->data.wheel.direction,
                   event->data.wheel.x,
                   event->data.wheel.y);
            break;
    }

    return false;  /* Don't consume events */
}

int main(void) {
    printf("freeuiohook Demo - Basic Hook\n");
    printf("==============================\n\n");
    printf("This demo will capture and display all keyboard and mouse events.\n");
    printf("Press ESC to stop the hook and exit.\n\n");

    /* Set logger and dispatcher */
    hook_set_logger_proc(logger);
    hook_set_dispatch_proc(dispatcher);

    /* Run the hook (blocks until hook_stop() is called) */
    int status = hook_run();

    if (status != UIOHOOK_SUCCESS) {
        fprintf(stderr, "Error: Failed to run hook, status=%d\n", status);
        return 1;
    }

    printf("Hook exited successfully.\n");
    return 0;
}
