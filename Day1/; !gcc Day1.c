#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare_ints(const void* a, const void* b){
	int arg1 = *(const int*)a;
	int arg2 = *(const int*)b;
	if(arg1 < arg2) return 1;
	if(arg1 > arg2) return -1;
	return 0;
}

void read_input(){
	char * buffer = 0;
	long length;
	FILE * f = fopen ("./input.txt", "rb");

	if (f) {
		fseek (f, 0, SEEK_END);
 		length = ftell (f);
  		fseek (f, 0, SEEK_SET);
		buffer = malloc (length);
		if (buffer) {
    			fread (buffer, 1, length, f);
  		}
  		fclose (f);
	}

	if (buffer) {
		int i = 0;
		char *p = strtok (buffer, "\n");
		int arrayLength = 2004;
		int inputArray[arrayLength];
		int indexArray[arrayLength];
		int occurrenceArray[arrayLength];

		while (i < arrayLength && p != NULL) {
			inputArray[i++] = atoi(p);
			p = strtok (NULL, "\n");
		}

		qsort(inputArray, arrayLength, sizeof(int), compare_ints);

		int count = 0;
		int j = 0;
		int k = 0;
		int currentValue = 0;

		for (i = 0; i < arrayLength; ++i) {
			if (inputArray[i] != currentValue) {
				currentValue = inputArray[i];
				indexArray[j++] = i;
				if (i != 0) {
					occurrenceArray[k++] = count;
				}
				count = 1;
				continue;
			}
			count++;
		}

		int idsToFind = 3;
		int idValues[idsToFind];

		int highestFoundOccurence = INT32_MAX;
		int foundIdValue = 0;
		int hasAlreadyBeenFound = 0;
		
		for (j = 0; j < idsToFind; j++) {
			for (i = 0; i < arrayLength; i++) {
				if (occurrenceArray[i] < highestFoundOccurence && occurrenceArray[i] > 0) {
					for (int k = 0; k < idsToFind; k++) {
						hasAlreadyBeenFound = 0;
						if (idValues[k] == inputArray[indexArray[i]]) {
							hasAlreadyBeenFound = 1;
							break;
						}
					}

					if (hasAlreadyBeenFound == 1) {
						continue;
					}

					highestFoundOccurence = occurrenceArray[i];
					foundIdValue = inputArray[indexArray[i]];
				}
			}
			idValues[j] = foundIdValue;
			highestFoundOccurence = INT32_MAX;
			foundIdValue = 0;
		}
		
		int mul = 1;
		for (i = 0; i < idsToFind; ++i){
			mul *= idValues[i];
			printf("%d\n", idValues[i]);
		}

		printf("%d", mul);
	}
	free(buffer);
}

int main () {
	read_input();
	return 0;
}
