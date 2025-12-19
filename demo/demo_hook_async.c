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
#include <windows.h>

/* Event queue functions (defined in event_queue.c) */
extern bool event_queue_init(void);
extern void event_queue_destroy(void);
extern bool event_queue_push(const uiohook_event *event);
extern bool event_queue_pop(uiohook_event *event);
extern bool event_queue_is_empty(void);

static volatile bool running = true;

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
    /* Push event to queue for processing in main thread */
    if (!event_queue_push(event)) {
        fprintf(stderr, "Warning: Event queue full, dropping event\n");
    }
    return false;  /* Don't consume events */
}

DWORD WINAPI hook_thread_proc(LPVOID param) {
    (void)param;  /* Unused */

    int status = hook_run();

    if (status != UIOHOOK_SUCCESS) {
        fprintf(stderr, "Error: hook_run() failed with status %d\n", status);
    }

    return status;
}

void process_event(uiohook_event *event) {
    switch (event->type) {
        case EVENT_HOOK_ENABLED:
            printf("\n=== Hook enabled ===\n\n");
            break;

        case EVENT_HOOK_DISABLED:
            printf("\n=== Hook disabled ===\n\n");
            running = false;
            break;

        case EVENT_KEY_PRESSED:
            printf("[%s] keycode=%d (0x%04X)\n",
                   event_type_to_string(event->type),
                   event->data.keyboard.keycode,
                   event->data.keyboard.keycode);

            /* Exit on ESC key */
            if (event->data.keyboard.keycode == VC_ESCAPE) {
                printf("\nESC pressed, stopping hook...\n");
                hook_stop();
            }
            break;

        case EVENT_KEY_RELEASED:
        case EVENT_KEY_TYPED:
            /* Ignore for this demo */
            break;

        case EVENT_MOUSE_PRESSED:
            printf("[%s] button=%d, x=%d, y=%d\n",
                   event_type_to_string(event->type),
                   event->data.mouse.button,
                   event->data.mouse.x,
                   event->data.mouse.y);
            break;

        case EVENT_MOUSE_RELEASED:
        case EVENT_MOUSE_CLICKED:
            /* Ignore for this demo */
            break;

        case EVENT_MOUSE_MOVED:
        case EVENT_MOUSE_DRAGGED:
            /* Ignore mouse movement to avoid spam */
            break;

        case EVENT_MOUSE_WHEEL:
            printf("[MOUSE_WHEEL] type=%s, rotation=%d\n",
                   event->data.wheel.type == WHEEL_VERTICAL ? "VERTICAL" : "HORIZONTAL",
                   event->data.wheel.rotation);
            break;
    }
}

int main(void) {
    printf("freeuiohook Demo - Asynchronous Hook\n");
    printf("=====================================\n\n");
    printf("This demo runs the hook in a separate thread and processes\n");
    printf("events in the main thread using a thread-safe event queue.\n\n");
    printf("Press ESC to stop the hook and exit.\n\n");

    /* Initialize event queue */
    if (!event_queue_init()) {
        fprintf(stderr, "Error: Failed to initialize event queue\n");
        return 1;
    }

    /* Set logger and dispatcher */
    hook_set_logger_proc(logger);
    hook_set_dispatch_proc(dispatcher);

    /* Create hook thread */
    HANDLE hook_thread = CreateThread(NULL, 0, hook_thread_proc, NULL, 0, NULL);
    if (hook_thread == NULL) {
        fprintf(stderr, "Error: Failed to create hook thread\n");
        event_queue_destroy();
        return 1;
    }

    printf("Hook thread started, processing events...\n\n");

    /* Main event processing loop */
    while (running) {
        uiohook_event event;

        /* Process all queued events */
        while (event_queue_pop(&event)) {
            process_event(&event);
        }

        /* Sleep a bit to avoid busy waiting */
        Sleep(10);
    }

    /* Wait for hook thread to finish */
    printf("Waiting for hook thread to finish...\n");
    WaitForSingleObject(hook_thread, INFINITE);
    CloseHandle(hook_thread);

    /* Cleanup */
    event_queue_destroy();

    printf("Hook exited successfully.\n");
    return 0;
}
