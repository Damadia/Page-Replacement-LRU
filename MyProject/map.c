#include "map.h"

Map* newMap(int size)
{
	Map* m = (Map*)malloc(sizeof(Map));
	m->size = size;
	m->currentPos = 0;
	m->elements = (KeyVal*)malloc(sizeof(KeyVal)*size);
	initializerMap(m);
	return m;
}

void initializerMap(Map* m)
{
	for (int i = 0; i < m->size; i++)
	{
		m->elements[i] = (KeyVal*)malloc(sizeof(KeyVal));
		m->elements[i]->key = NULL;
		m->elements[i]->val = NULL;
	}	
}

void printMap(Map* m)
{
	printf("<\n");
	for(int i = 0; i < m->currentPos; i++)
		printf("%d : %d\n",m->elements[i]->key,m->elements[i]->val);
	printf(">\n");
}

void copyMap(Map* ogM, Map* cyM, int size)
{
	for(int i = 0; i < size; i++)
	{
		cyM->elements[i]->key = ogM->elements[i]->key;
		cyM->elements[i]->val = ogM->elements[i]->val;		
	}	
	cyM->currentPos = ogM->currentPos;
}

void addMap(Map* m, int key, int val)
{
	
	if (findKey(m, key) != -1)
		return;
		
	if (m->currentPos < m->size) // Still have space
	{
		m->elements[m->currentPos]->key = key;
		m->elements[m->currentPos]->val = val;
		m->currentPos += 1;
	} 
	/* Doesn't work very well
	else
	{
		incrementMap(&m);
		m->elements[m->currentPos]->key = key;
		m->elements[m->currentPos]->val = val;
	}
	*/
	//m->currentPos += 1;
}

void incrementMap(Map** m)
{
	Map* copy = newMap((*m)->currentPos);
	copyMap(*m, copy, (*m)->currentPos);
	freeMap(*m);
	*m = newMap(copy->size + 1);
	copyMap(copy, *m, copy->size);
	freeMap(copy);
}

int findKey(Map* m, int key)
{
	for (int i = 0; i < m->currentPos; i++)
		if (m->elements[i]->key == key)
			return i;
	return -1;
}

void updateKey(Map* m, int key, int newVal)
{
	int res = findKey(m, key);
	if (res != -1)
		m->elements[res]->val = newVal;
}

int mapGetVal(Map* m, int key)
{
	for (int i = 0; i < m->currentPos; i++)
		if (m->elements[i]->key == key)
			return m->elements[i]->val;
	return 	NULL;
}

void modifyKey(Map* m, int key, int newKey)
{
	if (findKey(m, newKey) != -1)
		return;
	for (int i = 0; i < m->currentPos; i++)
		if (m->elements[i]->key == key)
			m->elements[i]->key = newKey;
}

void freeMap(Map* m)
{

	free(m->elements);
	free(m);
}
