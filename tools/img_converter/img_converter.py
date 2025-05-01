#!/usr/bin/env python3

from PIL import Image
import numpy as np
import argparse

IMG_INPUT = "img/8.png"
HEADER_OUTPUT = "img/image_data.hpp"

def convert_to_rgb565(image):
    image = image.rotate(90, expand=True)
    rgb565_data = []
    for pixel in image.getdata():
        r, g, b = pixel[:3]
        low_byte = r & 0xF8 | g >> 5
        high_byte = (g << 3) & 0xE0 | b >> 3
        rgb565_data.append(low_byte)
        rgb565_data.append(high_byte)
    return rgb565_data

def generate_header_file(image_data, width, height, output_file):
    with open(output_file, "w") as f:
        f.write("#pragma once\n\n")
        f.write(f"#include <array>\n#include <cstdint>\n\n")
        f.write(f"constexpr uint16_t image_width = {width};\n")
        f.write(f"constexpr uint16_t image_height = {height};\n")
        f.write(f"constexpr std::array<uint8_t, ")
        f.write(f"{len(image_data)}> image_data = {{\n")
        for i, pixel in enumerate(image_data):
            if i % 24 == 0:
                f.write("\n    ")
            f.write(f"0x{pixel:02X}, ")
        f.write("\n};\n")

if __name__ == "__main__":

    # Parse command line arguments
    parser = argparse.ArgumentParser(description="Convert an image to RGB565 format and generate a header file.")
    parser.add_argument("--input", type=str, default=IMG_INPUT, help="Input image file path")
    parser.add_argument("--output", type=str, default=HEADER_OUTPUT, help="Output header file path")
    args = parser.parse_args()
    IMG_INPUT = args.input
    HEADER_OUTPUT = args.output

    image = Image.open(IMG_INPUT).convert("RGB")
    width, height = image.size
    # image is rotated 90 degrees
    width, height = height, width
    rgb565_data = convert_to_rgb565(image)
    generate_header_file(rgb565_data, width, height, HEADER_OUTPUT)
    print(f"Header file generated: {HEADER_OUTPUT}")
