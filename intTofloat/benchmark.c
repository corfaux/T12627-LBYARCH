#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <windows.h>

#define ITERATIONS 30

extern void imgCvtGrayInttoFloat(
    int height,
    int width,
    const uint8_t* intImg,
    float* floatImg
);

void generateRandomImage(uint8_t intImg[], int height, int width) {
    for (int i = 0; i < height * width; i++) {
        intImg[i] = rand() % 256;
    }
}

void benchmark(int height, int width) {
    int totalPixels = height * width;

    uint8_t* intImg = malloc(totalPixels * sizeof(uint8_t));
    float* floatImg = malloc(totalPixels * sizeof(float));

    if (intImg == NULL || floatImg == NULL) {
        printf("Memory allocation failed.\n");
        free(intImg);
        free(floatImg);
        return;
    }

    generateRandomImage(intImg, height, width);

    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);

    double totalTime = 0.0;
    double minTime = 0.0;
    double maxTime = 0.0;

    for (int i = 0; i < ITERATIONS; i++) {
        QueryPerformanceCounter(&start);

        imgCvtGrayInttoFloat(height, width, intImg, floatImg);

        QueryPerformanceCounter(&end);

        double elapsedTime =
            (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;

        totalTime += elapsedTime;

        if (i == 0 || elapsedTime < minTime)
            minTime = elapsedTime;

        if (i == 0 || elapsedTime > maxTime)
            maxTime = elapsedTime;
    }

    double averageTime = totalTime / ITERATIONS;

    printf("\nImage: %dx%d (%d pixels)\n", height, width, totalPixels);
    printf("Iterations: %d\n", ITERATIONS);
    printf("Average: %.9f milliseconds\n", averageTime * 1000);
    printf("Minimum: %.9f milliseconds\n", minTime * 1000);
    printf("Maximum: %.9f milliseconds\n", maxTime * 1000);

    free(intImg);
    free(floatImg);
}

int main(void) {
    srand(42);

    benchmark(10, 10);
    benchmark(100, 100);
    benchmark(1000, 1000);

    return 0;
}