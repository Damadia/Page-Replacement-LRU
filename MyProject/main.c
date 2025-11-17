#include "set.h"
#include "map.h"
#include <limits.h>
#include <locale.h>


int LRU(int* pages, int numFrames, int numPages)
{
	Set* s = newSet(numFrames);
	Map* m = newMap(numFrames);
	int pagesFault = 0;
	
	for (int time = 0; time < numPages; time++)
	{
		if (s->currentPos < numFrames)//Still have space in the frames
		{
			if (!inSet(s, pages[time])) //miss if the page there isn't in the set
			{
				addSet(s, pages[time]);
				pagesFault++;	
			}
			addMap(m, pages[time], time);
			updateKey(m, pages[time], time);
		}
		else //No more space, needs for replacement
		{
			int minorPage = pages[time];
			if(!inSet(s, pages[time])) //miss if the page there isn't in the set
			{
				int lru = INT_MAX;
				for (int i = 0; i < numFrames; i++)
				{
					if (mapGetVal(m, m->elements[i]->key) < lru)
					{
						lru =mapGetVal(m, m->elements[i]->key);
						minorPage = m->elements[i]->key;	
					}
				}
				pagesFault++;
			}
			modifyElementSet(s, minorPage, pages[time]);
			modifyKey(m, minorPage, pages[time]); // change key
			updateKey(m, pages[time], time);
		}
		printf("-- Marcos actuales utilizados --\n");
		printSet(s);
		printf("\n");
		printf("-- Estado actual para el tiempo %d --\n", time);
		printMap(m);
		printf("\n -- Fallos de página actuales: %d --\n\n", pagesFault);
	}
	return pagesFault;
}

int main()
{
	setlocale(LC_ALL, "");
	int pages[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
	int pages2[] = {3, 2, 1, 3, 4, 1, 6, 2, 4, 3, 4, 2, 1, 4, 5, 2, 1, 3, 4};
	int numFrames = 3, numPages = sizeof(pages2)/sizeof(pages2[0]);
	int pageFault = LRU(pages2, numFrames, numPages);
	
	printf("°° Número de fallos de página: %d °°\n", pageFault);

	Map*m = newMap(5);
	addMap(m, 2, 5);
	addMap(m, 3, 2);
	addMap(m, 0, 15);
	addMap(m, 1, 99);
	addMap(m, 4, 111);

	
	Set* s = newSet(4);
	addSet(s, 0);
	addSet(s, 4);
	addSet(s, 2);
	addSet(s, 3);
	
	//modifyElementSet(s,0,1);
	//printSet(s);
	//modifyKey(m, 2, 5);
	//printMap(m);
	return 0;
}

