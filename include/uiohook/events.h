/*
 * freeuiohook: Cross-platform userland keyboard and mouse hooking
 * Copyright (C) 2025 freeuiohook Contributors
 *
 * This file is part of freeuiohook.
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef _UIOHOOK_EVENTS_H
#define _UIOHOOK_EVENTS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Event types
 */
typedef enum {
    EVENT_HOOK_ENABLED = 1,
    EVENT_HOOK_DISABLED,

    EVENT_KEY_PRESSED,
    EVENT_KEY_RELEASED,
    EVENT_KEY_TYPED,

    EVENT_MOUSE_PRESSED,
    EVENT_MOUSE_RELEASED,
    EVENT_MOUSE_CLICKED,
    EVENT_MOUSE_MOVED,
    EVENT_MOUSE_DRAGGED,
    EVENT_MOUSE_WHEEL
} event_type;

/**
 * Modifier masks
 */
#define MASK_SHIFT          (1 << 0)
#define MASK_CTRL           (1 << 1)
#define MASK_ALT            (1 << 2)
#define MASK_META           (1 << 3)  /* Windows key / Command key */
#define MASK_CAPS_LOCK      (1 << 4)
#define MASK_NUM_LOCK       (1 << 5)
#define MASK_SCROLL_LOCK    (1 << 6)

/**
 * Mouse button codes
 */
#define MOUSE_BUTTON1       1  /* Left button */
#define MOUSE_BUTTON2       2  /* Right button */
#define MOUSE_BUTTON3       3  /* Middle button */
#define MOUSE_BUTTON4       4  /* X1 button */
#define MOUSE_BUTTON5       5  /* X2 button */

/**
 * Mouse wheel types
 */
#define WHEEL_VERTICAL      0
#define WHEEL_HORIZONTAL    1

/**
 * Platform-independent virtual key codes
 */
typedef enum {
    VC_ESCAPE = 0x0001,

    /* Function keys */
    VC_F1 = 0x003B, VC_F2, VC_F3, VC_F4, VC_F5, VC_F6,
    VC_F7, VC_F8, VC_F9, VC_F10, VC_F11, VC_F12,
    VC_F13, VC_F14, VC_F15, VC_F16, VC_F17, VC_F18,
    VC_F19, VC_F20, VC_F21, VC_F22, VC_F23, VC_F24,

    /* Alphanumeric zone - numbers */
    VC_0 = 0x0030, VC_1, VC_2, VC_3, VC_4, VC_5, VC_6, VC_7, VC_8, VC_9,

    /* Alphanumeric zone - letters */
    VC_A = 0x0041, VC_B, VC_C, VC_D, VC_E, VC_F, VC_G,
    VC_H, VC_I, VC_J, VC_K, VC_L, VC_M, VC_N,
    VC_O, VC_P, VC_Q, VC_R, VC_S, VC_T, VC_U,
    VC_V, VC_W, VC_X, VC_Y, VC_Z,

    /* Modifier keys */
    VC_SHIFT_L = 0x0100,
    VC_SHIFT_R,
    VC_CONTROL_L,
    VC_CONTROL_R,
    VC_ALT_L,
    VC_ALT_R,
    VC_META_L,      /* Left Windows/Command */
    VC_META_R,      /* Right Windows/Command */

    /* Navigation keys */
    VC_UP = 0x0200,
    VC_DOWN,
    VC_LEFT,
    VC_RIGHT,
    VC_PAGE_UP,
    VC_PAGE_DOWN,
    VC_HOME,
    VC_END,
    VC_INSERT,
    VC_DELETE,

    /* Edit keys */
    VC_BACKSPACE = 0x0008,
    VC_TAB = 0x0009,
    VC_ENTER = 0x000D,
    VC_SPACE = 0x0020,

    /* Lock keys */
    VC_CAPS_LOCK = 0x0014,
    VC_NUM_LOCK = 0x0090,
    VC_SCROLL_LOCK = 0x0091,

    /* Numpad */
    VC_KP_0 = 0x0060,
    VC_KP_1, VC_KP_2, VC_KP_3, VC_KP_4,
    VC_KP_5, VC_KP_6, VC_KP_7, VC_KP_8, VC_KP_9,
    VC_KP_MULTIPLY = 0x006A,
    VC_KP_ADD,
    VC_KP_SEPARATOR,
    VC_KP_SUBTRACT,
    VC_KP_DECIMAL,
    VC_KP_DIVIDE,
    VC_KP_ENTER = 0x0300,

    /* Special keys */
    VC_PRINT_SCREEN = 0x009C,
    VC_PAUSE = 0x0013,

    /* Punctuation and symbols */
    VC_SEMICOLON = 0x00BA,
    VC_EQUALS = 0x00BB,
    VC_COMMA = 0x00BC,
    VC_MINUS = 0x00BD,
    VC_PERIOD = 0x00BE,
    VC_SLASH = 0x00BF,
    VC_BACKQUOTE = 0x00C0,

    VC_OPEN_BRACKET = 0x00DB,
    VC_BACK_SLASH = 0x00DC,
    VC_CLOSE_BRACKET = 0x00DD,
    VC_QUOTE = 0x00DE,

    /* Media keys */
    VC_MEDIA_PLAY = 0xE022,
    VC_MEDIA_STOP = 0xE024,
    VC_MEDIA_PREVIOUS = 0xE010,
    VC_MEDIA_NEXT = 0xE019,
    VC_MEDIA_SELECT = 0xE06D,
    VC_MEDIA_EJECT = 0xE02C,

    VC_VOLUME_MUTE = 0xE020,
    VC_VOLUME_UP = 0xE030,
    VC_VOLUME_DOWN = 0xE02E,

    /* Browser keys */
    VC_BROWSER_BACK = 0xE06A,
    VC_BROWSER_FORWARD = 0xE069,
    VC_BROWSER_REFRESH = 0xE067,
    VC_BROWSER_STOP = 0xE068,
    VC_BROWSER_SEARCH = 0xE065,
    VC_BROWSER_FAVORITES = 0xE066,
    VC_BROWSER_HOME = 0xE032,

    /* Application keys */
    VC_APP_MAIL = 0xE06C,
    VC_APP_CALCULATOR = 0xE021,

    /* Power keys */
    VC_POWER = 0xE05E,
    VC_SLEEP = 0xE05F,
    VC_WAKE = 0xE063,

    /* Context menu */
    VC_CONTEXT_MENU = 0x005D,

    /* Undefined key code */
    VC_UNDEFINED = 0xFFFF
} virtual_keycode;

/**
 * Keyboard event data
 */
typedef struct {
    uint16_t keycode;      /* Platform-independent virtual keycode (VC_*) */
    uint16_t rawcode;      /* Platform-specific raw keycode */
    uint16_t keychar;      /* Unicode character (for KEY_TYPED events) */
} keyboard_event_data;

/**
 * Mouse event data
 */
typedef struct {
    int16_t button;        /* Mouse button number (MOUSE_BUTTON*) */
    uint16_t clicks;       /* Click count for CLICKED events */
    int16_t x;             /* X coordinate (screen space) */
    int16_t y;             /* Y coordinate (screen space) */
} mouse_event_data;

/**
 * Mouse wheel event data
 */
typedef struct {
    uint8_t type;          /* Wheel type (WHEEL_VERTICAL or WHEEL_HORIZONTAL) */
    uint8_t direction;     /* Scroll direction (positive = up/right, negative = down/left) */
    int16_t rotation;      /* Scroll amount (number of notches) */
    int16_t delta;         /* Platform-specific delta value */
    int16_t x;             /* X coordinate (screen space) */
    int16_t y;             /* Y coordinate (screen space) */
} mouse_wheel_event_data;

/**
 * Main event structure
 */
typedef struct {
    event_type type;       /* Event type */
    uint64_t time;         /* Timestamp in milliseconds since system start */
    uint16_t mask;         /* Modifier mask (MASK_*) */
    uint16_t reserved;     /* Reserved for future use */

    union {
        keyboard_event_data keyboard;
        mouse_event_data mouse;
        mouse_wheel_event_data wheel;
    } data;
} uiohook_event;

#ifdef __cplusplus
}
#endif

#endif /* _UIOHOOK_EVENTS_H */
