/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef _UIOHOOK_INPUT_HELPER_H
#define _UIOHOOK_INPUT_HELPER_H

#include <uiohook/uiohook.h>
#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Convert Windows virtual key code to platform-independent virtual key code
 *
 * @param vk_code Windows VK_* code
 * @param scan_code Scan code
 * @param extended True if extended key flag is set
 * @return Platform-independent VC_* code
 */
uint16_t keycode_to_virtual(DWORD vk_code, DWORD scan_code, bool extended);

/**
 * Convert platform-independent virtual key code to Windows virtual key code
 *
 * @param vc_code Platform-independent VC_* code
 * @return Windows VK_* code
 */
DWORD virtual_to_keycode(uint16_t vc_code);

/**
 * Get current modifier state
 *
 * Checks the current state of modifier keys (Shift, Ctrl, Alt, etc.)
 * and returns the appropriate mask.
 *
 * @return Modifier mask (MASK_*)
 */
uint16_t get_modifiers(void);

/**
 * Convert virtual key to Unicode character
 *
 * @param vk_code Windows VK_* code
 * @param scan_code Scan code
 * @return Unicode character, or 0 if no character
 */
uint16_t vkey_to_unicode(DWORD vk_code, DWORD scan_code);

#ifdef __cplusplus
}
#endif

#endif /* _UIOHOOK_INPUT_HELPER_H */
