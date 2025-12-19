/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#include "input_helper.h"
#include <uiohook/events.h>

/* VK to VC conversion table for simple mappings */
static const struct {
    DWORD vk;
    uint16_t vc;
} vk_to_vc_table[] = {
    /* Function keys */
    { VK_F1, VC_F1 }, { VK_F2, VC_F2 }, { VK_F3, VC_F3 }, { VK_F4, VC_F4 },
    { VK_F5, VC_F5 }, { VK_F6, VC_F6 }, { VK_F7, VC_F7 }, { VK_F8, VC_F8 },
    { VK_F9, VC_F9 }, { VK_F10, VC_F10 }, { VK_F11, VC_F11 }, { VK_F12, VC_F12 },
    { VK_F13, VC_F13 }, { VK_F14, VC_F14 }, { VK_F15, VC_F15 }, { VK_F16, VC_F16 },
    { VK_F17, VC_F17 }, { VK_F18, VC_F18 }, { VK_F19, VC_F19 }, { VK_F20, VC_F20 },
    { VK_F21, VC_F21 }, { VK_F22, VC_F22 }, { VK_F23, VC_F23 }, { VK_F24, VC_F24 },

    /* Numbers */
    { '0', VC_0 }, { '1', VC_1 }, { '2', VC_2 }, { '3', VC_3 }, { '4', VC_4 },
    { '5', VC_5 }, { '6', VC_6 }, { '7', VC_7 }, { '8', VC_8 }, { '9', VC_9 },

    /* Letters */
    { 'A', VC_A }, { 'B', VC_B }, { 'C', VC_C }, { 'D', VC_D }, { 'E', VC_E },
    { 'F', VC_F }, { 'G', VC_G }, { 'H', VC_H }, { 'I', VC_I }, { 'J', VC_J },
    { 'K', VC_K }, { 'L', VC_L }, { 'M', VC_M }, { 'N', VC_N }, { 'O', VC_O },
    { 'P', VC_P }, { 'Q', VC_Q }, { 'R', VC_R }, { 'S', VC_S }, { 'T', VC_T },
    { 'U', VC_U }, { 'V', VC_V }, { 'W', VC_W }, { 'X', VC_X }, { 'Y', VC_Y },
    { 'Z', VC_Z },

    /* Navigation */
    { VK_UP, VC_UP }, { VK_DOWN, VC_DOWN }, { VK_LEFT, VC_LEFT }, { VK_RIGHT, VC_RIGHT },
    { VK_PRIOR, VC_PAGE_UP }, { VK_NEXT, VC_PAGE_DOWN },
    { VK_HOME, VC_HOME }, { VK_END, VC_END },
    { VK_INSERT, VC_INSERT }, { VK_DELETE, VC_DELETE },

    /* Edit keys */
    { VK_BACK, VC_BACKSPACE }, { VK_TAB, VC_TAB },
    { VK_RETURN, VC_ENTER }, { VK_SPACE, VC_SPACE },

    /* Lock keys */
    { VK_CAPITAL, VC_CAPS_LOCK }, { VK_NUMLOCK, VC_NUM_LOCK },
    { VK_SCROLL, VC_SCROLL_LOCK },

    /* Numpad */
    { VK_NUMPAD0, VC_KP_0 }, { VK_NUMPAD1, VC_KP_1 }, { VK_NUMPAD2, VC_KP_2 },
    { VK_NUMPAD3, VC_KP_3 }, { VK_NUMPAD4, VC_KP_4 }, { VK_NUMPAD5, VC_KP_5 },
    { VK_NUMPAD6, VC_KP_6 }, { VK_NUMPAD7, VC_KP_7 }, { VK_NUMPAD8, VC_KP_8 },
    { VK_NUMPAD9, VC_KP_9 },
    { VK_MULTIPLY, VC_KP_MULTIPLY }, { VK_ADD, VC_KP_ADD },
    { VK_SEPARATOR, VC_KP_SEPARATOR }, { VK_SUBTRACT, VC_KP_SUBTRACT },
    { VK_DECIMAL, VC_KP_DECIMAL }, { VK_DIVIDE, VC_KP_DIVIDE },

    /* Special keys */
    { VK_SNAPSHOT, VC_PRINT_SCREEN }, { VK_PAUSE, VC_PAUSE },
    { VK_ESCAPE, VC_ESCAPE },

    /* Punctuation */
    { VK_OEM_1, VC_SEMICOLON },       /* ;: */
    { VK_OEM_PLUS, VC_EQUALS },       /* =+ */
    { VK_OEM_COMMA, VC_COMMA },       /* ,< */
    { VK_OEM_MINUS, VC_MINUS },       /* -_ */
    { VK_OEM_PERIOD, VC_PERIOD },     /* .> */
    { VK_OEM_2, VC_SLASH },           /* /? */
    { VK_OEM_3, VC_BACKQUOTE },       /* `~ */
    { VK_OEM_4, VC_OPEN_BRACKET },    /* [{ */
    { VK_OEM_5, VC_BACK_SLASH },      /* \| */
    { VK_OEM_6, VC_CLOSE_BRACKET },   /* ]} */
    { VK_OEM_7, VC_QUOTE },           /* '" */

    /* Media keys */
    { VK_MEDIA_PLAY_PAUSE, VC_MEDIA_PLAY },
    { VK_MEDIA_STOP, VC_MEDIA_STOP },
    { VK_MEDIA_PREV_TRACK, VC_MEDIA_PREVIOUS },
    { VK_MEDIA_NEXT_TRACK, VC_MEDIA_NEXT },
    { VK_LAUNCH_MEDIA_SELECT, VC_MEDIA_SELECT },

    { VK_VOLUME_MUTE, VC_VOLUME_MUTE },
    { VK_VOLUME_UP, VC_VOLUME_UP },
    { VK_VOLUME_DOWN, VC_VOLUME_DOWN },

    /* Browser keys */
    { VK_BROWSER_BACK, VC_BROWSER_BACK },
    { VK_BROWSER_FORWARD, VC_BROWSER_FORWARD },
    { VK_BROWSER_REFRESH, VC_BROWSER_REFRESH },
    { VK_BROWSER_STOP, VC_BROWSER_STOP },
    { VK_BROWSER_SEARCH, VC_BROWSER_SEARCH },
    { VK_BROWSER_FAVORITES, VC_BROWSER_FAVORITES },
    { VK_BROWSER_HOME, VC_BROWSER_HOME },

    /* Application keys */
    { VK_LAUNCH_MAIL, VC_APP_MAIL },
    { VK_LAUNCH_APP2, VC_APP_CALCULATOR },

    /* Context menu */
    { VK_APPS, VC_CONTEXT_MENU },
};

uint16_t keycode_to_virtual(DWORD vk_code, DWORD scan_code, bool extended) {
    (void)scan_code;  /* Unused for now */

    /* Handle modifier keys that need left/right distinction */
    switch (vk_code) {
        case VK_SHIFT:
            return extended ? VC_SHIFT_R : VC_SHIFT_L;
        case VK_CONTROL:
            return extended ? VC_CONTROL_R : VC_CONTROL_L;
        case VK_MENU:
            return extended ? VC_ALT_R : VC_ALT_L;
        case VK_LWIN:
            return VC_META_L;
        case VK_RWIN:
            return VC_META_R;
        case VK_RETURN:
            return extended ? VC_KP_ENTER : VC_ENTER;
    }

    /* Look up in conversion table */
    for (size_t i = 0; i < sizeof(vk_to_vc_table) / sizeof(vk_to_vc_table[0]); i++) {
        if (vk_to_vc_table[i].vk == vk_code) {
            return vk_to_vc_table[i].vc;
        }
    }

    return VC_UNDEFINED;
}

DWORD virtual_to_keycode(uint16_t vc_code) {
    /* Handle special cases first */
    switch (vc_code) {
        case VC_SHIFT_L: return VK_LSHIFT;
        case VC_SHIFT_R: return VK_RSHIFT;
        case VC_CONTROL_L: return VK_LCONTROL;
        case VC_CONTROL_R: return VK_RCONTROL;
        case VC_ALT_L: return VK_LMENU;
        case VC_ALT_R: return VK_RMENU;
        case VC_META_L: return VK_LWIN;
        case VC_META_R: return VK_RWIN;
        case VC_KP_ENTER: return VK_RETURN;
    }

    /* Look up in conversion table */
    for (size_t i = 0; i < sizeof(vk_to_vc_table) / sizeof(vk_to_vc_table[0]); i++) {
        if (vk_to_vc_table[i].vc == vc_code) {
            return vk_to_vc_table[i].vk;
        }
    }

    return 0;
}

uint16_t get_modifiers(void) {
    uint16_t mask = 0;

    if (GetKeyState(VK_LSHIFT) < 0 || GetKeyState(VK_RSHIFT) < 0) {
        mask |= MASK_SHIFT;
    }
    if (GetKeyState(VK_LCONTROL) < 0 || GetKeyState(VK_RCONTROL) < 0) {
        mask |= MASK_CTRL;
    }
    if (GetKeyState(VK_LMENU) < 0 || GetKeyState(VK_RMENU) < 0) {
        mask |= MASK_ALT;
    }
    if (GetKeyState(VK_LWIN) < 0 || GetKeyState(VK_RWIN) < 0) {
        mask |= MASK_META;
    }
    if (GetKeyState(VK_CAPITAL) & 0x0001) {
        mask |= MASK_CAPS_LOCK;
    }
    if (GetKeyState(VK_NUMLOCK) & 0x0001) {
        mask |= MASK_NUM_LOCK;
    }
    if (GetKeyState(VK_SCROLL) & 0x0001) {
        mask |= MASK_SCROLL_LOCK;
    }

    return mask;
}

uint16_t vkey_to_unicode(DWORD vk_code, DWORD scan_code) {
    BYTE keyboard_state[256];
    WCHAR buffer[2];

    if (!GetKeyboardState(keyboard_state)) {
        return 0;
    }

    int result = ToUnicode(vk_code, scan_code, keyboard_state, buffer, 2, 0);
    if (result == 1) {
        return (uint16_t)buffer[0];
    }

    return 0;
}
