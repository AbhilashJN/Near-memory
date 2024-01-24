gcc -c ../libr.c -o ../libr.o -pthread && 
ar rcs libr.a ../libr.o
# gcc -c test_addn.c -o test_addn.o && 
# gcc -o test_addn test_addn.o -L. ../libr.a

gcc -shared -o libsh.so ../shlib.c -fPIC
gcc -Ofast -o matrix_mul matrix_mul.c -L. -lsh -lr -Wl,-rpath=. -fPIC -lcblas -llapack -fsanitize=address -march=native -lm
# gcc -DDEBUG_LEVEL=2  -Ofast -o matrix_mul matrix_mul.c -L. -lsh -lr -Wl,-rpath=. -fPIC -lcblas -llapack -march=native -lm
