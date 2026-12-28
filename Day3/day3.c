#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int lineLength = 142;
int fileLength;

char* tokenize_string(char*buffer){
	int i = 0;
	char *temp = malloc(strlen(buffer)+1);
	strcpy(temp, buffer);
	char *p = strtok (temp, "\n");
	char* inputArray = malloc(fileLength);

	while (i < fileLength && p != NULL) {
		inputArray[i++] = *p;
		p = strtok (NULL, "\n");
	}
	if (p == NULL) {
		printf("p is null! Index: %d\n", i);
	}
	free(temp);
	return inputArray;
}
char* read_file(){
	char * buffer = 0;
	FILE * f = fopen ("./input3.txt", "rb");
	if (f) {
		fseek (f, 0, SEEK_END);
 		fileLength = ftell (f);
  		fseek (f, 0, SEEK_SET);
		buffer = malloc (fileLength);
		if (buffer) {
    			fread (buffer, 1, fileLength, f);
  		}
  		fclose (f);
	}
	
	return buffer;
}

void scan_file(){
	FILE*f = fopen("./input.txt", "rb");
	if (f) {
		fseek(f, 0, SEEK_END);
		fileLength = ftell(f);
		fseek(f, 0, SEEK_SET);
		char* scannedContent = malloc(fileLength);
		int c = 0;
		int i = -1;
		int firstPosToCheck = -1;
		int secondPosToCheck = -1;
		int currentDistance = 0;
		int currentLine = 0;
		int squareAmount = 0;
		int nextFirstPos = -1;

		while ((c = fgetc(f))) {
			scannedContent[++i] = c;
			printf("Found char %c at pos %d\n", c, i);
			/*if (c == '#') {
				squareAmount++;
				fseek(f, i-1, SEEK_SET);
				continue;
			}*/
			if (c == EOF && nextFirstPos == -1) {
				break;
			}
			if (c == EOF || isspace(c)) {
				if (nextFirstPos != -1) {
					firstPosToCheck = nextFirstPos;
					printf("New first pos to check: %d\n", firstPosToCheck);
					i = firstPosToCheck;
					nextFirstPos = -1;
					secondPosToCheck = -1;
					fseek(f, firstPosToCheck+1, SEEK_SET);
					continue;
				}

				printf("New line!\n");
				currentLine++;
				firstPosToCheck = -1;
				secondPosToCheck = -1;
				currentDistance = 0;
				continue;
			}

			if (c == '#') {
				if (firstPosToCheck == -1) {
					printf("First potential pos: %d\n", i);
					firstPosToCheck = i;
					continue;
				}

				if (secondPosToCheck == -1) {
					printf("Second potential pos: %d\n", i);
					secondPosToCheck = i;
					if (nextFirstPos == -1) {
						nextFirstPos = i;
					}
				}

				currentDistance = secondPosToCheck - firstPosToCheck;
				if (currentDistance > currentLine) {
					secondPosToCheck = -1;
					continue;
				}

				int firstScannedContentPos = (firstPosToCheck-lineLength*currentDistance);
				int secondScannedContentPos = (secondPosToCheck-lineLength*currentDistance);
				char firstChar = scannedContent[firstScannedContentPos];
				char secondChar = scannedContent[secondScannedContentPos];
				printf("Checking first: %d, char: %c; second: %d, char: %c;\n", firstScannedContentPos, firstChar, secondScannedContentPos, secondChar);
				if (scannedContent[firstScannedContentPos] == '#'
					&& scannedContent[secondScannedContentPos] == '#'){
					squareAmount++;
					printf("Found square! Line: %d; FirstPos: %d; SecondPos: %d\n", currentLine, firstPosToCheck, secondPosToCheck);
				}
				secondPosToCheck = -1;
			}
		}
		free(scannedContent);
		printf("Found squares: %d\n", squareAmount);
	}
	
	fclose(f);
}

int main(){
	scan_file();
	return 0;
}
