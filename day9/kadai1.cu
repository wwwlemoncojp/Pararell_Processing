#include <stdio.h>

__global__ void HelloThread(){
    printf("Hello Thread. (%d, %d, %d), (%d, %d, %d), (%d)\n", blockIdx.x, blockIdx.y, blockIdx.z, threadIdx.x, blockIdx.y, blockIdx.z, blockIdx.x * blockDim.x + threadIdx.x);  

}

int main(){
    dim3 a(3, 2, 3), b(2, 2, 3);
    HelloThread<<<a, b>>>();
    cudaDeviceSynchronize();
    return 0;
}