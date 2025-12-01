#include <stdlib.h>
#include <stdio.h>
#include "IntList.h"

IntList appendHeadIL(IntList L, size_t value) {
    IntList newel = malloc(sizeof(IntListElement));
    newel->value = value;
    newel->next = L;
    return newel;
}
IntList insertAfterIL(IntList list, IntList afterWhat, size_t value) {
    IntList newel = malloc(sizeof(IntListElement));
    newel->value = value;
    if (list == NULL) {
        newel->next = NULL;
        return newel;
    } else {
        newel->next = afterWhat->next;
        afterWhat->next = newel;
        return list;
    }
}
IntList emptyIL(IntList list) {
    IntList P = list;
    while (P->next != NULL) {
        IntList V = P->next;
        free(P);
        P = V;
    }
    free(P);
    return NULL;
}
void printIL(IntList list) {
    if (list == NULL) { printf("Empty list\n"); return; }
    IntList P = list;
    while (P != NULL) {
        printf("%llu ", P->value);
        P = P->next;
    }
    printf("\n");
}