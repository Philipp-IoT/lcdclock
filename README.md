# LCD Clock

Firmware for an ESP32-C6-based clock with five ST7789 displays. It features LCD and Nixie themes, Wi-Fi provisioning, and network time synchronization.

![Rendering of the LCD clock controller board](docs/lcdclock_readme.jpg)

## Purpose

This is a personal playground project for learning and experimentation, with a focus on embedded C++.

## Hardware

The schematics and layouts for the clock are designed using KiCAD. Currently, they are not open source.
If you ask kindly, the chances are high, that I will share the resources with you.

## How To Build

Use the `esp-devenv` Docker container to build, flash and debug the software.

## How To Test

The unit tests use GoogleTest and run natively in the `esp-devenv` container, no clock is required. CI runs them in the same environment.

In the VS Code dev container, run **Tasks: Run Test Task** to build and run them, or start the **Debug unit tests: Version** configuration to step through them (requires `gdb` in the container). On the command line:

```sh
cmake -S test -B test/build
cmake --build test/build --parallel
ctest --test-dir test/build --output-on-failure --no-tests=error
```

A test is placed next to its source file as `SourceName.cxx`, for example `Version.cxx` for `Version.cpp`, and is added to `test/CMakeLists.txt`.

## How To Use

After power-up, the `BOOT` button has two functions:

- **Short press:** show the status screen for 10 seconds.
- **Hold for 5 seconds:** erase the Wi-Fi credentials and restart into provisioning.

Holding it during power-up or reset starts the chip in flashing mode instead.

## License

Released under the MIT License. See [LICENSE](LICENSE) for details.
