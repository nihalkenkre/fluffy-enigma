from setuptools import Extension, setup

ext = Extension(name="vulkan",
                sources=[
                    "vulkan/main.c", "vulkan/utils.c", "vulkan/vulkan_objects.cpp", "../volk/volk.c"],
                include_dirs=['../volk/',
                              '../Vulkan-Headers/build/install/include'],
                extra_compile_args=["/std:c++20"],
                )

setup(ext_modules=[ext])
