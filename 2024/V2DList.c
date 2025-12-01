#include <stdlib.h>
#include "V2DList.h"

V2DList appendHeadV2DL(V2DList list, int x, int y) {
    V2DList newel = malloc(sizeof(V2DListElement));
    newel->next = list;
    newel->x = x;
    newel->y = y;
    return newel;
}
void emptyV2DL(V2DList list) {
    if (list == NULL) {
        return;
    }
    V2DList P = list;
    while (P->next != NULL) {
        V2DList V = P->next;
        free(P);
        P = V;
    }
    free(P);
}
V2DList minV2DL(int sizeMat, int mat[sizeMat][sizeMat], V2DList L) {
    if (!L) return 0;
    V2DList N = L, P = L;
    while (!P) {
        if (mat[N->x][N->y] > mat[P->x][P->y]) N = P;
        P = P->next;
    }
    return N;
}
V2DList removeV2DL(V2DList L, V2DList elem) {
    if (!L) return NULL;
    if (L == elem) {
        L = L->next;
        free(elem);
        return L;
    }
    V2DList P = L;
    while (P->next != elem) P = P->next;
    P->next = P->next->next;
    free(elem);
    return L;
}
bool isInV2DL(V2DList L, int x, int y) {
    V2DList P = L;
    while (P) {
        if (P->x == x && P->y == y) return true;
        P = P->next;
    }
    return false;
}


void appendHeadV2DLPS(V2DListPlusSize *list, int x, int y) {
    V2DListElement *newel = malloc(sizeof(V2DListElement));
    newel->next = list->head;
    newel->x = x;
    newel->y = y;
    list->head = newel;
    ++list->size;
}
void emptyV2DLPS(V2DListPlusSize *list) {
    if (list->size == 0) {
        return;
    }
    V2DListElement *P = list->head;
    while (P->next != NULL) {
        V2DListElement *V = P->next;
        free(P);
        P = V;
    }
    free(P);
    list->head = NULL;
    list->size = 0;
}