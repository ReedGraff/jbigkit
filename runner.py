# runner.py
import sys
from PIL import Image, ImageOps
import jbigkitpy as jbig

def main():
    """
    Example usage: python runner.py <input.jbg> <output.png>
    """
    if len(sys.argv) != 3:
        print(f"Usage: python {sys.argv[0]} <input.jbg> <output.png>", file=sys.stderr)
        print("Example: python runner.py src/jbigkitpy/jbigkit_c_source/examples/ccitt1.jbg output.png")
        sys.exit(1)

    input_path = sys.argv[1]
    output_path = sys.argv[2]

    print(f"Converting '{input_path}' to '{output_path}' using Pillow...")

    try:
        # 1. Read the input JBIG file as bytes
        with open(input_path, 'rb') as f:
            jbig_file_data = f.read()

        # 2. Use our new wrapper to get the raw bitmap and dimensions
        # This returns a tuple: (raw_bitmap_bytes, width, height)
        bitmap_data, width, height = jbig.decode(jbig_file_data)

        # 3. Load the raw bitmap into a Pillow Image object
        # Mode '1' is for 1-bit black and white images.
        # The size is a (width, height) tuple.
        # The data is the raw pixel data.
        img = ImageOps.invert(Image.frombytes('1', (width, height), bitmap_data))

        # 4. Save the image using Pillow's powerful save method
        img.save(output_path)
            
        print("Conversion successful.")

    except FileNotFoundError:
        print(f"Error: Input file not found at '{input_path}'", file=sys.stderr)
    except Exception as e:
        print(f"An error occurred: {e}", file=sys.stderr)

if __name__ == '__main__':
    main()