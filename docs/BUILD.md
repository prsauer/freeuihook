# Building freeuiohook

This document provides instructions for building freeuiohook from source.

## Requirements

### Common Requirements
- C11-compatible compiler
- CMake 3.10 or higher

### Platform-Specific Requirements

#### Windows
- Visual Studio 2015 or later (MSVC)
  - OR MinGW-w64 (GCC for Windows)
- Windows SDK (usually included with Visual Studio)

#### macOS (Future Support)
- Xcode Command Line Tools
- macOS 10.10 or later

#### Linux (Future Support)
- GCC 4.7+ or Clang 3.1+
- X11 development libraries: `libx11-dev`, `libxtst-dev`

## Building on Windows

### Using Visual Studio (MSVC)

1. Open a Visual Studio Developer Command Prompt

2. Clone or download the repository:
   ```cmd
   cd D:\Github\freeuiohook
   ```

3. Create a build directory:
   ```cmd
   mkdir build
   cd build
   ```

4. Generate Visual Studio project files:
   ```cmd
   cmake ..
   ```

   Or specify a generator explicitly:
   ```cmd
   cmake -G "Visual Studio 17 2022" ..
   ```

5. Build the project:
   ```cmd
   cmake --build . --config Release
   ```

   Or open the generated solution file in Visual Studio and build from the IDE.

6. The outputs will be in:
   - `build\bin\Release\` - Executables (demo programs)
   - `build\lib\Release\` - Libraries (uiohook.dll and uiohook.lib)

### Using MinGW

1. Install MinGW-w64 and add it to your PATH

2. Open a command prompt:
   ```cmd
   cd D:\Github\freeuihook
   mkdir build
   cd build
   ```

3. Generate Makefiles:
   ```cmd
   cmake -G "MinGW Makefiles" ..
   ```

4. Build:
   ```cmd
   cmake --build . --config Release
   ```

5. Outputs will be in `build\bin\` and `build\lib\`

### Using MSYS2

1. Install MSYS2 from https://www.msys2.org/

2. Open MSYS2 MinGW 64-bit terminal

3. Install dependencies:
   ```bash
   pacman -S mingw-w64-x86_64-cmake mingw-w64-x86_64-gcc make
   ```

4. Build:
   ```bash
   cd /d/Github/freeuihook
   mkdir build && cd build
   cmake -G "MSYS Makefiles" ..
   make
   ```

## Building on macOS (Future)

```bash
mkdir build && cd build
cmake ..
make
```

## Building on Linux (Future)

1. Install dependencies:
   ```bash
   # Ubuntu/Debian
   sudo apt-get install build-essential cmake libx11-dev libxtst-dev

   # Fedora
   sudo dnf install gcc cmake libX11-devel libXtst-devel

   # Arch
   sudo pacman -S base-devel cmake libx11 libxtst
   ```

2. Build:
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ```

## CMake Options

You can customize the build with these options:

### BUILD_SHARED_LIBS
Build as a shared library (DLL) or static library.

```bash
cmake -DBUILD_SHARED_LIBS=ON ..   # Build DLL (default)
cmake -DBUILD_SHARED_LIBS=OFF ..  # Build static lib
```

### BUILD_DEMO
Include demonstration programs.

```bash
cmake -DBUILD_DEMO=ON ..   # Include demos (default)
cmake -DBUILD_DEMO=OFF ..  # Skip demos
```

### BUILD_TESTS
Include test programs.

```bash
cmake -DBUILD_TESTS=ON ..   # Include tests
cmake -DBUILD_TESTS=OFF ..  # Skip tests (default)
```

### CMAKE_BUILD_TYPE
Set the build configuration (for single-configuration generators like Makefiles).

```bash
cmake -DCMAKE_BUILD_TYPE=Release ..  # Release build (optimized)
cmake -DCMAKE_BUILD_TYPE=Debug ..    # Debug build (symbols)
```

For multi-configuration generators (Visual Studio), use:
```bash
cmake --build . --config Release
cmake --build . --config Debug
```

### Example: Custom Build

```bash
mkdir build && cd build
cmake -DBUILD_SHARED_LIBS=OFF -DBUILD_DEMO=ON -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
```

## Installation

After building, you can install the library system-wide:

```bash
# Windows (run as Administrator)
cmake --build . --target install

# Linux/macOS
sudo make install
```

By default, files are installed to:
- Windows: `C:\Program Files\freeuiohook\`
- Linux/macOS: `/usr/local/`

You can change the installation prefix:

```bash
cmake -DCMAKE_INSTALL_PREFIX=/custom/path ..
cmake --build . --target install
```

## Using freeuiohook in Your Project

### Using CMake

If you installed freeuiohook, you can use `find_package()`:

```cmake
find_package(uiohook REQUIRED)
target_link_libraries(your_target PRIVATE uiohook::uiohook)
```

### Manual Linking

1. Add include directory: `freeuiohook/include`
2. Link against the library:
   - Windows: `uiohook.lib` (and ensure `uiohook.dll` is in PATH)
   - Linux/macOS: `libuiohook.so` or `libuiohook.a`

### Example

**CMakeLists.txt:**
```cmake
cmake_minimum_required(VERSION 3.10)
project(my_app)

find_package(uiohook REQUIRED)

add_executable(my_app main.c)
target_link_libraries(my_app PRIVATE uiohook::uiohook)
```

**main.c:**
```c
#include <uiohook/uiohook.h>
#include <stdio.h>

bool dispatcher(uiohook_event *event) {
    if (event->type == EVENT_KEY_PRESSED) {
        printf("Key: %d\n", event->data.keyboard.keycode);
    }
    return false;
}

int main(void) {
    hook_set_dispatch_proc(dispatcher);
    return hook_run();
}
```

## Troubleshooting

### Windows: "Cannot find user32.lib"

Make sure you're using the Visual Studio Developer Command Prompt, or that the Windows SDK is properly installed.

### Windows: DLL not found when running

Ensure `uiohook.dll` is in the same directory as the executable, or in a directory listed in the PATH environment variable.

### CMake: "Could not find a package configuration file"

Make sure you ran `cmake --install` to install the library, or set `CMAKE_PREFIX_PATH` to point to the installation directory:

```bash
cmake -DCMAKE_PREFIX_PATH=/path/to/freeuiohook/install ..
```

### Build fails with "undefined reference" errors

If building static library, ensure you're linking against `user32` on Windows:

```cmake
target_link_libraries(your_app PRIVATE uiohook user32)
```

### Compiler warnings

The library is built with strict warnings enabled (`-Wall -Wextra -pedantic`). If you encounter warnings, please report them as issues.

## Running Demo Programs

After building with `BUILD_DEMO=ON`, run the demos from the build directory:

```bash
# Windows
.\bin\demo_hook.exe
.\bin\demo_properties.exe
.\bin\demo_post.exe
.\bin\demo_hook_async.exe

# Linux/macOS
./bin/demo_hook
./bin/demo_properties
./bin/demo_post
./bin/demo_hook_async
```

**Note:** On Windows, you may need administrator privileges to hook certain applications.

## Development Build

For development, build with debug symbols and without optimizations:

```bash
mkdir build-debug && cd build-debug
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .
```

This enables better debugging with tools like GDB or Visual Studio debugger.
