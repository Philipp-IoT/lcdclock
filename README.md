# LCD Clock

Firmware for an ESP32-C6-based clock with five ST7789 displays. It features LCD and Nixie themes, Wi-Fi provisioning, and network time synchronization.

## Purpose

This is a personal playground project for learning and experimentation, with a focus on embedded C++.

## Button

The BOOT button (GPIO9) is read while the firmware is running:

- **Short press:** show the status screen for 10 seconds.
- **Hold for 5 seconds:** erase the Wi-Fi credentials and restart into provisioning.

Holding it during power-up or reset starts the chip in flashing mode instead.

## License

Released under the MIT License. See [LICENSE](LICENSE) for details.
