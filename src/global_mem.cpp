#include <hip/hip_runtime.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// global memory basics - just copying data back and forth
// benchmarking host-to-device vs device-to-host speeds

__global__ void simple_kernel(float *data, int n) {
    int idx = threadIdx.x + blockIdx.x * blockDim.x;
    if (idx < n) {
        data[idx] = data[idx] * 2.0f + 1.0f;
    }
}

// TODO: add pitched memory example
// TODO: compare with hipMemcpy3D

void test_simple_copy() {
    int n = 1024 * 1024;
    size_t bytes = n * sizeof(float);
    float *h_data = (float*)malloc(bytes);
    float *d_data = NULL;

    // fill with random data
    for (int i = 0; i < n; i++) h_data[i] = (float)rand() / RAND_MAX;

    hipMalloc(&d_data, bytes);

    // time the transfer
    hipEvent_t start, stop;
    hipEventCreate(&start);
    hipEventCreate(&stop);

    // H2D
    hipEventRecord(start);
    hipMemcpy(d_data, h_data, bytes, hipMemcpyHostToDevice);
    hipEventRecord(stop);
    hipEventSynchronize(stop);
    float ms = 0;
    hipEventElapsedTime(&ms, start, stop);
    printf("Host to Device: %.3f ms (%.1f GB/s)\n", ms, (bytes / (ms * 1e6)));

    // run kernel
    simple_kernel<<<(n+255)/256, 256>>>(d_data, n);
    hipDeviceSynchronize();

    // D2H
    float *h_result = (float*)malloc(bytes);
    hipEventRecord(start);
    hipMemcpy(h_result, d_data, bytes, hipMemcpyDeviceToHost);
    hipEventRecord(stop);
    hipEventSynchronize(stop);
    hipEventElapsedTime(&ms, start, stop);
    printf("Device to Host: %.3f ms (%.1f GB/s)\n", ms, (bytes / (ms * 1e6)));

    // verify
    int errors = 0;
    for (int i = 0; i < n; i++) {
        float expected = h_data[i] * 2.0f + 1.0f;
        if (fabs(h_result[i] - expected) > 1e-5) errors++;
    }
    printf("Errors: %d\n", errors);

    free(h_data); free(h_result); hipFree(d_data);
    hipEventDestroy(start); hipEventDestroy(stop);
}

void test_async_copy() {
    // WIP: not done yet
    printf("async copy test - coming soon\n");
}

int main() {
    srand(42);
    printf("=== Global Memory Tests ===\n\n");
    test_simple_copy();
    printf("\n");
    test_async_copy();
    return 0;
}
