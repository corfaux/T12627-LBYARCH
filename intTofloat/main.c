#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

extern void imgCvtGrayInttoFloat(
	int height,
	int width,
	const uint8_t* intImg,
	float* floatImg
);

void getVals(uint8_t intImg[], int height, int width);
void printImg(float floatImg[], int height, int width);

int main() {
	int height, width;

	// Collect image dimensions
	scanf("%d %d", &height, &width);

	// Calculate total number of pixels
	int totalPixels = height * width;

	// Allocate memory for the integer and float images
	uint8_t* intImg = malloc(totalPixels * sizeof(uint8_t));
	float* floatImg = malloc(totalPixels * sizeof(float));

	// Check for null input
	if (intImg == NULL || floatImg == NULL) {
		printf("Memory allocation failed.\n");
		free(intImg);
		free(floatImg);
		return 1;
	}

	// Get pixel values from user input
	getVals(intImg, height, width);

	// Call the assembly function to convert the image
	imgCvtGrayInttoFloat(height, width, intImg, floatImg);

	// Print the converted float image
	printImg(floatImg, height, width);

	// Free allocated memory
	free(intImg);
	free(floatImg);

	return 0;
}

void getVals(uint8_t intImg[], int height, int width) {
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			scanf("%hhu", &intImg[i * width + j]);

			if (j < width - 1) {
				scanf(" ,");
			}
		}
	}
}

void printImg(float floatImg[], int height, int width) {
	printf("\n");
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			printf("%.2f ", floatImg[i * width + j]);
		}
		printf("\n");
	}
}