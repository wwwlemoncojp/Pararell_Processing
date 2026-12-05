#include <stdio.h>
#include <math.h>
#include <time.h>

#define N 100000000

int main()
{
    int i;

    clock_t start, end;

    float pi = 0.0f;

    start = clock();

    for (i = 0; i < N; i++)
    {
        pi += (float)(pow(-1, i) / (float)(2 * i + 1));
    }

    pi *= 4.0f;

    end = clock();

    printf("\n%.20f\n", pi);

    printf("\ntime : %lf", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}