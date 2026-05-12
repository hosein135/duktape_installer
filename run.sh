#!/bin/bash

# 1. Define the paths (Adjust 'x64-linux' if yours is different!)
VCPKG_ROOT="./vcpkg/installed/x64-linux"

# 2. Compile
echo "Compiling..."
gcc main.c -o my_js_runner \
  -I./vcpkg/installed/x64-linux/include \
  -L./vcpkg/installed/x64-linux/lib \
  -lduktape -lm

# 3. Check if compilation succeeded before running
if [ $? -eq 0 ]; then
    echo "Running JS project..."
    ./my_js_runner
else
    echo "Compilation failed!"
fi