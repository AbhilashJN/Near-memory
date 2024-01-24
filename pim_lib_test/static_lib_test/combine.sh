#!bin/bash

gcc -c ../dymstatic_lib/lib_files/libr.c -o ../dymstatic_lib/lib_files/libr.o && 
ar rcs libr.a ../dymstatic_lib/lib_files/libr.o

gcc -shared -o libsh.so ../dymstatic_lib/lib_files/shlib.c -fPIC