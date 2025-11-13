/**
 * @file encode.h
 * @brief Encoding-related functions.
 */

#ifndef ENCODE_H
#define ENCODE_H

#include <map.h>
#include <morse.h>

/**
 * @brief Encodes a given text to morse code.
 */
extern void encode(Map *map, ParserData opts);

#endif