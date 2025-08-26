import sys
"""
Python wrapper for the jbig-kit C library.
"""

# Import the functions from the compiled C extension module.
# The 'from ._jbigkitpy' is a relative import that finds the compiled
# .pyd or .so file inside the jbigkitpy package.
try:
    from ._jbigkitpy import jbg_to_pbm, decode
except ImportError as e:
    print("Error: Could not import the compiled C extension '_jbigkitpy'.", file=sys.stderr)
    print("Please make sure the project has been built and installed again after changes,", file=sys.stderr)
    print("e.g., by running 'pip install -e .'", file=sys.stderr)
    raise e

# This makes `from jbigkitpy import jbg_to_pbm, decode` possible.
__all__ = ['jbg_to_pbm', 'decode']
__version__ = '0.2'