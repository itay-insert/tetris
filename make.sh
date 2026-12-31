#!/bin/bash
mkdir -p build


set -e

cd "$(dirname "$0")"

cmake -S ./Src -B ./build/ 
cmake --build ./build

