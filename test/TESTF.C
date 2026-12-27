#include <stdio.h>
#include <float.h>
#include <limits.h>

int main()
{
    float d;
    long e;
    int i;

    d = 1.5;
    printf("(long)1.5   = %ld   expected 1\n", (long)d);
    d = 2.75;
    printf("(long)2.75  = %ld   expected 2\n", (long)d);
    d = -1.5;
    printf("(long)-1.5  = %ld   expected -1\n", (long)d);
    d = 0.5;
    printf("(int)0.5    = %d   expected 0\n", (int)d);

    /* Do a sweep of floating point values */

    d = -9876543.21 ; /* large negative number */

    for (i=0;i<31;i++) {
	e = 2L << i;
	printf("(long)%f = %ldL\n", d, (long)d);
	d = d + (float) e; /* add increasing power of 2 value */
	}

    return 0;
}
