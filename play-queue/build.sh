#!/usr/bin/env bash
# Builds PlayQueue.exe with Windhawk's clang (run from Git Bash).
set -e
cd "$(dirname "$0")"
WH="/c/Program Files/Windhawk/Compiler"
"$WH/bin/clang++.exe" --target=x86_64-w64-mingw32 -std=c++20 -O2 -municode -mwindows -DUNICODE -D_UNICODE -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -DNTDDI_VERSION=0x0A000008 \
    -static -s PlayQueue.cpp -lole32 -lshell32 -luuid -o PlayQueue.exe
ls -l PlayQueue.exe
