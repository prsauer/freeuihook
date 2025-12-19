/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef _UIOHOOK_EVENT_QUEUE_H
#define _UIOHOOK_EVENT_QUEUE_H

#include <uiohook/uiohook.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialize the event queue
 *
 * @return true on success, false on failure
 */
bool event_queue_init(void);

/**
 * Destroy the event queue and free resources
 */
void event_queue_destroy(void);

/**
 * Push an event onto the queue
 *
 * Thread-safe. Can be called from any thread.
 *
 * @param event Pointer to event to push
 * @return true on success, false if queue is full
 */
bool event_queue_push(const uiohook_event *event);

/**
 * Pop an event from the queue
 *
 * Thread-safe. Can be called from any thread.
 *
 * @param event Pointer to store popped event
 * @return true if event was popped, false if queue is empty
 */
bool event_queue_pop(uiohook_event *event);

/**
 * Check if queue is empty
 *
 * @return true if empty, false otherwise
 */
bool event_queue_is_empty(void);

#ifdef __cplusplus
}
#endif

#endif /* _UIOHOOK_EVENT_QUEUE_H */
