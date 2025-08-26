# setup.py
from setuptools import setup, Extension
import sys

# Define platform-specific compiler arguments
if sys.platform == 'win32':
    # MSVC on Windows doesn't use or need the '-Wno-unused-result' flag.
    extra_compile_args = []
else:
    # For GCC/Clang on Linux, macOS, etc.
    extra_compile_args = ['-Wno-unused-result']

# Define the C extension module
jbig_extension = Extension(
    'jbigkitpy._jbigkitpy',  # Note the name change to match the wrapper
    sources=[
        'src/jbigkitpy/_jbigkit_wrapper.c',  # Our new wrapper
        'src/jbigkitpy/jbigkit_c_source/libjbig/jbig.c',
        'src/jbigkitpy/jbigkit_c_source/libjbig/jbig_ar.c',
    ],
    # The include path needs to point to the directory containing jbig.h
    include_dirs=['src/jbigkitpy/jbigkit_c_source/libjbig'],
    extra_compile_args=extra_compile_args
)

setup(
    name='jbigkitpy',
    version='0.1',
    author="Your Name",
    author_email="your.email@example.com",
    description='A Python wrapper for the jbig-kit C library.',
    # Tells setuptools where to find the packages
    package_dir={'': 'src'},
    # Lists the package to include. Must match the directory name.
    packages=['jbigkitpy'],
    # Lists the C extensions to build
    ext_modules=[jbig_extension],
    zip_safe=False,
)