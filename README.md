# freeuiohook

A cross-platform C library for global keyboard and mouse event hooking from userland.

## Features

- **Global Input Capture**: Monitor keyboard and mouse events system-wide
- **Event Posting**: Simulate keyboard and mouse input programmatically
- **Cross-Platform**: Windows support (macOS and Linux planned)
- **MIT Licensed**: Permissive open-source license
- **Modern C11**: Clean, well-documented API

## Quick Start

### Building

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Basic Usage

```c
#include <uiohook/uiohook.h>
#include <stdio.h>
#include <stdbool.h>

bool dispatcher(uiohook_event *event) {
    switch (event->type) {
        case EVENT_KEY_PRESSED:
            printf("Key pressed: %d\n", event->data.keyboard.keycode);
            break;
        case EVENT_MOUSE_CLICKED:
            printf("Mouse clicked at (%d, %d)\n",
                   event->data.mouse.x, event->data.mouse.y);
            break;
    }
    return false;  // Allow event to propagate
}

int main() {
    hook_set_dispatch_proc(dispatcher);
    hook_run();  // Blocks until hook_stop() is called
    return 0;
}
```

## API Overview

### Core Functions

- `hook_set_dispatch_proc()` - Register event callback
- `hook_set_logger_proc()` - Register logging callback
- `hook_run()` - Start event capture (blocking)
- `hook_stop()` - Stop event capture
- `hook_post_event()` - Post synthetic events

### Event Types

- Keyboard: `EVENT_KEY_PRESSED`, `EVENT_KEY_RELEASED`, `EVENT_KEY_TYPED`
- Mouse: `EVENT_MOUSE_PRESSED`, `EVENT_MOUSE_RELEASED`, `EVENT_MOUSE_CLICKED`
- Mouse Movement: `EVENT_MOUSE_MOVED`, `EVENT_MOUSE_DRAGGED`
- Mouse Wheel: `EVENT_MOUSE_WHEEL`
- Hook Lifecycle: `EVENT_HOOK_ENABLED`, `EVENT_HOOK_DISABLED`

### System Properties

Query system input settings:
- `hook_get_auto_repeat_rate()`
- `hook_get_auto_repeat_delay()`
- `hook_get_pointer_acceleration_multiplier()`
- `hook_get_pointer_sensitivity()`
- `hook_get_multi_click_time()`

## Demo Programs

The library includes several demonstration programs:

- **demo_hook** - Basic event logging
- **demo_post** - Event posting examples
- **demo_properties** - Display system properties
- **demo_hook_async** - Asynchronous hook with threading

Build and run demos:
```bash
cmake --build . --target demo_hook
./bin/demo_hook
```

## Platform Support

| Platform | Status | Implementation |
|----------|--------|----------------|
| Windows  | ✅ Complete | Win32 Low-Level Hooks |
| macOS    | 🔜 Planned | Core Graphics Event Taps |
| Linux    | 🔜 Planned | X11/evdev |

## Documentation

- [API Reference](docs/API.md)
- [Build Instructions](docs/BUILD.md)
- [Migration from libuiohook](docs/MIGRATION.md)

## Comparison with libuiohook

freeuiohook is inspired by [libuiohook](https://github.com/kwhat/libuiohook) but differs in several ways:

- **License**: MIT (vs. LGPL)
- **Dispatcher**: Returns boolean to consume/propagate events
- **Modern C**: Uses C11 with `<stdint.h>` types
- **Error Handling**: Named enum error codes
- **Build System**: CMake (vs. autotools)

## Requirements

- C11-compatible compiler (MSVC 2015+, GCC 4.7+, Clang 3.1+)
- CMake 3.10 or higher
- Windows: Visual Studio or MinGW

## License

MIT License - see [LICENSE](LICENSE) file for details.

## Contributing

Contributions are welcome! Please feel free to submit issues and pull requests.

## Acknowledgments

Inspired by [libuiohook](https://github.com/kwhat/libuiohook) by Alexander Barker and contributors.
