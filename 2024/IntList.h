#ifndef AOC24_INTLIST_H
#define AOC24_INTLIST_H

#include <stdlib.h>

typedef struct elem2{
    size_t value;
    struct elem2 *next;
}IntListElement;

typedef IntListElement * IntList;

IntList appendHeadIL(IntList L, size_t value);
IntList insertAfterIL(IntList list, IntList afterWhat, size_t value);
IntList emptyIL(IntList list);
void printIL(IntList list);

#endif //AOC24_INTLIST_H
