#include <stdio.h>
#include <stdlib.h>

int countDigits(int number) {
	if (number > 0) {
		return 1 + countDigits(number / 10);
	}
	return 0;
}

int isInvalidId(long number, long numberOfDigits) {
	int divider = 1;
	
    for (int i = 0; i < numberOfDigits / 2; i++) {
        divider *= 10;
    }
    
	long firstHalf = number / divider;
	long secondHalf = number % divider;
	
	return firstHalf == secondHalf;
}

long processRange(long start, long end) {
	//printf("%ld-%d has invalid ids: ", start, end);
	
	long invalidSum = 0;
	
	for (long i = start ; i <= end ; i++) {
		int numberOfDigits = countDigits(i);
		
		if (numberOfDigits % 2  == 0 && isInvalidId(i, numberOfDigits)) {
			invalidSum += i;
			printf("%ld ", i);
		}
	}
	
	printf("\n");
	return invalidSum;
}

void processInput(FILE *file) {
	int start, end;
	long totalSum = 0;
	char comma;
    
	while (fscanf(file, "%d-%d%c", &start, &end, &comma) >= 2) {
		totalSum += processRange(start, end);
	}
	
	printf("Total sum is: %ld", totalSum);
}

int main() {
	FILE *file = fopen("input2.txt", "r");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

	processInput(file);
	
    fclose(file);
	return 0;
}
