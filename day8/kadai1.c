#include <stdio.h>
#include <omp.h>
#include <time.h>
#include <stdlib.h>

#define Max 256

double start, end;

float **a, **b, **c, **hc;

int main(){
    int i, j, k;

    a = (float **)malloc(Max * sizeof(float *));
    b = (float **)malloc(Max * sizeof(float *));
    hc = (float **)malloc(Max * sizeof(float *));

    for(i = 0; i < Max; i++){
        a[i] = (float *)malloc(sizeof(float) * Max);
        b[i] = (float *)malloc(sizeof(float) * Max);
        hc[i] = (float *)malloc(sizeof(float) * Max);
    }
    
    for(i = 0; i < Max; i++){
        for(j = 0; j < Max; j++){
            a[i][j] = i * j * 1.e0f;
            b[i][j] = i * j * 2.e0f;
        }
    }

    printf("\n");
            
    start = omp_get_wtime();

    for(i = 0; i < Max; i++){
        for(j = 0; j < Max; j++){
            float hcc = 0.0f;
            for (k = 0; k < Max; k++){
                hcc += a[i][k] * b[k][j];
            }
            hc[i][j] = hcc;
            // printf("hc[%d][%d]\n", i, j);
        }
    }
    end = omp_get_wtime();

    printf("\nCal End\n");
    printf("\nProcessing Time : %.10lf [s]", (double)(end - start));

    for(i = 0; i < Max; i++){
        free(a[i]);
        free(b[i]);
        free(c[i]);
    }

    free(a);
    free(b);
    free(c);

    return 0;
}