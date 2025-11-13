#include <decode.h>
#include <map.h>
#include <morse.h>
#include <stdlib.h>
#include <stdio.h>
#include <util.h>
#include <string.h>

void decode(Map map, ParserData opts) {
	if (opts.text == NULL) {
		puts("ERROR: No input text given.");
		exit(EXIT_FAILURE);
	}

	const char *delimiter = "   ";
	size_t delimiter_len = strlen(delimiter);
	
	char *copy = strdup(opts.text);  // Make a writable copy
	if (!copy) {
		puts("ERROR: Unable to duplicate input string.");
		exit(EXIT_FAILURE);
	}
	
	char *start = copy;
	char *end;
	
	// Allocate result buffer
	size_t res_size = 1;
	char *res = malloc(res_size);
	if (!res) {
		puts("ERROR: Unable to allocate memory for result string.");
		free(copy);
		exit(EXIT_FAILURE);
	}
	
	res[0] = '\0';
	
	while ((end = strstr(start, delimiter)) != NULL) {
		*end = '\0';  // Split here
		
		int len = strlen(start);

		char start_copy[len + 1];
		strcpy(start_copy, start);
		start_copy[len] = '\0';

		char *text = strtok(start_copy, " ");

		while (text != NULL) {
			char letter[2];
			
			char *truncText = trimwhitespace(text);

			bool success = map_get_reverse(&map, truncText, letter);
			if (!success) {
				fprintf(stderr, "ERROR: Unable to convert \"%s\" to text.\n", truncText);
				free(copy);
				free(res);
				exit(EXIT_FAILURE);
			}

			// Resize and append
			res = realloc(res, res_size + 1);
			strcat(res, letter);
			res_size += 1;

			text = strtok(NULL, " ");
		}
		
		res = realloc(res, res_size + 1);
		strcat(res, " ");
		res_size += 1;

		start = end + delimiter_len;  // Move past the delimiter
	}

	// Handle the last segment
	if (*start != '\0') {
		char *text = strtok(start, " ");

		while (text != NULL) {
			char letter[2];
		
			char *truncText = trimwhitespace(text);
			bool success = map_get_reverse(&map, truncText, letter);
			if (!success) {
				fprintf(stderr, "ERROR: Unable to convert \"%s\" to text.\n", truncText);
				free(copy);
				free(res);
				exit(EXIT_FAILURE);
			}

			// Resize and append
			res = realloc(res, res_size + 1);
			strcat(res, letter);
			res_size += 1;

			text = strtok(NULL, " ");
		}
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

	free(copy);
	free(res);
}