cmake_minimum_required(VERSION 3.10)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
project(vulkan LANGUAGES C CXX)

find_package(Python COMPONENTS Interpreter Development.Module REQUIRED)
python_add_library(vulkan MODULE main.c utils.c ../../volk/volk.c vulkan_objects.cpp WITH_SOABI)

target_include_directories(${PROJECT_NAME} PRIVATE ../../volk ../../vma/include ../../Vulkan-Headers/build/install/include)
set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 23)
set_property(TARGET ${PROJECT_NAME} PROPERTY C_STANDARD 17)

install(TARGETS ${PROJECT_NAME} DESTINATION .)