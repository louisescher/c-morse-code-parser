#include <util.h>
#include <consts.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <map.h>
#include <unistd.h>
#include <string.h>

char letterToUppercase(char letter) {
	int charIdx = (int) letter;

	if (charIdx >= 97 && charIdx <= 122) {
		int newIdx = charIdx - 32;
		return (char) newIdx;
	}

	return letter;
}

char *trimwhitespace(char *str) {
	char *src = str;
	char *dst = str;

	// Skip initial whitespace
	while (isspace((unsigned char)*src)) {
		src++;
	}

	while (*src) {
		if (*src == '\\' && *(src + 1)) {
			// Skip escaped sequence (e.g. \n, \t, \x, etc.)
			src += 2;
		} else if (isspace((unsigned char)*src)) {
			// Skip all whitespace characters
			src++;
		} else {
			*dst++ = *src++;
		}
	}

	*dst = '\0'; // Null-terminate the result
	return str;
}

void parseMorseCsv(Map *map) {
	if (access(CSV_FILENAME, F_OK != 0)) {
		puts("ERROR: Unable to access morse.csv file. Please check that a morse.csv file exists in the same directory as the executable and that it can be read.");
		exit(EXIT_FAILURE);
	}

	FILE *filePointer;

	filePointer = fopen(CSV_FILENAME, "r");

	if (NULL == filePointer) {
		puts("ERROR: Unable to open morse.csv file. Please make sure that it is readable.");
		exit(1);
	}

    char buffer[80];
    while (fgets(buffer, 80, filePointer)) {
		char *key = strtok(buffer, "\t");
		char *val = strtok(strtok(NULL, "\t"), "\n");

		map_set(map, *key, val);
	}
}