mm_cpu:
	gcc -Ofast -o matrix_cpu matrix_cpu.c -lcblas -llapack -fopenmp -march=native

mm_cpu_veri:
	gcc -DDEBUG_LEVEL=2 -Ofast -o matrix_cpu_veri matrix_cpu.c -lcblas -llapack -fopenmp -march=native