/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#include <uiohook/uiohook.h>
#include "../common/logger.h"
#include <windows.h>

long int hook_get_auto_repeat_rate(void) {
    DWORD rate = 0;

    if (!SystemParametersInfo(SPI_GETKEYBOARDSPEED, 0, &rate, 0)) {
        logger_proc(LOG_LEVEL_WARN, "Failed to get keyboard repeat rate: %ld", GetLastError());
        return -1;
    }

    /* Windows returns a value from 0 (slow, 2.5 reps/sec) to 31 (fast, 30 reps/sec) */
    /* Convert to milliseconds between repeats */
    /* rate 0 = 400ms, rate 31 = 33ms, linear interpolation */
    long int ms = 400 - ((rate * 367) / 31);
    return ms;
}

long int hook_get_auto_repeat_delay(void) {
    DWORD delay = 0;

    if (!SystemParametersInfo(SPI_GETKEYBOARDDELAY, 0, &delay, 0)) {
        logger_proc(LOG_LEVEL_WARN, "Failed to get keyboard repeat delay: %ld", GetLastError());
        return -1;
    }

    /* Windows returns a value from 0 (250ms) to 3 (1000ms) */
    /* Convert to milliseconds */
    long int ms = 250 + (delay * 250);
    return ms;
}

long int hook_get_pointer_acceleration_multiplier(void) {
    int mouse_params[3];

    if (!SystemParametersInfo(SPI_GETMOUSE, 0, mouse_params, 0)) {
        logger_proc(LOG_LEVEL_WARN, "Failed to get mouse parameters: %ld", GetLastError());
        return -1;
    }

    /* mouse_params[2] contains the acceleration multiplier */
    /* 0 = no acceleration, 1 = 1x, 2 = 2x */
    return (long int)mouse_params[2];
}

long int hook_get_pointer_acceleration_threshold(void) {
    int mouse_params[3];

    if (!SystemParametersInfo(SPI_GETMOUSE, 0, mouse_params, 0)) {
        logger_proc(LOG_LEVEL_WARN, "Failed to get mouse parameters: %ld", GetLastError());
        return -1;
    }

    /* mouse_params[0] contains the first acceleration threshold */
    return (long int)mouse_params[0];
}

long int hook_get_pointer_sensitivity(void) {
    DWORD sensitivity = 0;

    if (!SystemParametersInfo(SPI_GETMOUSESPEED, 0, &sensitivity, 0)) {
        logger_proc(LOG_LEVEL_WARN, "Failed to get mouse speed: %ld", GetLastError());
        return -1;
    }

    /* Windows returns a value from 1 (slowest) to 20 (fastest) */
    /* Default is 10 */
    return (long int)sensitivity;
}

long int hook_get_multi_click_time(void) {
    UINT time = GetDoubleClickTime();

    if (time == 0) {
        logger_proc(LOG_LEVEL_WARN, "Failed to get double-click time");
        return -1;
    }

    return (long int)time;
}
