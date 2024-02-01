#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <math.h>
#include <mpi.h>
#include "knn.h"
#include "matrix.h"

#include "../../dymstatic_lib/lib_files/libr.h"
#include "../../dymstatic_lib/lib_files/shlib.h"
#include "../../dymstatic_lib/lib_files/wrap_knn.h"

#ifdef BLOCKING_COMMUNICATIONS
    #include "distributed_knn_blocking.h"
#else
    #include "distributed_knn.h"
#endif


int verify_classification(char *results_fn, int k, double actual);
int verify_search(char *indexes_fn, int points, int k,
                  struct KNN_Pair **actual, int processes, int rank);
double get_elapsed_time(struct timeval start, struct timeval stop);


int main(int argc, char *argv[])
{
	if (argc < 4) {
		printf("Required args: data_filename, labels_filename, k\n");
		exit(-1);
	}

    char *data_fn = argv[1];  // Filename of data matrix.
    char *labels_fn = argv[2];  // Filename of labels matrix.
    int k = atoi(argv[3]);  // Number of nearest neighbors to be used for search.

    char *test_fn = NULL;  // Filename of the file with precalculated results
                           // for testing.

    // That file is not a prerequisite, so if not supplied it's just fine.
    // Just won't compare final results, against precalculated ones.
    if (argc >= 5) test_fn = argv[4];

    char *test_indexes_fn = NULL;  // Filename of the file with precalculated
                                   // indexes of knn search used for testing.
    // That file is not a prerequisite too, but it is expected to be provided
    // only when the file for final accuracy testing has been provided.
    if(argc >= 6) test_indexes_fn = argv[5];

    int tasks_num;  // Tasks in MPI_COMM_WORLD.
	int rank;       // Task ID of current task, in MPI_COMM_WORLD.
    int next_task;  // ID of next task in ring topology.
    int prev_task;  // ID of previous task in ring topology.

    struct timeval start, stop;

	MPI_Init(&argc, &argv);
	MPI_Comm_size(MPI_COMM_WORLD, &tasks_num);
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    next_task = rank + 1;
    prev_task = rank - 1;
    if (rank == tasks_num - 1) next_task = 0;
    if (rank == 0) prev_task = tasks_num - 1;

    matrix_t *initial_data = matrix_load_in_chunks(data_fn, tasks_num, rank);
    if (!initial_data) {
        printf("ERROR: Failed to load data matrix in task %d.\n", rank);
        MPI_Finalize();
        exit(-1);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    gettimeofday(&start, NULL);

    struct KNN_Pair **results = knn_search_distributed_pim(
            initial_data, k, prev_task, next_task, tasks_num);

    MPI_Barrier(MPI_COMM_WORLD);
    gettimeofday(&stop, NULL);

    if (rank == MPI_MASTER) {
        printf("Knn Search using %d processes took: %.2f secs.\n",
               tasks_num, get_elapsed_time(start, stop));
    }

    if (test_indexes_fn && strcmp(test_indexes_fn, "")) {
        int rc = verify_search(test_indexes_fn, matrix_get_rows(initial_data),
                               k, results, tasks_num, rank);

        if (rc < 0) rc = 3 * tasks_num;
        int st;
        MPI_Reduce(&rc, &st, 1, MPI_INT, MPI_SUM, MPI_MASTER, MPI_COMM_WORLD);

        if (rank == MPI_MASTER) {
            if (st == tasks_num) printf("Knn Search Test: SUCCESS\n");
            else if (st < tasks_num) printf("Knn Search Test: FAIL\n");
        }
    }

    matrix_t *labels = matrix_load_in_chunks(labels_fn, tasks_num, rank);
    if (!labels) {
        printf("ERROR: Failed to load labels matrix in task %d.\n", rank);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    gettimeofday(&start, NULL);

    matrix_t *labeled_results = knn_labeling_distributed(
            results, matrix_get_rows(initial_data), k,
            labels, prev_task, next_task, tasks_num
    );
    KNN_Pair_destroy_table(results, matrix_get_rows(initial_data));

    matrix_t *classified = knn_classify(labeled_results);

    MPI_Barrier(MPI_COMM_WORLD);
    gettimeofday(&stop, NULL);

    if (rank == MPI_MASTER) {
        printf("knn classification using %d processes took: %.2f secs.\n",
               tasks_num, get_elapsed_time(start, stop));
    }

    int valid = 0;
    for (int i = 0; i < matrix_get_rows(classified); i++) {
        if (matrix_get_cell(classified, i, 0) ==
            matrix_get_cell(labels, i, 0))
        {
            valid++;
        }
    }

    int *success = NULL;
    int *total = NULL;

    if (rank == MPI_MASTER) {
        success = (int *) malloc(sizeof(int) * tasks_num);
        total = (int *) malloc(sizeof(int) * tasks_num);
    }

    int current_points = matrix_get_rows(classified);

    MPI_Gather(&valid, 1, MPI_INT, success, 1, MPI_INT,
               MPI_MASTER, MPI_COMM_WORLD);
    MPI_Gather(&current_points, 1, MPI_INT, total, 1, MPI_INT,
               MPI_MASTER, MPI_COMM_WORLD);

    if (rank == MPI_MASTER) {
        int total_valid = 0;
        int total_all = 0;
        for (int i = 0; i < tasks_num; i++) {
            total_valid += success[i];
            total_all += total[i];
        }

        free(success);
        free(total);

        double accuracy = ((double) total_valid / (double) total_all) * 100.0;
        printf("k = %d - classification accuracy: %2.1f %%\n", k, accuracy);

        if (test_fn && strcmp(test_fn, ""))
            verify_classification(test_fn, k, accuracy);
    }

	matrix_destroy(initial_data);
    matrix_destroy(labels);
    matrix_destroy(classified);

    MPI_Finalize();

    return 0;
}

double get_elapsed_time(struct timeval start, struct timeval stop)
{
    double elapsed_time = (stop.tv_sec - start.tv_sec) * 1.0;
    elapsed_time += (stop.tv_usec - start.tv_usec) / 1000000.0;
    return elapsed_time;
}

int verify_classification(char *results_fn, int k, double actual)
{
    matrix_t *results = matrix_load_in_chunks(results_fn, 1, 0);

    if (!results) {
        printf("ERROR: Failed to load precalculated results file.\n");
        return -1;
    }

    if (matrix_get_rows(results) < k) {

        printf("\tNo precalculated result is contained in %s for k = %d.\n",
               results_fn, k);
        return -1;
    }

    int pass = 1;

    if (abs(matrix_get_cell(results, k-1, 0) - actual) < 0.1) {
        printf("Classification Test: SUCCESS\n");
    }
    else {
        printf("Classification Test: FAIL\n");
        pass = 0;
    }

    return pass;
}


int verify_search(char *indexes_fn, int points, int k,
                  struct KNN_Pair **actual, int processes, int rank)
{
    matrix_t *indexes = matrix_load_in_chunks(indexes_fn, processes, rank);

    if (!indexes) {
        printf("ERROR: Failed to load precalculated indexes file.\n");
        return -1;
    }

    if (matrix_get_rows(indexes) < points || matrix_get_cols(indexes) < k) {
        printf("No precalculated indexes results contained in %s for k = %d",
               indexes_fn, k);
        return -1;
    }

    int pass = 1;

    for (int i = 0; i < points; i++) {
        for (int j = 0; j < k; j++) {
            if (actual[i][j].index != ((int) matrix_get_cell(indexes, i, j))) {

                int index = matrix_get_cell(indexes, i, j);
                double dist = actual[i][j].distance;
                int found = 0;

                // Search for same distance neighbors backwards.
                int new_j = j - 1;
                while(!found && new_j > -1 && actual[i][new_j].distance == dist) {
                    if (actual[i][new_j].index == index) found = 1;
                    new_j--;
                }

                // Search for same distance neighbors forward.
                new_j = j + 1;
                while(!found && new_j < k && actual[i][new_j].distance == dist) {
                    if (actual[i][new_j].index == index) found = 1;
                    new_j++;
                }

                if (new_j == k) {
                    while(!found && new_j < matrix_get_cols(indexes)) {
                        if (actual[i][j].index == matrix_get_cell(indexes, i, new_j)) {
                            found = 1;
                        }
                        new_j++;
                    }
                }

                if (!found && j == (matrix_get_cols(indexes)-1)) found = 1;

                if (!found) {
                    pass = 0;
                    break;
                }
                else pass = 1;
            }
        }
        if (!pass) break;
    }

    return pass;
}
