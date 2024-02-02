CC=mpicc
CFLAGS=-O3 -Wall -Wextra -lm -fopenmp -std=c99
# INCLUDE_DIRS = -I../../dymstatic_lib/lib_files

results=""
indexes=""

all: non_blocking non_blocking_pim

non_blocking: bin_dir
	$(CC) source/testing.c source/distributed_knn.c source/knn.c source/matrix.c \
		-o bin/non_blocking_knn $(CFLAGS)

non_blocking_pim: bin_dir
	$(CC) source/testing_pim.c source/distributed_knn.c source/knn.c source/matrix.c \
		-o bin/non_blocking_knn_pim $(CFLAGS) -L. -lr -lsh -Wl,-rpath=. -fPIC -D USEPIM

# blocking: bin_dir
# 	$(CC) source/testing.c source/distributed_knn_blocking.c source/knn.c source/matrix.c \
# 		-o bin/blocking_knn $(CFLAGS) -D BLOCKING_COMMUNICATIONS

bin_dir:
	mkdir -p bin

run:
	mpirun -np $(p) ./bin/non_blocking_knn dataset/mnist_train.karas \
			dataset/mnist_train_labels.karas $(p) dataset/mnist_train_results.karas \
			dataset/mnist_train_results_indexes.karas

runp:
	mpirun -np $(p) ./bin/non_blocking_knn $(data) $(labels) $(k) $(results) $(indexes)

run_pim:
	mpirun -np $(p) ./bin/non_blocking_knn_pim dataset/mnist_train.karas \
			dataset/mnist_train_labels.karas $(p) dataset/mnist_train_results.karas \
			dataset/mnist_train_results_indexes.karas

run_p:
	mpirun -np $(p) ./bin/non_blocking_knn_pim $(data) $(labels) $(k) $(results) $(indexes)

# run_blocking:
# 	mpirun -np $(p) ./bin/blocking_knn dataset/mnist_train.karas \
# 			dataset/mnist_train_labels.karas 30 dataset/mnist_train_results.karas \
# 			dataset/mnist_train_results_indexes.karas

# runp_blocking:
# 	mpirun -np $(p) ./bin/blocking_knn $(data) $(labels) $(k) $(results) $(indexes)

purge:
	-rm bin/*

clean:
	-rm bin/*.o
