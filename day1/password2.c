#include <stdio.h>
#include <stdlib.h>
#define CHALLENGE_PART 2

void printRotation(char direction, int amount, int newValue, int zeroClicks) {
	if (zeroClicks > 0){
		printf("The dial is rotated %c%i to point at %i, it points at 0: %i\n", direction, amount, newValue, zeroClicks);
	} else {
		printf("The dial is rotated %c%i to point at %i\n", direction, amount, newValue);
	}
}

void rotate(char direction, int amount, int *dial, int *password) {
	int zeroClicks = 0;

    for (int i = 0; i < amount; i++) {
        if (direction == 'L') {
            *dial = (*dial - 1 + 100) % 100;
        } else {
            *dial = (*dial + 1) % 100;
        }

        if (CHALLENGE_PART == 2 && *dial == 0) {
            zeroClicks++;
        }
    }

    if (CHALLENGE_PART == 2) {
		*password += zeroClicks;
	} else if (*dial == 0) {
        *password += 1;
    }

    printRotation(direction, amount, *dial, zeroClicks);
}

int getPassword(FILE *file) {
	int password = 0;
	int dial = 50;
	
	printf("The dial starts by pointing at %i\n", dial);
	
	// 2025 Assumptions: Each line have no more than 7 characters
    char buffer[8]; 
    while (fgets(buffer, sizeof(buffer), file)) {
		char direction;
		int amount;
		
		sscanf(buffer, "%c%d", &direction, &amount);	
		rotate(direction, amount, &dial, &password);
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
