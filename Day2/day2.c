#include <stdio.h>
#include <stdlib.h>

#define PATTERN "roygbv"
#define PATTERN_LENGTH 6

long fileLength;

int get_int_value(const char* value){
	if (*value == 'r') {
		return -6;
	}
	if (*value == 'v') {
		return -5;
	}
	if (*value == 'b') {
		return -4;
	}
	if (*value == 'g') {
		return -3;
	}
	if (*value == 'y') {
		return -2;
	}
	return -1;
}

int compare(const void* a, const void* b) {
	int a_value = get_int_value(a);
	int b_value = get_int_value(b);
	return (a_value - b_value);
}

void process_pattern(char*programPattern){
	int patternIndex = 0;
	int programIndex = 0;
	int currentDistance = 0;
	int fullDistance = 0;
	int found = 0;

	char currentProgramChar = programPattern[programIndex];
	char currentPatternChar;

	while (currentProgramChar != 0) {
		found = 0;
		while (found == 0) {
			currentPatternChar = PATTERN[++patternIndex];
			currentDistance++;
			
			if (patternIndex >= 5) {
				patternIndex = -1;
			}
			
			if (currentPatternChar == currentProgramChar) {
				found = 1;
				break;
			}

			if (currentDistance >= 7) {
				break;
			}
		}
		
		if (found == 0) {
			break;
		}

		fullDistance += currentDistance;
		currentDistance = 0;
		
		currentProgramChar = programPattern[++programIndex];
	}
	printf("%d", fullDistance);
}

char* read_file(){
	char * buffer = 0;
	FILE * f = fopen ("./input.txt", "rb");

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

int main(){
	char* fileContent = read_file();
	qsort(fileContent, fileLength, sizeof(char), compare);
	process_pattern(fileContent);
	return 0;
}
