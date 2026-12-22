#include <stdio.h>

#define grid 2
#define block 100

__global__ void DataCheck(double *Ad, double *Bd){
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    Ad[i] = Ad[i] + Bd[i];
}

int main(){
    cudaSetDevice(0);

    double *A, *Ad, *B, *Bd;

    A = (double*)malloc(grid * block * sizeof(double));

    B = (double*)malloc(grid * block * sizeof(double));

    for(int i = 0; i < grid * block; i++){
        A[i] = 1.0;
        B[i] = 2.0;
    }

    cudaMalloc(&Ad, grid * block * sizeof(double));
    cudaMalloc(&Bd, grid * block * sizeof(double));

    cudaMemcpy(Ad, A, grid * block * sizeof(double), cudaMemcpyHostToDevice);
    cudaMemcpy(Bd, B, grid * block * sizeof(double), cudaMemcpyHostToDevice);

    DataCheck <<< grid, block >>> (Ad, Bd);

    cudaMemcpy(A, Ad, grid * block * sizeof(double), cudaMemcpyDeviceToHost);
    cudaMemcpy(B, Bd, grid * block * sizeof(double), cudaMemcpyDeviceToHost);
    

    printf("A[0] = %f\n", A[0]);

    free(A);
    free(B);
    cudaFree(Ad);
    cudaFree(Bd);

    return 0;
}