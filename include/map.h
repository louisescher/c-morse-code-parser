/**
 * @file map.h
 * @brief A basic hash map implementation.
 */

#ifndef _MAP_H
#define _MAP_H

#include <stdbool.h>

#define MAP_SIZE 128

/**
 * @brief A map that holds values to be retrieved using `map_set` and `map_get`.
 */
typedef struct Map {
	char keys[MAP_SIZE];
	char values[64][MAP_SIZE];
} Map;

// Needed funcs:
// map_set, map_get

/**
 * @brief Sets a new item in a map.
 * 
 * @param map The map to set the item in.
 * @param key The key to retrieve the value by.
 * @param value The value for this key.
 */
extern void map_set(Map *map, char key, char *value);

/**
 * @brief Gets a value from a map.
 * 
 * @param map The map to get the item from.
 * @param key The key to retrieve the value for.
 * @param out_buf A pointer that the value will be written to, if found.
 */
extern bool map_get(Map *map, char key, char *out_buf);

/**
 * @brief Gets a key by its value from a map.
 * 
 * @param map The map to get the item from.
 * @param value The value to retrieve the key for.
 * @param out_buf A pointer that the key will be written to, if found.
 */
extern bool map_get_reverse(Map *map, char *value, char *out_buf);

#endif