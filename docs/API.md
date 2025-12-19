# freeuiohook API Reference

## Overview

freeuiohook is a cross-platform C library for global keyboard and mouse event hooking from userland. This document provides a complete reference for the public API.

## Table of Contents

- [Core Functions](#core-functions)
- [Event Types](#event-types)
- [Event Structures](#event-structures)
- [Virtual Key Codes](#virtual-key-codes)
- [System Properties](#system-properties)
- [Error Codes](#error-codes)
- [Usage Examples](#usage-examples)

## Core Functions

### hook_set_logger_proc()

```c
void hook_set_logger_proc(logger_t logger_proc);
```

Sets the logger callback function for receiving log messages from the library.

**Parameters:**
- `logger_proc`: Function pointer to logger callback, or NULL to disable logging

**Logger Callback Signature:**
```c
typedef void (*logger_t)(unsigned int level, const char *format, ...);
```

**Log Levels:**
- `LOG_LEVEL_DEBUG` - Detailed diagnostic information
- `LOG_LEVEL_INFO` - General informational messages
- `LOG_LEVEL_WARN` - Warning messages
- `LOG_LEVEL_ERROR` - Error messages

### hook_set_dispatch_proc()

```c
void hook_set_dispatch_proc(dispatcher_t dispatch_proc);
```

Sets the event dispatch callback function that will be called for each captured event.

**Parameters:**
- `dispatch_proc`: Function pointer to dispatch callback

**Dispatcher Callback Signature:**
```c
typedef bool (*dispatcher_t)(uiohook_event *event);
```

**Return Value:**
- `true` - Consume the event (prevent it from propagating to other applications)
- `false` - Allow the event to propagate normally

**Thread Safety Note:**
The dispatcher callback is executed on the hook thread, not the main thread. For async operation, use a thread-safe event queue.

### hook_run()

```c
int hook_run(void);
```

Starts the hook and begins capturing events. This function blocks until `hook_stop()` is called.

**Return Value:**
- `UIOHOOK_SUCCESS` (0) - Hook ran successfully
- Error code - See [Error Codes](#error-codes)

**Notes:**
- Call `hook_set_dispatch_proc()` before calling this function
- This function runs a message loop and blocks until stopped
- On Windows, runs the Win32 message pump

### hook_stop()

```c
int hook_stop(void);
```

Stops the hook and causes `hook_run()` to return. Safe to call from the dispatcher callback or another thread.

**Return Value:**
- `UIOHOOK_SUCCESS` (0) - Hook stopped successfully
- `UIOHOOK_FAILURE` - Hook was not running

### hook_post_event()

```c
int hook_post_event(uiohook_event *event);
```

Posts a synthetic event (simulates user input).

**Parameters:**
- `event`: Pointer to event structure to post

**Return Value:**
- `UIOHOOK_SUCCESS` (0) - Event posted successfully
- `UIOHOOK_FAILURE` - Failed to post event

**Supported Event Types:**
- `EVENT_KEY_PRESSED`, `EVENT_KEY_RELEASED`, `EVENT_KEY_TYPED`
- `EVENT_MOUSE_PRESSED`, `EVENT_MOUSE_RELEASED`, `EVENT_MOUSE_CLICKED`
- `EVENT_MOUSE_MOVED`, `EVENT_MOUSE_DRAGGED`
- `EVENT_MOUSE_WHEEL`

## Event Types

```c
typedef enum {
    EVENT_HOOK_ENABLED,      /* Hook was enabled */
    EVENT_HOOK_DISABLED,     /* Hook was disabled */

    EVENT_KEY_PRESSED,       /* Key was pressed down */
    EVENT_KEY_RELEASED,      /* Key was released */
    EVENT_KEY_TYPED,         /* Character was typed (has Unicode char) */

    EVENT_MOUSE_PRESSED,     /* Mouse button was pressed */
    EVENT_MOUSE_RELEASED,    /* Mouse button was released */
    EVENT_MOUSE_CLICKED,     /* Mouse button was clicked */
    EVENT_MOUSE_MOVED,       /* Mouse was moved */
    EVENT_MOUSE_DRAGGED,     /* Mouse was moved while button held */
    EVENT_MOUSE_WHEEL        /* Mouse wheel was scrolled */
} event_type;
```

## Event Structures

### uiohook_event

Main event structure containing all event information.

```c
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
```

### keyboard_event_data

```c
typedef struct {
    uint16_t keycode;      /* Platform-independent virtual keycode (VC_*) */
    uint16_t rawcode;      /* Platform-specific raw keycode */
    uint16_t keychar;      /* Unicode character (for KEY_TYPED events) */
} keyboard_event_data;
```

### mouse_event_data

```c
typedef struct {
    int16_t button;        /* Mouse button number (MOUSE_BUTTON*) */
    uint16_t clicks;       /* Click count for CLICKED events */
    int16_t x;             /* X coordinate (screen space) */
    int16_t y;             /* Y coordinate (screen space) */
} mouse_event_data;
```

### mouse_wheel_event_data

```c
typedef struct {
    uint8_t type;          /* Wheel type (WHEEL_VERTICAL or WHEEL_HORIZONTAL) */
    uint8_t direction;     /* Scroll direction (positive = up/right, negative = down/left) */
    int16_t rotation;      /* Scroll amount (number of notches) */
    int16_t delta;         /* Platform-specific delta value */
    int16_t x;             /* X coordinate (screen space) */
    int16_t y;             /* Y coordinate (screen space) */
} mouse_wheel_event_data;
```

## Modifier Masks

```c
#define MASK_SHIFT       (1 << 0)  /* Shift key */
#define MASK_CTRL        (1 << 1)  /* Control key */
#define MASK_ALT         (1 << 2)  /* Alt key */
#define MASK_META        (1 << 3)  /* Windows/Command key */
#define MASK_CAPS_LOCK   (1 << 4)  /* Caps Lock */
#define MASK_NUM_LOCK    (1 << 5)  /* Num Lock */
#define MASK_SCROLL_LOCK (1 << 6)  /* Scroll Lock */
```

## Mouse Button Codes

```c
#define MOUSE_BUTTON1    1  /* Left button */
#define MOUSE_BUTTON2    2  /* Right button */
#define MOUSE_BUTTON3    3  /* Middle button */
#define MOUSE_BUTTON4    4  /* X1 button (back) */
#define MOUSE_BUTTON5    5  /* X2 button (forward) */
```

## Virtual Key Codes

Platform-independent virtual key codes (partial list):

### Function Keys
- `VC_F1` through `VC_F24`

### Letters and Numbers
- `VC_A` through `VC_Z` (letters)
- `VC_0` through `VC_9` (numbers)

### Modifiers
- `VC_SHIFT_L`, `VC_SHIFT_R`
- `VC_CONTROL_L`, `VC_CONTROL_R`
- `VC_ALT_L`, `VC_ALT_R`
- `VC_META_L`, `VC_META_R` (Windows/Command keys)

### Navigation
- `VC_UP`, `VC_DOWN`, `VC_LEFT`, `VC_RIGHT`
- `VC_PAGE_UP`, `VC_PAGE_DOWN`
- `VC_HOME`, `VC_END`
- `VC_INSERT`, `VC_DELETE`

### Edit Keys
- `VC_BACKSPACE`, `VC_TAB`, `VC_ENTER`, `VC_SPACE`, `VC_ESCAPE`

### Lock Keys
- `VC_CAPS_LOCK`, `VC_NUM_LOCK`, `VC_SCROLL_LOCK`

### Numpad
- `VC_KP_0` through `VC_KP_9`
- `VC_KP_MULTIPLY`, `VC_KP_ADD`, `VC_KP_SUBTRACT`, `VC_KP_DECIMAL`, `VC_KP_DIVIDE`
- `VC_KP_ENTER`

### Media Keys
- `VC_MEDIA_PLAY`, `VC_MEDIA_STOP`, `VC_MEDIA_PREVIOUS`, `VC_MEDIA_NEXT`
- `VC_VOLUME_MUTE`, `VC_VOLUME_UP`, `VC_VOLUME_DOWN`

### Special
- `VC_PRINT_SCREEN`, `VC_PAUSE`, `VC_CONTEXT_MENU`
- `VC_UNDEFINED` - Unknown or unsupported key

See `include/uiohook/events.h` for the complete list.

## System Properties

### hook_get_auto_repeat_rate()

```c
long int hook_get_auto_repeat_rate(void);
```

Returns the keyboard auto-repeat rate in milliseconds between repeats.

**Return Value:** Auto-repeat rate in ms, or -1 on error

### hook_get_auto_repeat_delay()

```c
long int hook_get_auto_repeat_delay(void);
```

Returns the keyboard auto-repeat delay before repeating starts.

**Return Value:** Auto-repeat delay in ms, or -1 on error

### hook_get_pointer_acceleration_multiplier()

```c
long int hook_get_pointer_acceleration_multiplier(void);
```

Returns the pointer acceleration multiplier.

**Return Value:** Acceleration multiplier, or -1 on error

### hook_get_pointer_acceleration_threshold()

```c
long int hook_get_pointer_acceleration_threshold(void);
```

Returns the pointer acceleration threshold in pixels.

**Return Value:** Acceleration threshold, or -1 on error

### hook_get_pointer_sensitivity()

```c
long int hook_get_pointer_sensitivity(void);
```

Returns the pointer sensitivity value.

**Return Value:** Sensitivity value, or -1 on error

### hook_get_multi_click_time()

```c
long int hook_get_multi_click_time(void);
```

Returns the multi-click time (maximum time between clicks to be considered a double-click).

**Return Value:** Multi-click time in ms, or -1 on error

## Error Codes

```c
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
```

## Usage Examples

### Basic Event Logging

```c
#include <uiohook/uiohook.h>
#include <stdio.h>

bool dispatcher(uiohook_event *event) {
    if (event->type == EVENT_KEY_PRESSED) {
        printf("Key pressed: %d\n", event->data.keyboard.keycode);

        if (event->data.keyboard.keycode == VC_ESCAPE) {
            hook_stop();
        }
    }
    return false;  /* Allow event to propagate */
}

int main(void) {
    hook_set_dispatch_proc(dispatcher);
    hook_run();
    return 0;
}
```

### Posting Synthetic Events

```c
#include <uiohook/uiohook.h>

void type_character(uint16_t keycode) {
    uiohook_event event = {0};

    /* Press */
    event.type = EVENT_KEY_PRESSED;
    event.data.keyboard.keycode = keycode;
    hook_post_event(&event);

    /* Release */
    event.type = EVENT_KEY_RELEASED;
    hook_post_event(&event);
}

int main(void) {
    /* Type "Hello" */
    type_character(VC_H);
    type_character(VC_E);
    type_character(VC_L);
    type_character(VC_L);
    type_character(VC_O);
    return 0;
}
```

### Asynchronous Hook with Event Queue

See `demo/demo_hook_async.c` for a complete example of running the hook in a separate thread and processing events asynchronously using a thread-safe event queue.

## Thread Safety

- `hook_run()` blocks and runs the message loop
- Dispatcher callback executes on the hook thread
- `hook_stop()` is safe to call from any thread
- For async operation, use a thread-safe event queue
- Do not perform long operations in the dispatcher callback

## Platform Notes

### Windows
- Uses `SetWindowsHookEx()` with low-level hooks (`WH_KEYBOARD_LL`, `WH_MOUSE_LL`)
- Requires message loop (handled by `hook_run()`)
- Administrator privileges may be required to hook certain applications

### macOS (Future)
- Will use Core Graphics Event Taps
- Requires accessibility permissions

### Linux (Future)
- Will use X11 XRecord extension or evdev
- May require root permissions for evdev
