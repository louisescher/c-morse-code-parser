#include <map.h>
#include <util.h>
#include <stdbool.h>
#include <stdlib.h>
#include <morse.h>
#include <stdio.h>
#include <string.h>

void encode(Map *map, ParserData opts) {
	if (opts.text == NULL) {
		puts("ERROR: No input text given.");
		exit(EXIT_FAILURE);
		return;
	}

	char *text;
	char *res = malloc(1);
	res[0] = '\0';

	for (text = opts.text; *text != '\0'; text++) {
		if ((int) text[0] == 32) {
			res = realloc(res, strlen(res) + 2);

			if (opts.useSlashes) {
				strcat(res, "/ ");
			} else {
				strcat(res, "  ");
			}
			
			continue;
		}

		char morseOutput[80];
		char key = letterToUppercase(text[0]);
		
		bool success = map_get(map, key, morseOutput);
		if (!success) {
			puts("ERROR: Unable to convert to morse code.");
			exit(EXIT_FAILURE);
			return;
		}

		if (strlen(morseOutput) == 0) {
			morseOutput[0] = '*';
			morseOutput[1] = '\0';
		}

		// Copy / append morseOutput to res
		if (res == NULL) {
			res = malloc(strlen(morseOutput));
			strcpy(res, morseOutput);
		} else {
			res = realloc(res, strlen(res) + strlen(morseOutput) + 1);
			strcat(res, morseOutput);
		}
		
		strcat(res, " ");
	}
	
	if (opts.outFile != NULL) {
		FILE *filePointer = fopen(opts.outFile, "w");
		if (filePointer == NULL) {
			puts("ERROR: File could not be opened.");
			exit(EXIT_FAILURE);
		}

		fprintf(filePointer, "%s", res);
		fclose(filePointer);
	} else {
		puts(res);
	}

	free(res);
}