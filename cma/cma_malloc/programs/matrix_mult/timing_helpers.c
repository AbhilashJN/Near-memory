#include <sys/time.h>
#include <stdio.h>

double getdeltatimeofday(struct timeval *begin, struct timeval *end)
{
    return (end->tv_sec + end->tv_usec * 1.0 / 1000000) -
           (begin->tv_sec + begin->tv_usec * 1.0 / 1000000);
}

void print_stats(double timedelta)
{
    printf("Total runtime: %lf seconds\n", timedelta);
}