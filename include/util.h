/**
 * @file util.h
 * @brief Utility functions.
 */

#ifndef UTIL_H
#define UTIL_H

#include <map.h>

/**
 * @brief Converts a single ASCII (or Unicode) letter to uppercase.
 * 
 * @param letter The letter to convert
 */
extern char letterToUppercase(char letter);

/**
 * @brief Removes all whitespace from a string.
 * 
 * @param str The string to remove the whitespace from
 */
extern char *trimwhitespace(char *str);

/**
 * @brief Attempts to parse the CSV file containing all morse code.
 * 
 * @param map The map to save the CSV data to.
 */
extern void parseMorseCsv(Map *map);

#endif