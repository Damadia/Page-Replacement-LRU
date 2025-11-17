#include "set.h"

Set* newSet(int n)
{
	Set* s = (Set*)malloc(sizeof(Set));
	s->elements = NULL;
	s->size = n;
	s->currentPos = 0;
	initializeSet(s);
	return s;
}

void initializeSet(Set* s)
{
	s->elements = (int*)malloc(sizeof(int)*s->size);
	/*for(int i = 0; i < s->size; i++)
		s->elements = (int)malloc(sizeof(int));*/
}

void printSet(Set* s)
{
	printf("{");
	for (int i = 0; i < s->currentPos; i++)
		printf("%d,", s->elements[i]);
	printf("}\n");
}

void copySet(Set* ogS, Set* cyS, int size)
{
	if (cyS->size < ogS->size)
		return;
	for (int i = 0; i < size; i++)
		cyS->elements[i] = ogS->elements[i];
	cyS->currentPos = ogS->currentPos;
}

void addSet(Set* s, int value)
{
	if (inSet(s, value))
		return;
	if (s->currentPos < s->size)
		s->elements[s->currentPos] = value;
	else
	{
		incrementSet(&s);
		s->elements[s->currentPos] = value;
	}
	s->currentPos += 1;
}

bool inSet(Set* s, int val)
{
	for (int i = 0; i < s->currentPos; i++)
		if (s->elements[i] == val)
			return true;
	return false;
}

void incrementSet(Set** s)
{
	Set* aux = newSet((*s)->size);
	copySet(*s, aux, (*s)->size);
	freeSet(*s);
	*s = newSet(aux->size + 1);
	copySet(aux, *s, aux->size);
	freeSet(aux);
}

void freeSet(Set* s)
{
	free(s->elements);
	free(s);
}

void copySetExcept(Set* ogS, Set* cyS, int size, int value)
{
	int offset = 0;
	for (int i = 0, j = 0; i < size; i++)
		if (ogS->elements[i] != value)
		{
			cyS->elements[j] = ogS->elements[i];	
			j++;
		}

	cyS->currentPos = ogS->currentPos - 1;
}

int deleteSet(Set** s, int value)
{
	if (inSet(*s, value)==1)
	{
		for (int i = 0; i < (*s)->currentPos; i++)
			if ((*s)->elements[i] == value)
			{
				Set* aux = newSet((*s)->currentPos-1);//I modified here
				copySetExcept((*s), aux, (*s)->currentPos, value);
				freeSet(*s);
				*s = newSet(aux->size);
				copySet(aux, *s, aux->size);
				return i; //Return position
			}
	}
	return -1;
}

void modifyElementSet(Set* s, int oldElement, int newElement)
{
	if (inSet(s, newElement))
		return;
	for (int i = 0; i < s->currentPos; i++)
		if (s->elements[i] == oldElement)
			s->elements[i] = newElement;
}

