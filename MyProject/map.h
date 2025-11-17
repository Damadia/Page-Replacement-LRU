#ifndef MAP_H
#define MAP_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
struct keyVal{
	int key;
	int val;
}typedef KeyVal;

struct map{
	KeyVal** elements;
	int size;
	int currentPos;
}typedef Map;

Map* newMap(int size);
void initializerMap(Map* m);
void printMap(Map* m);
void addMap(Map* m, int key, int val);
int findKey(Map* m, int key);
void updateKey(Map* m, int key, int newVal);
int mapGetVal(Map* m, int key);
void modifyKey(Map* m, int key, int newKey);
void incrementMap(Map** m);
void freeMap(Map * m);

#endif
