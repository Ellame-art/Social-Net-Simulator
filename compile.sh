#!/bin/bash
# Compile the main.cpp file

g++ -std=c++17 -O2 -o SocialNet main.cpp

# Check if compilation succeeded
if [ $? -eq 0 ]; then
    echo "Compilation successful. Executable created: ./SocialNet"
    echo "Run the program by typing: ./SocialNet"
else
    echo "Compilation failed. Please check for errors."
fi
