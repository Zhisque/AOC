#ifndef AOC24_V2DLIST_H
#define AOC24_V2DLIST_H

#include <stdbool.h>

typedef struct elem{
    int x;
    int y;
    struct elem *next;
}V2DListElement;

typedef V2DListElement *V2DList;

typedef struct {
    int size;
    V2DListElement *head;
}V2DListPlusSize;

V2DList appendHeadV2DL(V2DList list, int x, int y);
void emptyV2DL(V2DList list);
V2DList minV2DL(int sizeMat, int mat[sizeMat][sizeMat], V2DList L);
V2DList removeV2DL(V2DList L, V2DList elem);
bool isInV2DL(V2DList L, int x, int y);

void appendHeadV2DLPS(V2DListPlusSize *list, int x, int y);
void emptyV2DLPS(V2DListPlusSize *list);

#endif //AOC24_V2DLIST_H
