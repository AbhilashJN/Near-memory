#!bin/bash

gcc -o test_addn test_addn.c -L. -lr -lsh -Wl,-rpath=. -fPIC