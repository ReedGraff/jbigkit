# setup.py
from setuptools import setup, Extension
import sys

if sys.platform == 'win32':
    extra_compile_args = []
else:
    extra_compile_args = ['-Wno-unused-result']

jbig_extension = Extension(
    'jbigkitpy._jbigkitpy',
    sources=[
        'src/jbigkitpy/_jbigkit_wrapper.c',
        'src/jbigkitpy/jbigkit_c_source/libjbig/jbig.c',
        'src/jbigkitpy/jbigkit_c_source/libjbig/jbig_ar.c',
    ],
    include_dirs=['src/jbigkitpy/jbigkit_c_source/libjbig'],
    extra_compile_args=extra_compile_args
)

setup(
    name='jbigkitpy',
    version='0.2',
    author="Reed Graff",
    author_email="rangergraff@gmail.com",
    description='A Python wrapper for the jbig-kit C library.',
    package_dir={'': 'src'},
    packages=['jbigkitpy'],
    ext_modules=[jbig_extension],
    zip_safe=False,
)