#include <stdlib.h>
#include <stdio.h>
#include "libc_enhanced.h"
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
        float *arr2 = malloc(sizeof(int) * item_count);
        double *times = malloc(item_count * sizeof(double));

        if (item_count == 0) {free(times); free(arr1); free(arr2); break;}

        for (int j = 0; j <= test_count; j++) {

            for (int i = 0; i < item_count; i++) {
                arr1[i] = rand();
                arr2[i] = rand();
            }
    
            LARGE_INTEGER start, end, frequency;
            QueryPerformanceFrequency(&frequency);

            QueryPerformanceCounter(&start);

            Logarithmic(arr1, item_count, TYPE_FLOAT, 10, true);

            QueryPerformanceCounter(&end);

            times[j] = (double)(end.QuadPart - start.QuadPart) * 1000 / frequency.QuadPart;
        
            printf("%i/%i\n", j, test_count);
        }
        double total = 0;
        for (int k = 0; k < test_count; k++) {
            total += (times[k]);
        }
        total /= test_count;
        printf("avg  sorting time: %f\n", total);
    }
}