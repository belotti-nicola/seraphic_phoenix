#!/bin/sh

./build.sh Debug
cd ../build/
ctest -T memcheck

