# This tells the build system how to compile your project. It's very short for a simple app.

cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(
    my_rgb_led
)

target_sources(
    app 
    PRIVATE 
    src/main.c
)