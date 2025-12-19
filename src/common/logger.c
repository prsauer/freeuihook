/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#include "logger.h"
#include <stdarg.h>
#include <stdio.h>

static logger_t user_logger = NULL;

void hook_set_logger_proc(logger_t logger_proc) {
    user_logger = logger_proc;
}

void logger_proc(unsigned int level, const char *format, ...) {
    if (user_logger != NULL) {
        va_list args;
        va_start(args, format);

        /* Forward to user logger with format string and args */
        char buffer[1024];
        vsnprintf(buffer, sizeof(buffer), format, args);
        user_logger(level, "%s", buffer);

        va_end(args);
    }
}
