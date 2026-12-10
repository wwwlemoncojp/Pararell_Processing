#include <stdio.h>
#include <omp.h>
#include <time.h>
#include <stdlib.h>

#define Max 256

double start, end;

float **a, **b, **c, **hc;

int main()
{
    int i, j, k;

    a = (float **)malloc(Max * sizeof(float *));
    b = (float **)malloc(Max * sizeof(float *));
    hc = (float **)malloc(Max * sizeof(float *));

    for (i = 0; i < Max; i++)
    {
        a[i] = (float *)malloc(sizeof(float) * Max);
        b[i] = (float *)malloc(sizeof(float) * Max);
        hc[i] = (float *)malloc(sizeof(float) * Max);
    }

    for (i = 0; i < Max; i++)
    {
        for (j = 0; j < Max; j++)
        {
            a[i][j] = i * j * 1.e0f;
            b[i][j] = i * j * 2.e0f;
            hc[i][j] = 0;
        }
    }

    printf("\n");

    start = omp_get_wtime();

#pragma omp parallel num_threads(1)
    {
        printf("%d", omp_get_num_threads());

#pragma omp for private(j, k)

        for (i = 0; i < Max; i++)
        {
            // printf("%d, %d\n", i, j);
            for (j = 0; j < Max; j++)
            {
                for (k = 0; k < Max; k++)
                {
                    hc[j][i] += a[j][k] * b[k][i];
                }
                // printf("hc[%d][%d] : %d @ %d\n", i, j, omp_get_thread_num(), omp_get_num_threads());
            }
        }
    }
    end = omp_get_wtime();

    printf("\nCal End\n");
    printf("\nProcessing Time : %.10lf [s]", (double)(end - start));

    for (i = 0; i < Max; i++)
    {
        free(a[i]);
        free(b[i]);
        free(hc[i]);
    }

    free(a);
    free(b);
    free(hc);

    return 0;
}