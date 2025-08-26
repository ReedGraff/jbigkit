"""
Python wrapper for the jbig-kit C library.
"""
from ._jbigkitpy import decode as _decode, encode as _encode

def decode(jbig_data: bytes) -> tuple[bytes, int, int]:
    """
    Decodes a JBIG1 image data stream into a raw bitmap.
    
    The returned bitmap uses the PBM convention where a set bit (1) is
    black and a clear bit (0) is white. Pillow's '1' mode expects the
    opposite, so you may need to invert the data.
    
    Args:
        jbig_data: A bytes object containing the JBIG1 file data.
        
    Returns:
        A tuple containing:
        - bytes: The raw, packed, 1-bit-per-pixel bitmap data.
        - int: The width of the image.
        - int: The height of the image.
        
    Raises:
        RuntimeError: If the JBIG data is invalid or a decoding error occurs.
    """
    return _decode(jbig_data)

def encode(bitmap_data: bytes, width: int, height: int) -> bytes:
    """
    Encodes a raw bitmap into a JBIG1 image data stream.

    The input bitmap must use the PBM convention where a set bit (1) is
    black and a clear bit (0) is white. If your data comes from a source
    like Pillow's '1' mode, you must invert the bytes first.

    Args:
        bitmap_data: A bytes object containing the raw, packed, 1-bit-per-pixel bitmap.
        width: The width of the image in pixels.
        height: The height of the image in pixels.

    Returns:
        A bytes object containing the JBIG1 file data.

    Raises:
        RuntimeError: If an encoding error occurs.
    """
    return _encode(bitmap_data, width, height)


__all__ = ['decode', 'encode']
__version__ = '0.2'