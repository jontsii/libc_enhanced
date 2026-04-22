#include <stdlib.h>
#include <stdio.h>
#include "libc_enhanced.h"
#include <windows.h>
#include <time.h>

int main() {
    srand(time(NULL));

    while (1) {
        int item_count;
        printf("how many items:\n");

        scanf("%i", &item_count);

        int *arr = malloc(sizeof(int) * item_count);
        double *times = malloc(item_count * sizeof(double));

        if (item_count == 0) {free(times); free(arr); break;}

        for (int j = 0; j <= 1000; j++) {

            for (int i = 0; i < item_count; i++) {
                arr[i] = rand();
            }
    
            LARGE_INTEGER start, end, frequency;
            QueryPerformanceFrequency(&frequency);

            QueryPerformanceCounter(&start);

            ParallelSort(arr, item_count, TYPE_INT);

            QueryPerformanceCounter(&end);

            times[j] = (double)(end.QuadPart - start.QuadPart) * 1000 / frequency.QuadPart;
        
            printf("%i/1000\n", j);
        }
        double total = 0;
        for (int k = 0; k < 1000; k++) {
            total += (times[k]);
        }
        total /= 1000;
        printf("avg  sorting time: %f\n", total);
    }
}