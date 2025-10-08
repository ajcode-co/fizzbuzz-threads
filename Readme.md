# FizzBuzz Demo (C++ / CMake)

## Install CMake
**Windows:** https://cmake.org/download/  
**Linux (Debian/Ubuntu):**
```bash
sudo apt update
sudo apt install cmake
```

## How to compile

### Windows (MinGW-w64)
```bat
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
cmake --build .
```

### Linux
```bash
mkdir -p build
cd build
cmake ..
cmake --build .
```

## How to execute
**Windows:**
```bat
./fizzbuzz-demo.exe
```
**Linux:**
```bash
./fizzbuzz-demo
```
