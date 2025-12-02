#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
// #include "direction.h"

void printRotation(char direction, int amount, int newValue) {
	//char directionChar = LEFT ? 'L' : 'R';
	printf("The dial is rotated %c%i to point at %i\n", direction, amount, newValue);
}

int rotate(char direction, int value, int amount) {
	//value += (direction == LEFT) ? -1 : 1;
	if (direction == 'L') {
		value -= amount;
	} else {
		value += amount;
	}
	
	return (value % 100 + 100) % 100;
}

int getPassword(FILE *file) {
	int password = 0;
	int dialValue = 50;
	
	printf("The dial starts by pointing at %i\n", dialValue);
	
	// 2025 Assumptions: Each line have no more than 7 characters
    char buffer[8]; 
    while (fgets(buffer, sizeof(buffer), file)) {
		char direction;
		int amount;
		sscanf(buffer, "%c%d", &direction, &amount);
		
		dialValue = rotate(direction, dialValue, amount);
        printRotation(direction, amount, dialValue);
        
        if (dialValue == 0) {
			password++;
		}
    }
    
    return password;
}

int main() {
	FILE *file = fopen("input.txt", "r");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

	int password = getPassword(file);
	printf("The password is %i\n", password);
	
    fclose(file);
	return 0;
}
