#include <stdio.h>

__global__ void HelloThread(){
    printf("Hello Thread. %d, %d\n", blockIdx.x * blockDim.x + threadIdx.x, blockIdx.y * blockDim.y + threadIdx.y);

}

int main(){
    dim3 a(3, 2), b(2, 2);
    HelloThread<<<a, b>>>();
    cudaDeviceSynchronize();
    return 0;
}