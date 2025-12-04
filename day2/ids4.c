#include <stdio.h>
#include <string.h>
#include <stdbool.h>

bool isInvalidId(char* number, int numberOfDigits) {
    
    for (int L = 1; L <= numberOfDigits / 2; L++) {
		
		if (numberOfDigits % L != 0) {
			continue;
		}
		
		bool match = true;
		
		for (int i = L; i < numberOfDigits; i++) {
            if (number[i] != number[i % L]) {
                match = false;
                break;
            }
        }
		
		if (match) {
			return true;
		}
		
    }
    
    return false;
}

long long processRange(long long start, long long end) {
    //printf("%ld-%d has invalid ids: ", start, end);
    
    printf("Processing range %lld-%lld: ", start, end);
    long long invalidSum = 0;
    long long currentNumber = start;
    char numberString[64];
    
    while (currentNumber <= end) {
        int numberOfDigits = sprintf(numberString, "%lld", currentNumber);
		
		if (isInvalidId(numberString, numberOfDigits)) {
			printf(" %lld", currentNumber);
			invalidSum += currentNumber;
		}
		
		currentNumber++;    
    }
    
    printf("\n");
    return invalidSum;
}

void processInput(FILE *file) {
	long long start, end, totalSum = 0;
	char comma;
    
	while (fscanf(file, "%lld-%lld%c", &start, &end, &comma) >= 2) {
		totalSum += processRange(start, end);
	}
	
	printf("Total sum is: %lld", totalSum);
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
