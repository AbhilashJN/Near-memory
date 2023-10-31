gcc -c ../libr.c -o ../libr.o -pthread && 
ar rcs libr.a ../libr.o
# gcc -c test_addn.c -o test_addn.o && 
# gcc -o test_addn test_addn.o -L. ../libr.a

gcc -shared -o libsh.so ../shlib.c -fPIC
gcc -o arith_pim arith_pim.c -L. -lsh -lr -Wl,-rpath=. -fPIC -lm