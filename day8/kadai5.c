#include <stdio.h>
#include <omp.h>
#include <time.h>
#include <stdlib.h>

#define Max 2048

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
#pragma omp parallel
    {
        printf("%d", omp_get_num_threads());

#pragma omp for private(j, k)

        for (i = 0; i < Max; i++)
        {
            // printf("%d, %d\n", i, j);
            for (j = 0; j < Max; j += 16)
            {
                for (k = 0; k < Max; k++)
                {
                    hc[i][j] += a[i][k] * b[k][j];
                    hc[i][j + 1] += a[i][k] * b[k][j + 1];
                    hc[i][j + 2] += a[i][k] * b[k][j + 2];
                    hc[i][j + 3] += a[i][k] * b[k][j + 3];
                    hc[i][j + 4] += a[i][k] * b[k][j + 4];
                    hc[i][j + 5] += a[i][k] * b[k][j + 5];
                    hc[i][j + 6] += a[i][k] * b[k][j + 6];
                    hc[i][j + 7] += a[i][k] * b[k][j + 7];
                    hc[i][j + 8] += a[i][k] * b[k][j + 8];
                    hc[i][j + 9] += a[i][k] * b[k][j + 9];
                    hc[i][j + 10] += a[i][k] * b[k][j + 10];
                    hc[i][j + 11] += a[i][k] * b[k][j + 11];
                    hc[i][j + 12] += a[i][k] * b[k][j + 12];
                    hc[i][j + 13] += a[i][k] * b[k][j + 13];
                    hc[i][j + 14] += a[i][k] * b[k][j + 14];
                    hc[i][j + 15] += a[i][k] * b[k][j + 15];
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