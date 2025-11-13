/**
 * @file decode.h
 * @brief Decoding-related functions.
 */

#ifndef DECODE_H
#define DECODE_H

#include <map.h>
#include <morse.h>

/**
 * @brief Attempts to decode a given string from morse code to text.
 * 
 * @param map The map containing the morse code and letters
 * @param opts The parsed options and text
 */
extern void decode(Map map, ParserData opts);

#endif