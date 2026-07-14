#!/bin/bash

cmake -S . -B build
cmake --build build
./build/radar_simulator