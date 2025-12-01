#include <stdio.h>
#include <stdlib.h>

typedef struct { int id; int x; int y; int vx; int vy; }Object;
typedef struct elemObj{ Object *value; struct elemObj *next; }ObjListElement;
typedef ObjListElement *ObjList;
ObjList appendHeadObjList(ObjList list) {
    ObjList newel = malloc(sizeof(ObjListElement));
    newel->value = malloc(sizeof(Object));
    newel->next = list;
    newel->value->x = newel->value->y = newel->value->vx = newel->value->vy = 0;
    newel->value->id = list ? list->value->id + 1 : 0;
    return newel;
}
void emptyObjList(ObjList list) {
    ObjList P = list;
    while (P->next != NULL) {
        ObjList V = P->next;
        free(P->value);
        free(P);
        P = V;
    }
    free(P->value);
    free(P);
}
int main() {
    FILE *input = fopen("C:\\Program Files\\CLion\\AOC24\\day14.txt", "r");

    int xMax = 0, yMax = 0;
    char line[1024];
    ObjList robots = NULL;
    while (fgets(line, 1024, input)) {
        robots = appendHeadObjList(robots);
        sscanf(line, "p=%d,%d v=%d,%d", &robots->value->x, &robots->value->y, &robots->value->vx, &robots->value->vy);
        if (robots->value->x > xMax) { xMax = robots->value->x; }
        if (robots->value->y > yMax) { yMax = robots->value->y; }
    }

    //Avoir la taille du tableau
    ++xMax; ++yMax;

    for (int sec = 1; sec < 10000; ++sec) {
        int a[2][2] = {0, 0, 0, 0}, a1, a2;
        ObjList P = robots;
        while (P != NULL) {
            //Effectuer le déplacement de chaque robot
            P->value->x += P->value->vx + xMax;
            P->value->x %= xMax;
            P->value->y += P->value->vy + yMax;
            P->value->y %= yMax;

            //Calcul de l'heuristique : le safety_score est demandé dans la partie 1
            a1 = a2 = -1;
            if (P->value->x < xMax / 2) a1 = 0;
            else if (P->value->x >= (xMax + 1) / 2) a1 = 1;
            if (P->value->y < yMax / 2) a2 = 0;
            else if (P->value->y >= (yMax + 1) / 2) a2 = 1;

            if (a1 != -1 && a2 != -1) ++a[a1][a2];

            P = P->next;
        }

        //Calcul du safety_score et utilisation comme niveau d'entropie quoique peu efficace comme tel
        int safety =  a[0][0] * a[0][1] * a[1][0] * a[1][1];
        printf("Sec: %d\tSaf: %d\n", sec, safety);

        //Nombre arbitraire trouvé après plusieurs tests
        if (safety < 110000000) { break; }
    }

    //Représenter la dernière liste de robots comme tableau
    int board[xMax][yMax];
    for (int i = 0; i < xMax; ++i) for (int j = 0; j < yMax; ++j) board[i][j] = 0;
    ObjList P = robots;
    while (P != NULL) {
        ++board[P->value->x][P->value->y];
        P = P->next;
    }

    //Affichage du tableau
    for (int i = 0; i < xMax; ++i) {
        for (int j = 0; j < yMax; ++j) printf("%c", (board[i][j] ? '0' : '.'));
        printf("\n");
    }

    //Apparemment il y a memory leak mais aucune idée d'où elle vient
    emptyObjList(robots);
    return 0;
}