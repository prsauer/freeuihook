/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef _UIOHOOK_H
#define _UIOHOOK_H

#include "events.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Version information
 */
#define UIOHOOK_VERSION_MAJOR 1
#define UIOHOOK_VERSION_MINOR 0
#define UIOHOOK_VERSION_PATCH 0

/**
 * Return codes
 */
typedef enum {
    UIOHOOK_SUCCESS = 0,
    UIOHOOK_ERROR_OUT_OF_MEMORY,
    UIOHOOK_ERROR_X_OPEN_DISPLAY,
    UIOHOOK_ERROR_X_RECORD_NOT_FOUND,
    UIOHOOK_ERROR_X_RECORD_ALLOC_RANGE,
    UIOHOOK_ERROR_X_RECORD_CREATE_CONTEXT,
    UIOHOOK_ERROR_X_RECORD_ENABLE_CONTEXT,
    UIOHOOK_ERROR_X_RECORD_GET_CONTEXT,
    UIOHOOK_ERROR_SET_WINDOWS_HOOK_EX,
    UIOHOOK_ERROR_GET_MODULE_HANDLE,
    UIOHOOK_ERROR_CREATE_EVENT_PORT,
    UIOHOOK_ERROR_CREATE_RUN_LOOP_SOURCE,
    UIOHOOK_ERROR_GET_RUNLOOP,
    UIOHOOK_ERROR_CREATE_OBSERVER,
    UIOHOOK_FAILURE
} uiohook_status;

/**
 * Logger level
 */
typedef enum {
    LOG_LEVEL_DEBUG = 1,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR
} log_level;

/**
 * Logger callback type
 *
 * @param level Log level
 * @param format Printf-style format string
 * @param ... Format arguments
 */
typedef void (*logger_t)(unsigned int level, const char *format, ...);

/**
 * Dispatch callback type
 *
 * Called for each captured event. Return true to consume the event
 * (prevent it from propagating to other applications), or false to
 * allow normal event propagation.
 *
 * @param event Pointer to the event structure
 * @return true to consume event, false to propagate
 */
typedef bool (*dispatcher_t)(uiohook_event *event);

/**
 * Set the logger callback function.
 *
 * The logger callback will be called for all log messages generated
 * by the library. If no logger is set, log messages are discarded.
 *
 * @param logger_proc Function pointer to logger callback, or NULL to disable logging
 */
void hook_set_logger_proc(logger_t logger_proc);

/**
 * Set the event dispatch callback function.
 *
 * The dispatch callback will be called for each captured event.
 * Note: The callback is executed on the hook thread, not the main thread.
 *
 * @param dispatch_proc Function pointer to dispatch callback
 */
void hook_set_dispatch_proc(dispatcher_t dispatch_proc);

/**
 * Start the hook and begin capturing events.
 *
 * This function blocks until hook_stop() is called from another thread
 * (typically from within the dispatch callback or a signal handler).
 *
 * Note: On Windows, this runs a message loop. On other platforms, the
 * implementation may vary.
 *
 * @return UIOHOOK_SUCCESS on success, error code otherwise
 */
int hook_run(void);

/**
 * Stop the hook and event capture.
 *
 * This function signals the hook to stop and causes hook_run() to return.
 * It is safe to call this from the dispatch callback or another thread.
 *
 * @return UIOHOOK_SUCCESS on success, error code otherwise
 */
int hook_stop(void);

/**
 * Post a synthetic event (simulate input).
 *
 * Injects a keyboard, mouse, or wheel event as if it came from the user.
 *
 * @param event Pointer to event to post
 * @return UIOHOOK_SUCCESS on success, error code otherwise
 */
int hook_post_event(uiohook_event *event);

/**
 * Get keyboard auto-repeat rate.
 *
 * Returns the rate at which a key repeats when held down.
 *
 * @return Auto-repeat rate in milliseconds between repeats, or -1 on error
 */
long int hook_get_auto_repeat_rate(void);

/**
 * Get keyboard auto-repeat delay.
 *
 * Returns the delay before a held key starts repeating.
 *
 * @return Auto-repeat delay in milliseconds, or -1 on error
 */
long int hook_get_auto_repeat_delay(void);

/**
 * Get pointer acceleration multiplier.
 *
 * Returns the pointer acceleration factor applied to mouse movement.
 *
 * @return Pointer acceleration multiplier, or -1 on error
 */
long int hook_get_pointer_acceleration_multiplier(void);

/**
 * Get pointer acceleration threshold.
 *
 * Returns the movement threshold at which pointer acceleration begins.
 *
 * @return Pointer acceleration threshold in pixels, or -1 on error
 */
long int hook_get_pointer_acceleration_threshold(void);

/**
 * Get pointer sensitivity.
 *
 * Returns the pointer sensitivity setting.
 *
 * @return Pointer sensitivity value, or -1 on error
 */
long int hook_get_pointer_sensitivity(void);

/**
 * Get multi-click time (double-click interval).
 *
 * Returns the maximum time between clicks for them to be considered
 * a double-click or multi-click.
 *
 * @return Multi-click time in milliseconds, or -1 on error
 */
long int hook_get_multi_click_time(void);

#ifdef __cplusplus
}
#endif

#endif /* _UIOHOOK_H */
