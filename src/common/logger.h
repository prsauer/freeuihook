/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef _UIOHOOK_LOGGER_H
#define _UIOHOOK_LOGGER_H

#include <uiohook/uiohook.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Internal logging function
 *
 * Uses the registered logger callback if available,
 * otherwise does nothing.
 *
 * @param level Log level
 * @param format Printf-style format string
 * @param ... Format arguments
 */
void logger_proc(unsigned int level, const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif /* _UIOHOOK_LOGGER_H */
