#include <stdlib.h>
#include <stdio.h>
#include "include/libc_enhanced.h"
#include "include/compute.h"
#include <windows.h>
#include <time.h>

int main() {
    srand(time(NULL));

    while (1) {
        int item_count, test_count;
        printf("how many items:\n");
        scanf("%i", &item_count);
        
        printf("how many tests:\n");
        scanf("%i", &test_count);

        float *arr1 = malloc(sizeof(int) * item_count);
        float *arr2 = malloc(sizeof(float) * item_count);

        printf("vectors created successfully\n");

        double *times = malloc(test_count * sizeof(double));

        if (item_count == 0) {free(times); free(arr1); free(arr2); break;}

        for (int j = 0; j < test_count; j++) {

            //random data generation

            printf("random vector data created successfully\n");

            LARGE_INTEGER start, end, frequency;
            QueryPerformanceFrequency(&frequency);

            QueryPerformanceCounter(&start);

            //function to be tested:
            

            QueryPerformanceCounter(&end);

            times[j] = (double)(end.QuadPart - start.QuadPart) * 1000 / frequency.QuadPart;
        
            printf("%i/%i\n", j, test_count);
        }
        double total = 0;
        for (int k = 0; k < test_count; k++) {
            total += (times[k]);
        }
        total /= test_count;
        printf("avg execution time: %f\n", total);
        
        free(times);
        free(arr1);
        free(arr2);
    }
}