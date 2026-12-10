#include <stdio.h>
#include <math.h>
#include <time.h>
#include <omp.h>

#define N 100000000

int main()
{
    int i;

    double start, end;

    float pi = 0.0f;

    start = omp_get_wtime();

#pragma omp parallel
    {
        printf("%d", omp_get_num_threads());

#pragma omp for reduction(+ : pi)
        for (i = 0; i < N; i++)
        {
            pi += (float)(pow(-1, i) / (float)(2 * i + 1));
            // pi += (float)(pow(-1, i + 1) / (float)(2 * (i + 1) + 1));
            // pi += (float)(pow(-1, i + 2) / (float)(2 * (i + 2) + 1));
            // pi += (float)(pow(-1, i + 3) / (float)(2 * (i + 3) + 1));
            // pi += (float)(pow(-1, i + 4) / (float)(2 * (i + 4) + 1));
            // pi += (float)(pow(-1, i + 5) / (float)(2 * (i + 5) + 1));
            // pi += (float)(pow(-1, i + 6) / (float)(2 * (i + 6) + 1));
            // pi += (float)(pow(-1, i + 7) / (float)(2 * (i + 7) + 1));
            // pi += (float)(pow(-1, i + 8) / (float)(2 * (i + 8) + 1));
            // pi += (float)(pow(-1, i + 9) / (float)(2 * (i + 9) + 1));
            // pi += (float)(pow(-1, i + 10) / (float)(2 * (i + 10) + 1));
            // pi += (float)(pow(-1, i + 11) / (float)(2 * (i + 11) + 1));
            // pi += (float)(pow(-1, i + 12) / (float)(2 * (i + 12) + 1));
            // pi += (float)(pow(-1, i + 13) / (float)(2 * (i + 13) + 1));
            // pi += (float)(pow(-1, i + 14) / (float)(2 * (i + 14) + 1));
            // pi += (float)(pow(-1, i + 15) / (float)(2 * (i + 15) + 1));
        }
    }

    pi *= 4.0f;

    end = omp_get_wtime();

    printf("\n%.20f\n", pi);

    printf("\ntime : %lf", (double)(end - start));

    return 0;
}