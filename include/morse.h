/**
 * @file morse.h
 */

#ifndef MORSE_H
#define MORSE_H

#include <stdbool.h>
#include <stdint.h>
#include <map.h>

/**
 * @brief Contains all data that is retrieved when parsing the command line options.
 * 
 * - `useSlashes` - Whether the output should contain slashes instead of triple spaces. (` / ` instead of `   `)
 * - `outFile` - The path to the output file, if any.
 * - `text` - The text to en-/decode.
 * - `mode` - The mode the program should run in.
 * 
 * Possible modes:
 * - 0: Help
 * - 1: Encode
 * - 2: Decode
 * - 3: Programmer Info
 */
typedef struct {
	bool     useSlashes;
	char     *outFile;
	char     *text;
	uint8_t  mode;
} ParserData;

#endif