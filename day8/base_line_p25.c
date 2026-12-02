#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

#define N 1000000000
double a[N];

//　何らかエラーで通らない

int main(){
    int i;
    double sum = 0;
    double start, end;

    for (i = 0; i < N; i++){
        a[i] = (double)i * 0.01;
    }

    printf("\nCal start\n");
    start = omp_get_wtime();

    #pragma omp parallel
    {
        #pragma omp for reduction (+:sum)
        {
            sum += a[i];
            if(i == 100){
                exit(0);
            }
        }
    }

    end = omp_get_wtime();

    printf("\nCal End\n");
    printf("\nProcessing Time : %.10lf [s]\n", (double)(end - start));

    printf("sum = %lf\n", sum);

    return 0;

}