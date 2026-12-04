#!/bin/bash

# Script to compile and run C++ files with library support
# Usage: run_cpp.sh <directory> <filename> <filenameWithoutExt>

if [ "$#" -ne 3 ]; then
    echo "Usage: $0 <directory> <filename> <filenameWithoutExt>"
    exit 1
fi

DIR="$1"
FILENAME="$2"
FILENAME_WITHOUT_EXT="$3"

# Change to the directory
cd "$DIR" || exit 1

# Find Z3 library path
Z3_PATH=""
if [ -d z3 ]; then
    Z3_PATH="z3"
elif [ -d ../../libs/z3 ]; then
    Z3_PATH="../../libs/z3"
elif [ -d ../libs/z3 ]; then
    Z3_PATH="../libs/z3"
elif [ -d ../../../libs/z3 ]; then
    Z3_PATH="../../../libs/z3"
fi

# Find MD5 library path
MD5_PATH=""
if [ -d md5 ]; then
    MD5_PATH="md5"
elif [ -d ../../libs/md5 ]; then
    MD5_PATH="../../libs/md5"
elif [ -d ../libs/md5 ]; then
    MD5_PATH="../libs/md5"
elif [ -d ../../../libs/md5 ]; then
    MD5_PATH="../../../libs/md5"
fi

# Build compilation command
COMPILE_CMD="g++ -std=c++26 -O3 $FILENAME"

# Add Z3 library if found
if [ -n "$Z3_PATH" ]; then
    COMPILE_CMD="$COMPILE_CMD -I $Z3_PATH/include -L $Z3_PATH/bin -lz3 -Wl,-rpath,\"@loader_path/$Z3_PATH/bin\""
fi

# Add MD5 library if found (build static lib with libs/md5/build.sh if missing)
if [ -n "$MD5_PATH" ]; then
    if [ ! -f "$MD5_PATH/bin/libmd5.a" ] && [ -f "$MD5_PATH/build.sh" ]; then
        bash "$MD5_PATH/build.sh"
    fi
    if [ -f "$MD5_PATH/bin/libmd5.a" ]; then
        COMPILE_CMD="$COMPILE_CMD -I $MD5_PATH/include -L $MD5_PATH/bin -lmd5"
    fi
fi

COMPILE_CMD="$COMPILE_CMD -o $FILENAME_WITHOUT_EXT"

# Compile
eval "$COMPILE_CMD" || exit 1

# Fix library paths on macOS if Z3 is used
if [ -n "$Z3_PATH" ]; then
    if otool -L "$FILENAME_WITHOUT_EXT" 2>/dev/null | grep -q libz3.dylib; then
        install_name_tool -change libz3.dylib "@loader_path/$Z3_PATH/bin/libz3.dylib" "$FILENAME_WITHOUT_EXT" 2>/dev/null || true
    fi
fi

# Run the executable
./"$FILENAME_WITHOUT_EXT"

