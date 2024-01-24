CC = gcc
CFLAGS = -Ofast -fopenmp -march=native
LDFLAGS = -L. -lsh -lr -Wl,-rpath=. -fPIC -fsanitize=address -lm

INCLUDE_DIRS = -I../dymstatic_lib/lib_files

# Targets for CPU version
mm_cpu: matrix_cpu.c
	$(CC) $(CFLAGS) $(INCLUDE_DIRS) -o matrix_cpu matrix_cpu.c -lcblas -llapack $(LDFLAGS)

arith_cpu: arith_cpu.c
	$(CC) $(INCLUDE_DIRS) -o arith_cpu arith_cpu.c

mm_cpu_veri: matrix_cpu.c
	$(CC) -DDEBUG_LEVEL=2 $(CFLAGS) $(INCLUDE_DIRS) -o matrix_cpu_veri matrix_cpu.c -lcblas -llapack $(LDFLAGS)

# Targets for PIM version
mm_pim: matrix_mul.c
	$(CC) $(CFLAGS) $(INCLUDE_DIRS) -o matrix_mul matrix_mul.c -lcblas -llapack $(LDFLAGS)

arith_pim: arith_pim.c
	$(CC) $(INCLUDE_DIRS) -o arith_pim arith_pim.c $(LDFLAGS)

all: mm_cpu arith_cpu mm_cpu_veri mm_pim arith_pim

clean:
	rm -f matrix_cpu arith_cpu matrix_cpu_veri matrix_mul arith_pim
