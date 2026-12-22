#!/usr/bin/env python3

from PIL import Image
import numpy as np
import argparse
from mako.template import Template
import os
import zlib

IMG_INPUT = "img/8.png"
HEADER_OUTPUT = "img/image_data.hpp"
CLASS_NAME = "Image8"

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
    # Generate the herader using template
    template_file = os.path.join(os.path.dirname(__file__), "header.hpp.tmpl")
    header_template = Template(filename=template_file)
    image_data_str = ""
    for i, pixel in enumerate(image_data):
            if i % 24 == 0:
                image_data_str += "\n"
            image_data_str += f"0x{pixel:02X}, "
    file_output = header_template.render(
        class_name=CLASS_NAME,
        image_data=image_data_str,
        image_size=len(image_data),
        width=width,
        height=height
    )

    with open(output_file, "w") as f:
        f.write(file_output)

if __name__ == "__main__":

    # Parse command line arguments
    parser = argparse.ArgumentParser(description="Convert an image to RGB565 format and generate a header file.")
    parser.add_argument("--input", type=str, default=IMG_INPUT, help="Input image file path")
    parser.add_argument("--output", type=str, default=HEADER_OUTPUT, help="Output header file path")
    parser.add_argument("--class_name", type=str, default=CLASS_NAME, help="Class name for the image data")
    args = parser.parse_args()
    IMG_INPUT = args.input
    HEADER_OUTPUT = args.output
    CLASS_NAME = args.class_name

    image = Image.open(IMG_INPUT).convert("RGB")
    width, height = image.size
    # image is rotated 90 degrees
    width, height = height, width
    rgb565_data = convert_to_rgb565(image)
    compressed_data = zlib.compress(bytes(rgb565_data), level=9)
    generate_header_file(compressed_data, width, height, HEADER_OUTPUT)
    print(
        f"Header file generated: {HEADER_OUTPUT} "
        f"({len(rgb565_data)} bytes compressed to {len(compressed_data)} bytes)"
    )
