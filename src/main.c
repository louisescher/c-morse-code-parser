#include <map.h>
#include <util.h>
#include <ctype.h>
#include <stdio.h>
#include <morse.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <unistd.h>
#include <string.h>
#include <consts.h>
#include <stdbool.h>
#include <encode.h>
#include <decode.h>

/**
 * Prints the help text to stdout.
 */
static void printHelp() {
	puts(HELPTEXT);
}

/**
 * Prints the programmer info JSON text to stdout.
 */
static void printProgrammerInfo() {
	puts(INFO_JSON);
}

/**
 * Parses the given parameters.
 * @param argc The argument count
 * @param argv The argument array
 */
static ParserData parseOpts(int argc, char *argv[]) {
	ParserData options = {
		.useSlashes = 0,
		.outFile = NULL,
		.text = NULL,
		.mode = 1,
	};

	int opt;
	bool hasEnOrDecode = false;

	while (1) {
		// Check for option index
		int this_option_optidx = optind ? optind : 1;
		int option_index = 0;

		opt = getopt_long(argc, argv, "he::d::o:", long_options, &option_index);

		if (opt == -1) break;

		switch (opt) {
		case 0:
			if (option_index == 0) {
				options.outFile = optarg;
				break;
			}

			if (option_index == 1) {
				options.useSlashes = 1;
				break;
			}

			if (option_index == 3 || option_index == 4) {
				if (hasEnOrDecode) {
					puts("ERROR: Unable to encode and decode at the same time!");
					exit(EXIT_FAILURE);
				} else {
					hasEnOrDecode = true;
				}
			}

			options.mode = option_index - 2;
			options.text = optarg;
			break;

		case 'h':
			options.mode = 0;
			break;

		case 'e':
			if (hasEnOrDecode) {
				puts("ERROR: Unable to encode and decode at the same time!");
				exit(EXIT_FAILURE);
			} else {
				hasEnOrDecode = true;
			}

			options.mode = 1;

			if (optarg && optarg[0] != '-') {
				options.text = optarg;
			} else if (optarg == NULL && optind < argc) {
				options.text = argv[optind++];
			}

			break;

		case 'd':
			if (hasEnOrDecode) {
				puts("ERROR: Unable to encode and decode at the same time!");
				exit(EXIT_FAILURE);
			} else {
				hasEnOrDecode = true;
			}

			options.mode = 2;
			
			if (optarg && optarg[0] != '-') {
				options.text = optarg;
			} else if (optarg == NULL && optind < argc) {
				options.text = argv[optind++];
			}
			
			break;

		case 'o':
			options.outFile = optarg;
			break;

		case '?':
			printf("Unknown option: '%d'", opt);
			exit(EXIT_FAILURE);
			break;

		default:
			break;
		}
	}

	return options;
}

int main(int argc, char *argv[]) {
	char *pipeText = NULL;

	if (!isatty(fileno(stdin))) {
		char buffer[128];
		ssize_t length;

		while (length = fread(buffer, sizeof(char), sizeof(buffer), stdin)) {
			pipeText = realloc(pipeText, (pipeText ? strlen(pipeText) : 0) + length + 1);
			if (pipeText == NULL) {
				perror("Unable to allocate memory for pipe text");
				exit(EXIT_FAILURE);
			}

			strncat(pipeText, buffer, length);
		}
	}

	ParserData opts = parseOpts(argc, argv);

	if (opts.mode == 1 && opts.text == NULL) {
		for(; optind < argc; optind++) {
			if (access(argv[optind], F_OK) != 0) {
				printf("ERROR: Unable to access file: '%s'.\n", argv[optind]);
				exit(EXIT_FAILURE);
			}

			FILE *filePointer = fopen(argv[optind], "r");
			if (filePointer == NULL) {
				puts("ERROR: File could not be opened.");
				exit(EXIT_FAILURE);
			}

			char buffer[80];
			while (fgets(buffer, 80, filePointer)) {
				opts.text = buffer;
			}

			break;
		}
	}


	if (opts.text == NULL && pipeText != NULL) {
		opts.text = pipeText;
	}

	if (opts.mode != 1 && opts.useSlashes) {
		puts("The --slash-wordspacer option can only be used in combination with -e/--encode.");
		exit(EXIT_FAILURE);
	}

	Map map;
	parseMorseCsv(&map);

	switch (opts.mode) {
		case 0:
			printHelp();
			break;
		
		case 1:
			encode(&map, opts);
			break;

		case 2:
			decode(map, opts);
			break;

		case 3:
			printProgrammerInfo();
	}

	return EXIT_SUCCESS;
}