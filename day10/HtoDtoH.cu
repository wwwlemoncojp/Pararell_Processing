#include <stdio.h>

#define grid 2
#define block 100

__global__ void DataCheck(double *Ad){
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    Ad[i] = Ad[i] + 3.0;
}

int main(){
    cudaSetDevice(0);

    double *A, *Ad;

    A = (double*)malloc(grid * block * sizeof(double));

    for(int i = 0; i < grid * block; i++){
        A[i] = 1.0;
    }

    cudaMalloc(&Ad, grid * block * sizeof(double));

    cudaMemcpy(Ad, A, grid * block * sizeof(double), cudaMemcpyHostToDevice);

    DataCheck <<< grid, block >>> (Ad);
    cudaMemcpy(A, Ad, grid * block * sizeof(double), cudaMemcpyDeviceToHost);

    printf("A[0] = %f\n", A[0]);

    free(A);
    cudaFree(Ad);

    return 0;
}