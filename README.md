# How to compile the project

First, you have to have cmake and make installed in your terminal. Check this by running:

```bash
cmake --version
cmake version 3.28.3

CMake suite maintained and supported by Kitware (kitware.com/cmake).

make --version
GNU Make 4.3
Built for x86_64-pc-linux-gnu
Copyright (C) 1988-2020 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.
```

Then cd into the cloned Git project and create a directory for your project build. This directory is automatically ignored by Git.
```bash
cd two_dim_packing_problem
mkdir build
cd build
```

In that directory you can compile the project by first configuring with `cmake` and then compiling:
```bash
cmake ..
make
```

Running `make` automatically recognizes which files and lines have changed since previous compile, and therefore it is much more efficient than `g++` for instance.

`make` generates the executable defined in the file `CMakeLists.txt`. Run that with: 
```bash
./run_sim.exe
```