# runner.py
import sys
from PIL import Image, ImageOps
import jbigkitpy as jbig

def usage():
    print(f"Usage:", file=sys.stderr)
    print(f"  python {sys.argv[0]} decode <input.jbg> <output.png>", file=sys.stderr)
    print(f"  python {sys.argv[0]} encode <input.png> <output.jbg>", file=sys.stderr)
    sys.exit(1)

def run_decode(input_path, output_path):
    print(f"Decoding '{input_path}' to '{output_path}'...")
    try:
        with open(input_path, 'rb') as f:
            jbig_file_data = f.read()

        bitmap_data, width, height = jbig.decode(jbig_file_data)
        
        # Load the raw bitmap into Pillow.
        # jbig-kit uses PBM format (1=black, 0=white)
        # Pillow's '1' mode uses (1=white, 0=black)
        # So we must invert the image.
        img_from_raw = Image.frombytes('1', (width, height), bitmap_data)
        img_inverted = ImageOps.invert(img_from_raw)
        img_inverted.save(output_path)
            
        print("Decode successful.")
    except Exception as e:
        print(f"An error occurred during decoding: {e}", file=sys.stderr)
        sys.exit(1)

def run_encode(input_path, output_path):
    print(f"Encoding '{input_path}' to '{output_path}'...")
    try:
        # 1. Open image with Pillow and convert to black and white ('1' mode)
        with Image.open(input_path) as img:
            img_bw = img.convert('1')
            width, height = img_bw.size
            bitmap_data = img_bw.tobytes()

        # 2. Invert the data for jbig-kit
        # Pillow '1' mode: 0=black, 255=white. Packed bits are 0 for black, 1 for white.
        # jbig-kit (PBM): 1=black, 0=white.
        # We need to flip every bit.
        inverted_bitmap_data = bytes(b ^ 0xFF for b in bitmap_data)

        # 3. Call our C extension encoder
        jbig_data = jbig.encode(inverted_bitmap_data, width, height)

        # 4. Write the output JBIG file
        with open(output_path, 'wb') as f:
            f.write(jbig_data)

        print("Encode successful.")
    except Exception as e:
        print(f"An error occurred during encoding: {e}", file=sys.stderr)
        sys.exit(1)


def main():
    if len(sys.argv) != 4:
        usage()
        
    mode = sys.argv[1]
    input_path = sys.argv[2]
    output_path = sys.argv[3]

    if mode == 'decode':
        run_decode(input_path, output_path)
    elif mode == 'encode':
        run_encode(input_path, output_path)
    else:
        print(f"Error: Unknown mode '{mode}'", file=sys.stderr)
        usage()

if __name__ == '__main__':
    main()
# python runner.py encode .\assets\flower.jpg flower.jbig
# python runner.py decode .\assets\flower.jbig flower.png  