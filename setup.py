from setuptools import Extension, setup

hue_module = Extension(
    name="huecore",
    sources=["include/huecore.cpp"],
    include_dirs=["include"],
    language="c++",
    extra_compile_args=["-std=c++17"],  # On Windows MSVC, use ["/std:c++17"] instead
)

setup(
    name="hueobject",
    version="0.1.0",
    ext_modules=[hue_module],
)
