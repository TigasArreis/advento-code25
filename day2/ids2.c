#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int countDigits(long long number) {
    int count = 0;
    while (number > 0) {
        number /= 10;
        count++;
    }
    return count;
}

int isInvalidId(long long number, int numberOfDigits) {
    long long divider = 1;
    
    for (int i = 0; i < numberOfDigits / 2; i++) {
        divider *= 10;
    }
    
    long long firstHalf = number / divider;
    long long secondHalf = number % divider;
    
    return firstHalf == secondHalf;
}

long long processRange(long long start, long long end) {
    //printf("%ld-%d has invalid ids: ", start, end);
    
    printf("Processing range %lld-%lld: ", start, end);
    long long invalidSum = 0;
    long long currentNumber = start;
    
    while (currentNumber <= end) {
		//printf("Number: %lld\n", currentNumber);
        int numberOfDigits = countDigits(currentNumber);
        
        if (numberOfDigits % 2 != 0) {
			
			long long nextPower = 1;
            for (int i = 0; i < numberOfDigits; i++) {
                nextPower *= 10;
            }
            
            //printf("Next Power: %lld\n", nextPower);
            currentNumber = nextPower;
            continue;
		}
		
		if (isInvalidId(currentNumber, numberOfDigits)) {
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
