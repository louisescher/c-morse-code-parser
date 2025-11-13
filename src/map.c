#include <map.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void map_set(Map *map, char key, char *value) {
	int mapIdx = key;
	map->keys[mapIdx - 32] = key;
	
	strcpy(map->values[mapIdx - 32], value);
}

bool map_get(Map *map, char key, char *out_buf) {
	int mapIdx = key;

	if (map->values[mapIdx - 32] == NULL) {
		return false;
	}
	
	strcpy(out_buf, map->values[mapIdx - 32]);

	return true;
}

bool map_get_reverse(Map *map, char *value, char *out_buf) {
	for (int i = 0; i < MAP_SIZE; i++) {
		if (map->values[i] == NULL) {
			continue;
		}
		
		if (strcmp(map->values[i], value) == 0) {
			out_buf[0] = map->keys[i];
			out_buf[1] = '\0';
			return true;
		}
	}
	
	return false;
}