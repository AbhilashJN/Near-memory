/* Time function that calculates time between start and end */
double getdeltatimeofday(struct timeval *begin, struct timeval *end);

/* Stats function that prints the time taken and other statistics that you wish
 * to provide.
 */
void print_stats(double timedelta);