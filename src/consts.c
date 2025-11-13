#include <consts.h>
#include <getopt.h>

const char * const CSV_FILENAME = "morse.csv";

const char * const INFO_JSON = {
	"{\n"
	"    \"firstname\": \"Louis\",\n"
	"    \"surname\": \"Escher\",\n"
	"    \"branch_of_study\": \"TIM\",\n"
	"    \"contact\": \"escher.louis-it24@it.dhbw-ravensburg.de\"\n"
	"}\n"
};

const char * const HELPTEXT = {
	"Usage: morse [OPTIONS] ... FILE\n\n"
	"  -h, --help         Displays this helptext.\n"
	"  -e, --encode       Encodes a given text.\n"
	"  -d, --decode       Decodes a given text.\n"
	"  -o, --out          Writes the output to file instead of printing it.\n"
	"  --programmer-info  Prints an info text in JSON about the author.\n"
	"  --slash-wordspacer Replaces the triple space between encoded words with a forward slash (/)\n"
};

const struct option long_options[] = {
	{"out",              required_argument, 0, 'o' },
	{"slash-wordspacer", no_argument,       0,  0  },
	{"help",             no_argument,       0, 'h' },
	{"encode",           optional_argument, 0, 'e' },
	{"decode",           optional_argument, 0, 'd' },
	{"programmer-info",  no_argument,       0,  0  },
	{0,                  0,                 0,  0  }
};
