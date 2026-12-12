
from PIL import Image
import sys
import re

def convert_png(input_file, output_file, name="image"):
    img = Image.open(input_file).convert("RGBA")

    width, height = img.size
    pixels = []

    for r, g, b, a in img.getdata():
        # Прозорість змішуємо з чорним фоном
        r = (r * a) // 255
        g = (g * a) // 255
        b = (b * a) // 255

        color = (r << 16) | (g << 8) | b
        pixels.append(color)

    # Безпечна назва C++ ідентифікатора
    name = re.sub(r"\W+", "_", name)
    if not name or name[0].isdigit():
        name = "image_" + name

    with open(output_file, "w") as f:
        f.write("#pragma once\n")
        f.write("#include <cstdint>\n\n")

        f.write("namespace embedded_images {\n")

        f.write(f"inline constexpr uint32_t {name}_width = {width};\n")
        f.write(f"inline constexpr uint32_t {name}_height = {height};\n\n")

        f.write(
            f"inline constexpr uint32_t {name}_pixels[{width * height}] = {{\n"
        )

        for i, pixel in enumerate(pixels):
            if i % 8 == 0:
                f.write("    ")

            f.write(f"0x{pixel:08X}, ")

            if i % 8 == 7:
                f.write("\n")

        f.write("\n};\n")
        f.write("}\n")

    print(f"Готово: {output_file}")
    print(f"Розмір: {width}x{height}")


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Використання:")
        print("python3 png_to_hpp.py input.png output.hpp [name]")
        sys.exit(1)

    input_file = sys.argv[1]
    output_file = sys.argv[2]

    name = sys.argv[3] if len(sys.argv) > 3 else "image"

    convert_png(input_file, output_file, name)
