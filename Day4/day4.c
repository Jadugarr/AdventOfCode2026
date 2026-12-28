#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

void shorten_line(char* line){
	char lastChar = line[strlen(line)-1];
	while (lastChar == '?' || lastChar == '\n') {
		line[strlen(line)-1] = '\0';
		lastChar = line[strlen(line)-1];
	}
}

int get_char(char* line, int index){
	int lineLength = strlen(line);

	if (index >= lineLength) {
		return -1;
	}

	return line[index];
}

int get_distinct_char_amount(char* line){
	int charAmount = 0;
	int lastChar = 0;

	for (int i = 0; i < strlen(line); i++) {
		if (line[i] == '?') {
			continue;
		}

		if (line[i] != lastChar) {
			charAmount++;
			lastChar = line[i];
			continue;
		}
	}

	return charAmount;
}

int check_pattern(char* code, char* pattern){
	size_t patternLength = strlen(pattern);
	size_t codeLength = strlen(code);
	char* testPattern = NULL;
	testPattern = realloc(testPattern, codeLength+1);
	memcpy(testPattern, pattern, patternLength);
	testPattern[patternLength] = '\0';

	int result = 1;
	for (size_t j = 0; j < codeLength; j++) {
		if (testPattern[j % patternLength] == '?') {
			testPattern[j % patternLength] = code[j];
		}

		if (code[j] == '?' || code[j] == testPattern[j % patternLength]) {
			continue;
		}
		result = 0;
		break;
	}

	free(testPattern);
	return result;
}

int calculate_instruction_amount(char* line){
	size_t strLength = strlen(line);

	if (strLength <= 1 || get_distinct_char_amount(line) <= 1) {
		return 1;
	}
	
	while (line[0] == '?') {
		line = &line[1];
	}

	strLength = strlen(line);

	if (strLength <= 1) {
		return 1;
	}

	char* pattern = NULL;

	int result = strLength;
	for (size_t i = 1; i < strLength; i++) {
		pattern = realloc(pattern, i+1);
		strncpy(pattern, line, i);
		pattern[i] = '\0';
		if (check_pattern(line, pattern) == 1) {
			result = i;
			break;
		}
	}
	free(pattern);
	return result;
}

char* get_full_code(){
	FILE *f = fopen("./input.txt", "r");
	char* code = NULL;

	if (f) {
		char* currentLine = NULL;
		size_t cap = 0;
		size_t oldCodeSize = 0;

		while (getline(&currentLine, &cap, f) != -1) {
			size_t lineLen = strlen(currentLine);
			if (lineLen > 0 && currentLine[lineLen - 1] == '\n') {
				currentLine[--lineLen] = '\0';
			}

			code = realloc(code, oldCodeSize + lineLen + 1);
			memcpy(code+oldCodeSize, currentLine, lineLen+1);
			oldCodeSize += lineLen;
		}
		free(currentLine);
		fclose(f);
	}

	return code;
}

void part_one(){
	FILE *f = fopen("./input.txt", "r");

	if (f) {
		char* line = NULL;
		char* backupLine = NULL;
		size_t cap = 0;
		int lineLength;
		uint sum = 0;
		while (getdelim(&line, &cap, '\n', f) != -1) {
			backupLine = realloc(backupLine, strlen(line));
			memcpy(backupLine, line, strlen(line)-1);
			backupLine[strlen(line)-1] = '\0';
			shorten_line(line);
			int instructionsAmount = calculate_instruction_amount(line);
			sum += instructionsAmount;
		}
		free(line);
		free(backupLine);
		printf("Instructions: %d\n", sum);
	}

	fclose(f);
}

void part_two(){
	char* code = get_full_code();
	int instructionsAmount = calculate_instruction_amount(code);
	printf("Instructions: %d\n", instructionsAmount);
	free(code);
}

int main(){
	part_one();
	part_two();
	return 0;
}
