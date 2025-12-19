/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#include "event_queue.h"
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#endif

#define QUEUE_SIZE 256

typedef struct {
    uiohook_event events[QUEUE_SIZE];
    int head;
    int tail;
    int count;
#ifdef _WIN32
    CRITICAL_SECTION lock;
#else
    pthread_mutex_t lock;
#endif
} event_queue_t;

static event_queue_t queue = { .head = 0, .tail = 0, .count = 0 };
static bool initialized = false;

bool event_queue_init(void) {
    if (initialized) {
        return true;
    }

#ifdef _WIN32
    InitializeCriticalSection(&queue.lock);
#else
    if (pthread_mutex_init(&queue.lock, NULL) != 0) {
        return false;
    }
#endif

    queue.head = 0;
    queue.tail = 0;
    queue.count = 0;
    initialized = true;

    return true;
}

void event_queue_destroy(void) {
    if (!initialized) {
        return;
    }

#ifdef _WIN32
    DeleteCriticalSection(&queue.lock);
#else
    pthread_mutex_destroy(&queue.lock);
#endif

    initialized = false;
}

bool event_queue_push(const uiohook_event *event) {
    if (!initialized || event == NULL) {
        return false;
    }

#ifdef _WIN32
    EnterCriticalSection(&queue.lock);
#else
    pthread_mutex_lock(&queue.lock);
#endif

    bool result = false;
    if (queue.count < QUEUE_SIZE) {
        memcpy(&queue.events[queue.tail], event, sizeof(uiohook_event));
        queue.tail = (queue.tail + 1) % QUEUE_SIZE;
        queue.count++;
        result = true;
    }

#ifdef _WIN32
    LeaveCriticalSection(&queue.lock);
#else
    pthread_mutex_unlock(&queue.lock);
#endif

    return result;
}

bool event_queue_pop(uiohook_event *event) {
    if (!initialized || event == NULL) {
        return false;
    }

#ifdef _WIN32
    EnterCriticalSection(&queue.lock);
#else
    pthread_mutex_lock(&queue.lock);
#endif

    bool result = false;
    if (queue.count > 0) {
        memcpy(event, &queue.events[queue.head], sizeof(uiohook_event));
        queue.head = (queue.head + 1) % QUEUE_SIZE;
        queue.count--;
        result = true;
    }

#ifdef _WIN32
    LeaveCriticalSection(&queue.lock);
#else
    pthread_mutex_unlock(&queue.lock);
#endif

    return result;
}

bool event_queue_is_empty(void) {
    if (!initialized) {
        return true;
    }

#ifdef _WIN32
    EnterCriticalSection(&queue.lock);
#else
    pthread_mutex_lock(&queue.lock);
#endif

    bool empty = (queue.count == 0);

#ifdef _WIN32
    LeaveCriticalSection(&queue.lock);
#else
    pthread_mutex_unlock(&queue.lock);
#endif

    return empty;
}
