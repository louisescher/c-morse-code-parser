/**
 * @file consts.h
 * @brief Constant values used throughout the program.
 */

#ifndef CONSTS_H
#define CONSTS_H

#include <getopt.h>

/**
 * @brief The filename of the CSV containing all morse letters.
 */
extern const char * const CSV_FILENAME;

/**
 * @brief A string containing the JSON for the --programmer-info output.
 */
extern const char * const INFO_JSON;

/**
 * @brief The helptext string.
 */
extern const char * const HELPTEXT;

/**
 * @brief An array of options to be used with getopt_long.
 */
extern const struct option long_options[];

#endif
