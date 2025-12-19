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

int main(void) {
    printf("freeuiohook Demo - System Properties\n");
    printf("=====================================\n\n");

    /* Keyboard properties */
    printf("Keyboard Properties:\n");
    printf("-------------------\n");

    long int repeat_rate = hook_get_auto_repeat_rate();
    if (repeat_rate >= 0) {
        printf("  Auto-repeat rate:  %ld ms\n", repeat_rate);
    } else {
        printf("  Auto-repeat rate:  (failed to retrieve)\n");
    }

    long int repeat_delay = hook_get_auto_repeat_delay();
    if (repeat_delay >= 0) {
        printf("  Auto-repeat delay: %ld ms\n", repeat_delay);
    } else {
        printf("  Auto-repeat delay: (failed to retrieve)\n");
    }

    printf("\n");

    /* Mouse properties */
    printf("Mouse Properties:\n");
    printf("----------------\n");

    long int acceleration_multiplier = hook_get_pointer_acceleration_multiplier();
    if (acceleration_multiplier >= 0) {
        printf("  Acceleration multiplier: %ld\n", acceleration_multiplier);
    } else {
        printf("  Acceleration multiplier: (failed to retrieve)\n");
    }

    long int acceleration_threshold = hook_get_pointer_acceleration_threshold();
    if (acceleration_threshold >= 0) {
        printf("  Acceleration threshold:  %ld pixels\n", acceleration_threshold);
    } else {
        printf("  Acceleration threshold:  (failed to retrieve)\n");
    }

    long int sensitivity = hook_get_pointer_sensitivity();
    if (sensitivity >= 0) {
        printf("  Pointer sensitivity:     %ld\n", sensitivity);
    } else {
        printf("  Pointer sensitivity:     (failed to retrieve)\n");
    }

    long int multi_click_time = hook_get_multi_click_time();
    if (multi_click_time >= 0) {
        printf("  Multi-click time:        %ld ms\n", multi_click_time);
    } else {
        printf("  Multi-click time:        (failed to retrieve)\n");
    }

    printf("\n");

    return 0;
}
