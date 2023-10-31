#ifndef __TEST_FUNCS__
#define __TEST_FUNCS__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
// #include 

#include <assert.h>

#include <alloca.h>

static int64_t maxvtx, nv, sz;
static int64_t * restrict xoff; /* Length 2*nv+2 */
static int64_t * restrict xadjstore; /* Length MINVECT_SIZE + (xoff[nv] == nedge) */
static int64_t * restrict xadj;

#define XOFF(k) (xoff[2*(k)])
#define XENDOFF(k) (xoff[1+2*(k)])

// typedef struct {
//   uint64_t *start;
//   uint64_t *end;
// } bitmap_t;

int64_t
int64_fetch_add (int64_t* p, int64_t incr)
{
  return __sync_fetch_and_add (p, incr);
  
}
int64_t
int64_casval(int64_t* p, int64_t oldval, int64_t newval)
{
  return __sync_val_compare_and_swap (p, oldval, newval);
}
int
int64_cas(int64_t* p, int64_t oldval, int64_t newval)
{
  return __sync_bool_compare_and_swap (p, oldval, newval);
}

// int64_t
// bfs_bottom_up_step(int64_t *bfs_tree, bitmap_t *past, bitmap_t *next)
// {
//   // OMP("omp single") ;
//   #pragma omp single
//     bm_swap(past, next);
  
//   // OMP("omp barrier");
//    #pragma omp barrier
//   bm_reset(next);
//   static int64_t awake_count;
//   // OMP("omp single");
//   #pragma omp single
//     awake_count = 0;
//     #pragma omp barrier

//   // OMP("omp barrier");
//   // OMP("omp for reduction(+ : awake_count)");
//   #pragma omp parallel for reduction(+: awake_count)
//     for (int64_t i=0; i<nv; i++) {
//       if (bfs_tree[i] == -1) {
// 	  for (int64_t vo = XOFF(i); vo < XENDOFF(i); vo++) {
// 	    const int64_t j = xadj[vo];
// 	  if (bm_get_bit(past, j)) {
// 	    // printf("%lu\n",i);
// 	    bfs_tree[i] = j;
// 	    bm_set_bit_atomic(next, i);
// 	    awake_count++;
// 	    break;
// 	  }
// 	}
//       }
//     }
//      #pragma omp barrier
//   // OMP("omp barrier");
//   return awake_count;
// }

// #if defined(_OPENMP)
// #if defined(__GNUC__)||defined(__INTEL_COMPILER)
// int64_t
// int64_fetch_add (int64_t* p, int64_t incr)
// {
//   return __sync_fetch_and_add (p, incr);
// }
// int64_t
// int64_casval(int64_t* p, int64_t oldval, int64_t newval)
// {
//   return __sync_val_compare_and_swap (p, oldval, newval);
// }
// int
// int64_cas(int64_t* p, int64_t oldval, int64_t newval)
// {
//   return __sync_bool_compare_and_swap (p, oldval, newval);
// }
// #else
// /* XXX: These are not correct, but suffice for the above uses. */
// int64_t
// int64_fetch_add (int64_t* p, int64_t incr)
// {
//   int64_t t;
//   OMP("omp critical") {
//     t = *p;
//     *p += incr;
//   }
//   OMP("omp flush (p)");
//   return t;
// }
// int64_t
// int64_casval(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int64_t v;
//   OMP("omp critical (CAS)") {
//     v = *p;
//     if (v == oldval)
//       *p = newval;
//   }
//   OMP("omp flush (p)");
//   return v;
// }
// int
// int64_cas(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int out = 0;
//   OMP("omp critical (CAS)") {
//     int64_t v = *p;
//     if (v == oldval) {
//       *p = newval;
//       out = 1;
//     }
//   }
//   OMP("omp flush (p)");
//   return out;
// }
// #endif
// #else
// int64_t
// int64_fetch_add (int64_t* p, int64_t incr)
// {
//   int64_t t = *p;
//   *p += incr;
//   return t;
// }
// int64_t
// int64_casval(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int64_t v = *p;
//   if (v == oldval)
//     *p = newval;
//   return v;
// }
// int
// int64_cas(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int64_t v = *p;
//   int out = 0;
//   if (v == oldval) {
//     *p = newval;
//     out = 1;
//   }
//   return out;
// }
// #endif

// void display_result(const int* re){
//     pid_t pid = getpid();
//     printf("PID %d: \n", pid);
//     for (int i = 0; i < n; i++)
//         printf("%d ", re[i]);
//     printf("\n");
// }

// int64_t
// int64_fetch_add (int64_t* p, int64_t incr)
// {
//   int64_t t = *p;
//   *p += incr;
//   return t;
// }
// int64_t
// int64_casval(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int64_t v = *p;
//   if (v == oldval)
//     *p = newval;
//   return v;
// }
// int
// int64_cas(int64_t* p, int64_t oldval, int64_t newval)
// {
//   int64_t v = *p;
//   int out = 0;
//   if (v == oldval) {
//     *p = newval;
//     out = 1;
//   }
//   return out;
// }

// static void
// scatter_edge (const int64_t i, const int64_t j)
// {
//   int64_t where;
//   where = int64_fetch_add (&XENDOFF(i), 1);
//   xadj[where] = j;
// }

// int* result_add(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] + b[i];
//     }
//     // display_result(c);
//     return c;
// }

// int* result_mul(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] * b[i];
//     }   
//     // display_result(c);
//     return c;
// }

// int* result_min(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] - b[i];
//     }
//     // display_result(c);
//     return c;
// }

// int* result_addn(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] + b[i];
//     }
//     // display_result(c);
//     return c;
// }

// int* result_muln(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] * b[i];
//     }   
//     // display_result(c);
//     return c;
// }

// int* result_minn(int* a, int* b) {
//     int* c = (int*)malloc(n * sizeof(int));
//     for (int i = 0; i < n; i++) {
//         c[i] = a[i] - b[i];
//     }
//     // display_result(c);
//     return c;
// }

// int dcmp (const void *a, const void *b)
// {   pid_t pid = getpid();
//     // printf("PID %d: \n", pid);

//   const double da = *(const double*)a;
//   const double db = *(const double*)b;
//   if (da > db) return 1;
//   if (db > da) return -1;
//   if (da == db) return 0;
//   fprintf (stderr, "No NaNs permitted in output.\n");
//   abort ();
//   return 0;
// }

int* allocate_space(int size){
    int* tmp = (int*)malloc(size * sizeof(int));
    return tmp;
}

#endif