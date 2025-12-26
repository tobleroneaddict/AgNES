#!/bin/bash
g++ *.cpp \
    $(pkg-config --cflags --libs sdl3) \
    -O3 -o main