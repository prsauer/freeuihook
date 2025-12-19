# Migrating from libuiohook to freeuiohook

This guide helps users migrate from libuiohook to freeuiohook.

## Why Migrate?

freeuiohook offers several advantages over libuiohook:

1. **MIT License** - More permissive than LGPL, easier for commercial use
2. **Improved API** - Cleaner, more intuitive function signatures
3. **Modern C** - Uses C11 standard with `<stdint.h>` types
4. **Better Error Handling** - Named enum error codes instead of magic numbers
5. **CMake Build System** - More modern than autotools
6. **Event Consumption** - Dispatcher can return bool to consume events

## Key Differences

### License

- **libuiohook**: LGPL v3 (requires dynamic linking or releasing source)
- **freeuiohook**: MIT (permissive, allows static linking)

### Dispatcher Callback

#### libuiohook
```c
void dispatch_proc(uiohook_event *event) {
    // Process event
}
```

#### freeuiohook
```c
bool dispatch_proc(uiohook_event *event) {
    // Process event
    return false;  // false = propagate, true = consume
}
```

**Benefit**: You can now prevent events from reaching other applications by returning `true`.

### Event Lifecycle Notifications

freeuiohook adds explicit hook lifecycle events:

```c
case EVENT_HOOK_ENABLED:
    // Hook was just enabled
    break;

case EVENT_HOOK_DISABLED:
    // Hook was just disabled
    break;
```

These make it easier to track hook state without external flags.

### Data Types

#### libuiohook
- Uses `unsigned int`, `unsigned long`, etc.
- Platform-dependent sizes

#### freeuiohook
- Uses `uint16_t`, `uint64_t`, `int16_t` from `<stdint.h>`
- Fixed sizes across platforms

**Example:**
```c
// libuiohook
unsigned short keycode;

// freeuiohook
uint16_t keycode;
```

### Error Codes

Both libraries use the same error codes, but freeuiohook has them in a named enum:

```c
typedef enum {
    UIOHOOK_SUCCESS = 0,
    UIOHOOK_ERROR_OUT_OF_MEMORY,
    UIOHOOK_ERROR_SET_WINDOWS_HOOK_EX,
    // ... etc
} uiohook_status;
```

## API Mapping

Most functions have identical names and similar behavior:

| Function | libuiohook | freeuiohook | Changes |
|----------|-----------|-------------|---------|
| Set logger | `hook_set_logger_proc()` | `hook_set_logger_proc()` | Same |
| Set dispatcher | `hook_set_dispatch_proc()` | `hook_set_dispatch_proc()` | Return type changed to `bool` |
| Run hook | `hook_run()` | `hook_run()` | Same |
| Stop hook | `hook_stop()` | `hook_stop()` | Same |
| Post event | `hook_post_event()` | `hook_post_event()` | Same |
| Get auto-repeat rate | `hook_get_auto_repeat_rate()` | `hook_get_auto_repeat_rate()` | Same |
| Get auto-repeat delay | `hook_get_auto_repeat_delay()` | `hook_get_auto_repeat_delay()` | Same |
| Get pointer accel multiplier | `hook_get_pointer_acceleration_multiplier()` | `hook_get_pointer_acceleration_multiplier()` | Same |
| Get pointer accel threshold | `hook_get_pointer_acceleration_threshold()` | `hook_get_pointer_acceleration_threshold()` | Same |
| Get pointer sensitivity | `hook_get_pointer_sensitivity()` | `hook_get_pointer_sensitivity()` | Same |
| Get multi-click time | `hook_get_multi_click_time()` | `hook_get_multi_click_time()` | Same |

## Migration Steps

### 1. Update Build System

#### Before (autotools)
```bash
./bootstrap.sh
./configure
make && make install
```

#### After (CMake)
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### 2. Update Include Path

#### Before
```c
#include <uiohook.h>
```

#### After
```c
#include <uiohook/uiohook.h>
#include <uiohook/events.h>  /* Optional, for event types */
```

### 3. Update Dispatcher Callback

#### Before
```c
void dispatcher(uiohook_event *event) {
    switch (event->type) {
        case EVENT_KEY_PRESSED:
            printf("Key pressed\n");
            break;
    }
}
```

#### After
```c
bool dispatcher(uiohook_event *event) {
    switch (event->type) {
        case EVENT_KEY_PRESSED:
            printf("Key pressed\n");
            break;
    }
    return false;  /* Add return statement */
}
```

### 4. Update Data Types (Optional but Recommended)

Replace platform-dependent types with fixed-width types:

```c
/* Before */
unsigned short keycode;
unsigned long time;

/* After */
uint16_t keycode;
uint64_t time;
```

### 5. Handle New Event Types

Add cases for new event types if needed:

```c
switch (event->type) {
    case EVENT_HOOK_ENABLED:
        printf("Hook started\n");
        break;

    case EVENT_HOOK_DISABLED:
        printf("Hook stopped\n");
        break;

    /* ... rest of your event handling */
}
```

### 6. Update Linking

#### Before (pkg-config)
```bash
gcc main.c `pkg-config --cflags --libs uiohook`
```

#### After (CMake)
```cmake
find_package(uiohook REQUIRED)
target_link_libraries(my_app PRIVATE uiohook::uiohook)
```

Or manually:
```bash
gcc main.c -I/path/to/freeuiohook/include -L/path/to/freeuiohook/lib -luiohook
```

## Complete Example: Before and After

### Before (libuiohook)

```c
#include <uiohook.h>
#include <stdio.h>

void dispatcher(uiohook_event *event) {
    if (event->type == EVENT_KEY_PRESSED) {
        printf("Key: %d\n", event->data.keyboard.keycode);

        if (event->data.keyboard.keycode == VC_ESCAPE) {
            hook_stop();
        }
    }
}

int main(void) {
    hook_set_dispatch_proc(dispatcher);
    return hook_run();
}
```

### After (freeuiohook)

```c
#include <uiohook/uiohook.h>
#include <stdio.h>
#include <stdbool.h>  /* For bool type */

bool dispatcher(uiohook_event *event) {
    switch (event->type) {
        case EVENT_HOOK_ENABLED:
            printf("Hook enabled\n");
            break;

        case EVENT_KEY_PRESSED:
            printf("Key: %d\n", event->data.keyboard.keycode);

            if (event->data.keyboard.keycode == VC_ESCAPE) {
                hook_stop();
            }
            break;

        case EVENT_HOOK_DISABLED:
            printf("Hook disabled\n");
            break;
    }

    return false;  /* Don't consume events */
}

int main(void) {
    hook_set_dispatch_proc(dispatcher);
    return hook_run();
}
```

## Behavior Changes

### Event Consumption

freeuiohook allows consuming events (preventing them from reaching other applications):

```c
bool dispatcher(uiohook_event *event) {
    if (event->type == EVENT_KEY_PRESSED &&
        event->data.keyboard.keycode == VC_F12) {
        printf("F12 blocked\n");
        return true;  /* Consume the event */
    }
    return false;  /* Let other events through */
}
```

**Note**: This feature may not work on all platforms or require elevated privileges.

### Thread Safety

Both libraries call the dispatcher on the hook thread. For asynchronous processing, use a thread-safe event queue (see `demo/demo_hook_async.c`).

## Platform Support

| Platform | libuiohook | freeuiohook (v1.0) |
|----------|-----------|-------------------|
| Windows  | ✅ | ✅ |
| macOS    | ✅ | 🔜 Planned |
| Linux X11 | ✅ | 🔜 Planned |

freeuiohook v1.0 focuses on Windows support. macOS and Linux support are planned for future releases.

## Known Issues & Gotchas

### Virtual Key Codes

Both libraries use the same virtual keycode system (`VC_*` constants), so your keycode logic should work without changes.

### System Properties

All `hook_get_*()` functions have the same signature and behavior in both libraries.

### Windows Hooks

Both use the same underlying Windows API (`SetWindowsHookEx`), so hook behavior is identical.

## Getting Help

If you encounter issues during migration:

1. Check the [API documentation](API.md)
2. Review the [demo programs](../demo/) for examples
3. Open an issue on GitHub with:
   - Your libuiohook code snippet
   - The error or unexpected behavior
   - Platform and compiler version

## Backwards Compatibility

freeuiohook intentionally maintains API compatibility where possible. The main breaking changes are:

1. Dispatcher return type (`void` → `bool`)
2. Include path (`<uiohook.h>` → `<uiohook/uiohook.h>`)
3. Build system (autotools → CMake)

Most code can be migrated with minimal changes.

## License Compatibility

**Important**: LGPL (libuiohook) and MIT (freeuiohook) are compatible licenses. You can:

- Migrate from LGPL to MIT without legal issues
- Use freeuiohook in commercial closed-source applications
- Statically link freeuiohook without releasing your source code

However, you cannot migrate from MIT to LGPL if you want to keep MIT's permissiveness.

## Summary

| Aspect | Effort | Benefit |
|--------|--------|---------|
| Changing dispatcher return type | Low | Event consumption capability |
| Updating build system | Medium | Modern CMake tooling |
| Updating include paths | Low | Better namespace organization |
| Handling new event types | Low | Explicit lifecycle tracking |
| **Overall Migration Effort** | **Low-Medium** | **MIT license + API improvements** |

freeuiohook is designed to make migration easy while providing a better development experience and more permissive licensing.
