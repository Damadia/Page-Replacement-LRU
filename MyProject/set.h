#ifndef SET
#define SET
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

struct set{
	int size;
	int currentPos;
	int* elements;
};
typedef struct set Set;

Set* newSet(int n);
void printSet(Set* s);
void initializeSet(Set* s);
void copySet(Set* ogS, Set* cyS, int size);
void copySetExcept(Set* ogS, Set* cyS, int size, int val);
void addSet(Set* s, int value);
void incrementSet(Set** s);
bool inSet(Set* s, int val);
void freeSet(Set* s);
int deleteSet(Set** s, int val);
void modifyElementSet(Set* s, int oldElement, int newElement);


#endif
