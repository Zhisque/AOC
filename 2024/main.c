#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include "V2DList.h"
#include "IntList.h"

int min(int a, int b) {
    return (a < b ? a : b);
}
void bubbleSort(int n, int *tab) {
    int temp;
    for (int i = 0; i < n; i++) for (int j = 0; j < n - i - 1; j++) if (tab[j] < tab[j+1]) {
        temp = tab[j+1];
        tab[j+1]= tab[j];
        tab[j] = temp;
    }
}

int day1() {
    FILE *input = fopen("../inputs/day1.txt","r");
    char line[256];

    int rows = 1000;
    int col1[rows], col2[rows], i = 0;
    while (fgets(line,256,input)) {
        sscanf(line,"%d   %d",&col1[i],&col2[i]);
        ++i;
    }

    bubbleSort(rows, col1);
    bubbleSort(rows, col2);

    int sum = 0;
    for (i = 0; i < rows; i++) {
        for (int j = 0; j < rows; j++) {
            if (col1[i] == col2[j]) {
                sum += col1[i];
                printf("%d = %d\n",col1[i],sum);
            }
        }
    }

    printf("%d\n",sum);

    fclose(input);
    return 0;
}

bool checkWo(int n,const int row[n],int incr,int l) {
    int i = 0, j = 1;
    while (j < n) {
        if (i == l) { i++; }
        if (j == l) { j++; }
        if (i == j) { j++; }
        if (j == n) { return true; }

        int a = row[i] - row[j];
        if (a != incr && a != 2*incr && a != 3*incr) {
            return false;
        }
        i++;
        j++;
    }
    return true;
}
bool check(int n, int row[n], int incr) {
    for (int i = 0; i < n-1; i++) {
        int a = row[i] - row[i+1];
        if (a != incr && a != 2*incr && a != 3*incr) {
            if (!checkWo(n,row,incr,i) && !checkWo(n,row,incr,i+1)) {
                return false;
            } else {
                return true;
            }
        }
    }
    return true;
}
int day2() {
    FILE *input = fopen("../inputs/day2.txt","r");
    char line[256];

    int row[8] = {2,2,2,2,2,2,2,2}, count = 0;
    while (fgets(line,256,input)) {
        for (int i = 0; i < 8; i++) { row[i] = 0; }
        sscanf(line,"%d %d %d %d %d %d %d %d",&row[0],&row[1],&row[2],&row[3],&row[4],&row[5],&row[6],&row[7]);

        int n = 0;
        while (n < 8 && row[n] != 0) { n++; }
        if (check(n,row,1) || check(n,row,-1)) { count++; }
    }

    printf("%d",count);

    fclose(input);
    return 0;
}

typedef enum {
    STANDBY,
    NUM1,
    NUM2
}Mul;
int day3()  {
    FILE *input = fopen("../inputs/day3.txt","r");
    char line[4000];

    bool act = 1;
    int c = 0, mul = STANDBY, a[2], sum = 0;
    fgets(line,sizeof(line),input);

    while (line[c] != '\0') {
        if (line[c] == '\n') {
            fgets(line, sizeof(line), input);
            c = 0;
            continue;
        } else if (!strncmp(&line[c],"do()",4)) {
            c += 3;
            act = true;
        } else if (!strncmp(&line[c],"don't()",7)) {
            c += 6;
            act = false;
        } else if (!strncmp(&line[c],"mul(",4)) {
            c += 3;
            mul = NUM1;
        } else if (act) {
            switch (line[c]) {
                case ',':
                    if (mul == NUM1) mul = NUM2;
                    else mul = STANDBY;
                    break;
                case ')':
                    if (mul == NUM2) {
                        printf("%d,%d = %d\n", a[0], a[1], sum);
                        sum += a[0] * a[1];
                        a[0] = a[1] = 0;
                    }
                    mul = STANDBY;
                    break;
                case '0'...'9':
                    if (mul != STANDBY) {
                        a[mul == NUM1] = a[mul == NUM1] * 10 + line[c] - '0';
                    } else mul = STANDBY;
                    break;
                default:
                    mul = STANDBY;
            }
        }
        if (mul == STANDBY) {
            a[0] = a[1] = 0;
        }
        c++;
    }

    printf("%d\n",sum);

    fclose(input);
    return 0;
}

int day4(int part) {
    FILE *input = fopen("../inputs/day4.txt","r");
    char line[500];
    int sizeLine = 140, nLine = 140, i = 0, j, count = 0;

    char xmas[nLine][sizeLine];
    while (fgets(line,sizeof(line),input)) {
        strcpy(xmas[i], line);
        ++i;
    }

    if (part == 1) {
        for (i = 0; i < nLine; ++i)
            for (j = 0; j < sizeLine; ++j)
                if (xmas[i][j] == 'X')
                    for (int l = -1; l < 2; ++l)
                        for (int u = -1; u < 2; ++u)
                            if (0 <= j + 3 * l && j + 3 * l < sizeLine && 0 <= i + 3 * u && i + 3 * u < nLine &&
                                xmas[i + u][j + l] == 'M' && xmas[i + 2 * u][j + 2 * l] == 'A' && xmas[i + 3 * u][j + 3 * l] == 'S')
                                ++count;
    } else {
        for (i = 0; i < nLine; ++i)
            for (j = 0; j < sizeLine; ++j)
                if (xmas[i][j] == 'A' && 0 < i && i < nLine-1 && 0 < j && j < sizeLine-1 &&
                ((xmas[i-1][j-1] == 'M' && xmas[i+1][j+1] == 'S') || (xmas[i-1][j-1] == 'S' && xmas[i+1][j+1] == 'M')) &&
                ((xmas[i-1][j+1] == 'M' && xmas[i+1][j-1] == 'S') || (xmas[i-1][j+1] == 'S' && xmas[i+1][j-1] == 'M')))
                                ++count;
    }
    printf("%d\n",count);

    fclose(input);
    return 0;
}

typedef int (*OperationRules)(int, int, int, int[][2]);
int smallerThanRules(int a, int b, int nRules, int rules[nRules][2]) {
    for (int k = 0; k < nRules; k++) {
        if (rules[k][0] == a && rules[k][1] == b) { return 1; }
        else if (rules[k][0] == b && rules[k][1] == a) { return 0; }
    }
    return 1;
}
void bubbleSortRules(int n, int *tab, OperationRules opSmaller, int nRules, int rules[nRules][2]) {
    int temp;
    for (int i = 0; i < n; i++) for (int j = 0; j < n - i - 1; j++) if (opSmaller(tab[j+1], tab[j], nRules, rules)) {
                temp = tab[j+1];
                tab[j+1]= tab[j];
                tab[j] = temp;
            }
}
int day5(bool error) {
    FILE *input = fopen("../inputs/day5.txt","r");
    char line[1024];

    int nRules = 1176, rules[nRules][2];
    for (int i = 0; i < nRules; ++i) {
        fgets(line,1024,input);
        sscanf(line, "%d|%d", &rules[i][0], &rules[i][1]);
    }
    fgets(line,1024,input);

    int sum = 0;
    while (fgets(line, 1024, input)) {
        bool keep = true;
        int c, vals[16] = {10 * (line[0] - '0') + (line[1] - '0'),0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        for (c = 1; line[3 * c - 1] != '\n'; ++c) {
            vals[c] = 10 * (line[3 * c] - '0') + (line[3 * c + 1] - '0');
        }
        for (int i = 0; i < c; ++i) for (int j = i + 1; j < c; ++j)
            if (!smallerThanRules(vals[i], vals[j], nRules, rules)) { keep = 0; goto stop; }
        stop:
        if (!keep) {
            bubbleSortRules(c, vals, smallerThanRules, nRules, rules);
        }
        printf("%d,%d,%d,%d,%d : %d\n",vals[0],vals[1],vals[2],vals[3],vals[4],keep);
        sum += (error ^ keep) * vals[c/2];
    }
    printf("%d",sum);

    fclose(input);
    return 0;
}

typedef enum {
    UP, RIGHT, DOWN, LEFT
}Direction;
bool runGuard(int sizeMat, char lab[sizeMat][sizeMat+1], int guardStart[3], bool XOverR) {
    bool turned = false;
    int guard[3] = {guardStart[0], guardStart[1], guardStart[2]};
    while (0 <= guard[0] && guard[0] < sizeMat && 0 <= guard[1] && guard[1] < sizeMat) {
        int nextPos[2] = {guard[0], guard[1]};
        switch (guard[2]) {
            case UP:    --nextPos[0];   break;
            case RIGHT: ++nextPos[1];   break;
            case DOWN:  ++nextPos[0];   break;
            case LEFT:  --nextPos[1];   break;
        }
        if (0 <= nextPos[0] && nextPos[0] < sizeMat && 0 <= nextPos[1] && nextPos[1] < sizeMat && lab[nextPos[0]][nextPos[1]] == '#') {
            ++guard[2];
            guard[2] %= 4;
            if (lab[guard[0]][guard[1]] == 'R' && !turned) {
                //printf("%d, %d, %d\n", guard[0], guard[1], guard[2]);
                //for (int i = 0; i < sizeMat; ++i) { printf("%s\n", lab[i]); }
                //printf("\n");
                return true;
            }
            if (!XOverR) { lab[guard[0]][guard[1]] = 'R'; }
            turned = true;
        } else {
            if (XOverR) { lab[guard[0]][guard[1]] = 'X'; }
            guard[0] = nextPos[0];
            guard[1] = nextPos[1];
            turned = false;
        }
    }
    return false;
}
int day6() {
    FILE *input = fopen("../inputs/day6.txt", "r");
    int sizeMat = 130; //10-130
    char line[1024], lab[sizeMat][sizeMat+1];

    int guard[3] = {-1,-1,UP};
    for (int i = 0; i < sizeMat; ++i) {
        fgets(line, 1024, input);
        strcpy(lab[i], line);
        lab[i][sizeMat] = '\0';
        if (guard[0] == -1) for (int c = 0; c < sizeMat; c++) if (line[c] == '^') { guard[0] = i; guard[1] = c; }
    }
    printf("%d,%d\n", guard[0], guard[1]);

    int countBlocks = 0;
    char labCpy[sizeMat+1][sizeMat+1];
    runGuard(sizeMat, lab, guard, true);
    for (int i = 0; i < sizeMat; ++i) for (int j = 0; j < sizeMat; ++j) {
        if (lab[i][j] == 'X') {
            for (int l = 0; l < sizeMat; ++l) { strcpy(labCpy[l],lab[l]); }
            labCpy[i][j] = '#';
            countBlocks += runGuard(sizeMat, labCpy, guard, false);
        }
    }

    int count = 0;
    for (int i = 0; i < sizeMat; ++i) for (int j = 0; j < sizeMat; ++j) if (lab[i][j] == 'X') { ++count; }
    printf("%d,%d\n",count,countBlocks);

    return 0;
}

int upperPow10(int num) {
    int pow = 1;
    while (num != 0) {
        num /= 10;
        pow *= 10;
    }
    return pow;
}
bool doesItWork(size_t result, int nNums, const int* nums) {
    const int val = nums[nNums - 1], pow = upperPow10(val);
    if (!nNums) { return false; }
    if (nNums == 1) { return result == nums[0]; }
    return doesItWork(result - val, nNums - 1, nums) ||
           (!(result % val) && doesItWork(result / val, nNums - 1, nums)) ||
           (result % pow == val && doesItWork(result / pow, nNums - 1, nums));
}
int day7() {
    FILE *input = fopen("../inputs/day7.txt","r");
    char line[256];

    size_t sum = 0, max = 0;
    while (fgets(line,sizeof(line),input)) {
        size_t result;
        int maxNums = 20, nums[maxNums], nNums = 0;

        for (int i = 0; i < maxNums; ++i) { nums[i] = 0; }
        char *token = strtok(line, ":");
        sscanf(token, "%llu", &result);

        token = strtok(NULL, ":");
        token = strtok(token, " ");
        while (token != NULL) {
            sscanf(token, "%d", &nums[nNums]);
            ++nNums;
            token = strtok(NULL, " ");
            if (nNums == maxNums) { perror("Max Nums Exceeded"); return 1; }
        }

        if (result > max) { max = result; }
        bool works = doesItWork(result, nNums, nums);
        sum += works * result;
    }

    printf("%llu\n", sum);
    fclose(input);
    return 0;
}

int day8() {
    FILE *input = fopen("../inputs/day8.txt","r");
    char line[256];
    int sizeMat = 50, antennas[sizeMat][sizeMat], antiNodes[sizeMat][sizeMat], l = 0;

    for (int i = 0; i < sizeMat; ++i) for (int j = 0; j < sizeMat; ++j) { antennas[i][j] = antiNodes[i][j] = 0; }
    while (fgets(line, 256, input)) {
        int c = 0;
        while (line[c] != '\n' && line[c] != '\0') {
            antennas[l][c] = (int) line[c];
            ++c;
        }
        ++l;
    }
    for (int i = 0; i < sizeMat; ++i) for (int j = 0; j < sizeMat; ++j) {
            if (antennas[i][j] != '.' && antennas[i][j] != '#') {
                printf("-%c : %d, %d\n", antennas[i][j], i, j);
                for (l = i; l < sizeMat; ++l) for (int c = 0; c < sizeMat; ++c) {
                        if ((l != i || c != j) && antennas[i][j] == antennas[l][c]) {
                            printf("-- %d, %d\n", l, c);
                            int diffX = i - l, diffY = j - c, ct = 0;
                            while (0 <= i - ct * diffX && i - ct * diffX < sizeMat && 0 <= j - ct * diffY && j - ct * diffY < sizeMat) {
                                if (antennas[i - ct * diffX][j - ct * diffY] == '.') { antennas[i - ct * diffX][j - ct * diffY] = '#'; }
                                ++ct;
                            }
                            ct = 0;
                            while (0 <= i + ct * diffX && i + ct * diffX < sizeMat && 0 <= j + ct * diffY && j + ct * diffY < sizeMat) {
                                if (antennas[i + ct * diffX][j + ct * diffY] == '.') { antennas[i + ct * diffX][j + ct * diffY] = '#'; }
                                ++ct;
                            }
                        }
                    }
            }
        }
    int count = 0;
    for (int i = 0; i < sizeMat; ++i) {
        for (int j = 0; j < sizeMat; ++j) {
            printf("%c", antennas[i][j]);
            count += antennas[i][j] != '.';
        }
        printf("\n");
    }

    printf("%d\n", count);

    fclose(input);
    return 0;
}

int day9(int part) {
    FILE *input = fopen("../inputs/day9.txt", "r");
    char line[20100];
    fgets(line, 20100, input);

    short checkList[10000], checkList2[10000];
    short disk[100000], fileNum = 0;
    int d = 0;
    for (int c = 0; line[c] != '\0'; ++c) {
        int endPart = d + line[c] - '0';
        for (d; d < endPart; ++d) {
            if (d >= 100000) { perror("Not enough space on disk!"); return 1; }
            if (c % 2) {
                disk[d] = -1;
            } else {
                disk[d] = fileNum;
                checkList[fileNum] = (short) (line[c] - '0');
            }

        }
        fileNum += !(c%2);
    }

    //for (int i = 0; i < d; ++i) { printf("%d,", disk[i]); }
    printf("\n");
    int chunk = d - 1;
    if (part == 1) {
        for (int i = 0; i < chunk; ++i) if (disk[i] == -1) {
                while (disk[chunk] == -1) { --chunk; }
                disk[i] = disk[chunk];
                disk[chunk] = -1;
                --chunk;
            }
    } else {
        while (chunk > 0) {
            short numChunk = disk[chunk], sizeChunk = 0;

            if (numChunk != -1) {
                while (disk[chunk] == numChunk) {
                    ++sizeChunk;
                    --chunk;
                }
                int searchPlace = 0, sizePlace = 0;
                while (searchPlace < chunk && sizePlace < sizeChunk) {
                    if (disk[searchPlace] == -1) {
                        ++sizePlace;
                    } else {
                        sizePlace = 0;
                    }
                    ++searchPlace;
                }
                if (sizePlace == sizeChunk) for (int i = 0; i < sizeChunk; ++i) {
                        disk[searchPlace - i - 1] = numChunk;
                        disk[chunk + i + 1] = -1;
                    }
            } else {
                --chunk;
            }
        }
    }

    //for (int i = 0; i < d; ++i) { printf("%d,", disk[i]); }
    printf("\n");

    size_t checkSum = 0;
    for (int i = 0; i < d; ++i) if (disk[i] != -1) {
        checkSum += i * disk[i];
        //printf("%d: %d = %llu\n", i, disk[i], checkSum);
    }

    short countN = 0;
    int numN, i = 0;
    while (i < d) {
        numN = disk[i];
        countN = 0;
        while (disk[i] == numN) {
            ++countN;
            ++i;
        }
        if (numN != -1) {
            checkList2[numN] = countN;
        }
    }

    printf("%llu\n", checkSum);

    fclose(input);
    return 1;
}


void search(int sizeMap, int tMap[sizeMap][sizeMap], int x, int y, int searchedVal, V2DListPlusSize *outputList) {
    if (x < 0 || x >= sizeMap || y < 0 || y >= sizeMap || tMap[x][y] != searchedVal) {
        return;
    } else if (searchedVal == 9) {
        V2DListElement *P = outputList->head;
        /*while (P != NULL && !(P->x == x && P->y == y)) {
            P = P->next;
        }
        if (P == NULL)*/ {
            appendHeadV2DLPS(outputList, x, y);
        }
    } else {
        search(sizeMap, tMap, x+1, y, searchedVal+1, outputList);
        search(sizeMap, tMap, x-1, y, searchedVal+1, outputList);
        search(sizeMap, tMap, x, y+1, searchedVal+1, outputList);
        search(sizeMap, tMap, x, y-1, searchedVal+1, outputList);
    }
}
int day10() {
    FILE *input = fopen("../inputs/day10.txt", "r");
    char line[1024];

    int sizeMap = 52, tMap[sizeMap][sizeMap], i = 0, j, n0 = 0, n9 = 0;
    while (fgets(line, 1024, input)) {
        j = 0;
        while (line[j] != '\n' && line[j] != '\0') {
            tMap[i][j] = (short) (line[j] - '0');
            n0 += (line[j] == '0');
            n9 += (line[j] == '9');
            ++j;
        }
        ++i;
    }

    V2DListPlusSize l = {0, NULL};
    int count = 0;
    for (i = 0; i < sizeMap; ++i) for (j = 0; j < sizeMap; ++j) if (tMap[i][j] == 0) {
                emptyV2DLPS(&l);
                search(sizeMap, tMap, i, j, 0, &l);
                count += l.size;
            }

    printf("%d", count);

    fclose(input);
    return 1;
}

typedef struct elem3{ size_t key; size_t value; struct elem3 *next; }LLUDicoEntry;
typedef LLUDicoEntry * LLUDico;
LLUDico addEntry(LLUDico L, size_t key, size_t value) {
    LLUDico newel = malloc(sizeof(LLUDicoEntry));
    newel->key = key;
    newel->value = value;
    newel->next = L;
    return newel;
}
LLUDico sumOrAddEntry(LLUDico list, size_t key, size_t value) {
    LLUDico P = list;
    while (P != NULL) {
        if (P->key == key) {
            P->value += value;
            return list;
        }
        P = P->next;
    }
    return addEntry(list, key, value);
}
LLUDico emptyDico(LLUDico list) {
    if (list != NULL) {
        LLUDico P = list;
        while (P->next != NULL) {
            LLUDico V = P->next;
            free(P);
            P = V;
        }
        free(P);
    }
    return NULL;
}
void printDico(LLUDico list) {
    if (list == NULL) { printf("Empty list\n"); return; }
    LLUDico P = list;
    while (P != NULL) {
        printf("%zux%zu ", P->value, P->key);
        P = P->next;
    }
    printf("\n");
}

int nDigits(size_t n) {
    char str[32];
    sprintf(str, "%llu", n);
    return (int) strlen(str);
}
int day11() {
    FILE *input = fopen("../inputs/day11.txt", "r");
    char line[1024];
    fgets(line, 1024, input);

    //Choper la liste initiale
    char *token = strtok(line, " ");
    LLUDico L = addEntry(NULL, 0, 1);
    sscanf(token, "%llu", &L->key);
    token = strtok(NULL, " ");
    while (token != NULL) {
        L = addEntry(L, 0, 1);
        sscanf(token, "%llu", &L->key);
        token = strtok(NULL, " ");
    }

    LLUDico P, L2 = NULL;
    //Itérations
    for (int i = 0; i < 75; ++i) {
        P = L;
        size_t count = 0;
        while (P != NULL) {
            count += P->value;
            P = P->next;
        }
        printf("%d: %llu\n", i, count);
        //printDico(L);
        P = L;
        L2 = NULL;
        while (P != NULL) {
            if (P->key == 0) {
                L2 = sumOrAddEntry(L2, 1, P->value);
            } else {
                int dig = nDigits(P->key);
                int powHalf = (int) pow(10, (int) (dig/2));
                if (dig%2) {
                    if (P->key >= SIZE_MAX / 2024) {
                        printf("\n---%llu\n", P->key);
                    }
                    L2 = sumOrAddEntry(L2, P->key * 2024, P->value);
                } else {
                    L2 = sumOrAddEntry(L2, P->key % powHalf, P->value);
                    L2 = sumOrAddEntry(L2, P->key / powHalf, P->value);
                }
            }
            P = P->next;
        }
        emptyDico(L);
        L = L2;
        //printf("\n");
    }
    //printDico(L);

    P = L;
    size_t count = 0;
    while (P != NULL) {
        count += P->value;
        P = P->next;
    }
    printf("%llu\n", count);

    emptyDico(L);
    return 0;
}

typedef struct {
    int value;
    int area;
    int perimeter;
    int nSides;
}Zone;
void neigh(int sizeGarden, int garden[sizeGarden][sizeGarden][2], int i, int j, Zone *z) {
    if (garden[i][j][0] != z->value || garden[i][j][1]) {
        return;
    }
    int a = 0;
    garden[i][j][1] = true;
    ++z->area;
    if (i <= 0 || garden[i][j][0] != garden[i-1][j][0]) {
        ++z->perimeter; ++a;
    } else {
        neigh(sizeGarden, garden, i-1, j, z);
    }
    if (i >= sizeGarden-1 || garden[i][j][0] != garden[i+1][j][0]) {
        ++z->perimeter; a += 2;
    } else {
        neigh(sizeGarden, garden, i+1, j, z);
    }
    if (j <= 0 || garden[i][j][0] != garden[i][j-1][0]) {
        ++z->perimeter; a += 4;
    } else {
        neigh(sizeGarden, garden, i, j-1, z);
    }
    if (j >= sizeGarden-1 || garden[i][j][0] != garden[i][j+1][0]) {
        ++z->perimeter; a += 8;
    } else {
        neigh(sizeGarden, garden, i, j+1, z);
    }
}
int day12() {
    FILE *input = fopen("../inputs/day12.txt", "r");
    int sizeGarden = 5;
    char line[sizeGarden+1];
    int garden[sizeGarden][sizeGarden][2];
    for (int i = 0; i < sizeGarden; ++i) {
        fgets(line, sizeGarden+10, input);
        for (int j = 0; j < sizeGarden; ++j) {
            garden[i][j][0] = (int) line[j];
            garden[i][j][1] = 0;
        }
    }

    int sum = 0;
    for (int i = 0; i < sizeGarden; ++i) for (int j = 0; j < sizeGarden; ++j) if (!garden[i][j][1]) {
        Zone zone = {garden[i][j][0], 0, 0,0};
        neigh(sizeGarden, garden, i, j, &zone);
        printf("%c\tA:%d\tP:%d\t", zone.value, zone.perimeter, zone.area);
        sum += zone.nSides * zone.area;

        Direction dir = UP;
        int x = i, y = j;
        do {
            garden[i][j][1] = 2;
            switch (dir) {
                case UP:
                    if (x > 0 && garden[x-1][y][0] == zone.value) {
                        ++zone.nSides; dir = LEFT; --x;
                    } else if (y < sizeGarden-1 && garden[x][y+1][0] == zone.value) {
                        ++y;
                    } else {
                        ++zone.nSides; dir = RIGHT;
                    }
                    break;
                case RIGHT:
                    if (y < sizeGarden-1 && garden[x][y+1][0] == zone.value) {
                        ++zone.nSides; dir = UP; ++y;
                    } else if (x < sizeGarden-1 && garden[x+1][y][0] == zone.value) {
                        ++x;
                    } else {
                        ++zone.nSides; dir = DOWN;
                    }
                    break;
                case DOWN:
                    if (x < sizeGarden-1 && garden[x+1][y][0] == zone.value) {
                        ++zone.nSides; dir = RIGHT; ++x;
                    } else if (y > 0 && garden[x][y-1][0] == zone.value) {
                        --y;
                    } else {
                        ++zone.nSides; dir = LEFT;
                    }
                    break;
                case LEFT:
                    if (y > 0 && garden[x][y-1][0] == zone.value) {
                        ++zone.nSides; dir = DOWN; --y;
                    } else if (x > 0 && garden[x-1][y][0] == zone.value) {
                        --x;
                    } else {
                        ++zone.nSides; dir = UP;
                    }
                    break;
            }
        } while (x != i || y != j || dir != UP);

        printf("C:%d\n", zone.nSides);
    }
    printf("Sum = %d\n", sum);

    return 0;
}

int day13() {
    FILE *input = fopen("../inputs/day13.txt", "r");

    long long xa, ya, xb, yb, x, y, sum = 0;
    char line[1024];
    while (fgets(line, 1024, input)) {
        sscanf(line, "Button A: X+%lld, Y+%lld", &xa, &ya);
        fgets(line, 1024, input);
        sscanf(line, "Button B: X+%lld, Y+%lld", &xb, &yb);
        fgets(line, 1024, input);
        sscanf(line, "Prize: X=%lld, Y=%lld", &x, &y);

        x += 10000000000000; y += 10000000000000;

        long long h = (x * ya - xa * y), b = (xb * ya - xa * yb);
        long long B = h/b, A = (x - xb * B)/xa;
        if (A*xa + B*xb == x && A*ya + B*yb == y) {
            sum  += A*3 + B;
        }
        /*printf("Xa:%lld\tXb:%lld\tYa:%lld\tYb:%lld\tX:%lld\tY:%lld\n", xa, xb, ya, yb, x, y);
        printf("H:%zu\tB:%zu\n", h, b);
        printf("A:%lld\tB:%lld\n", A, B);
        printf("P:%lld\tS:%lld\n\n", n, sum);*/
        fgets(line, 1024, input);
    }
    printf("%lld\n", sum);

    fclose(input);
    return 0;
}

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
int day14() {
    FILE *input = fopen("../inputs/day14.txt", "r");

    int xMax = 0, yMax = 0;
    char line[1024];
    ObjList robots = NULL;
    while (fgets(line, 1024, input)) {
        robots = appendHeadObjList(robots);
        sscanf(line, "p=%d,%d v=%d,%d", &robots->value->x, &robots->value->y, &robots->value->vx, &robots->value->vy);
        if (robots->value->x > xMax) { xMax = robots->value->x; }
        if (robots->value->y > yMax) { yMax = robots->value->y; }
    }

    ++xMax; ++yMax;

    int sec = 1;
    while (sec < 10000) {
        int a[2][2] = {0, 0, 0, 0}, a1, a2;
        ObjList P = robots;
        while (P != NULL) {
            P->value->x += P->value->vx + xMax;
            P->value->x %= xMax;
            P->value->y += P->value->vy + yMax;
            P->value->y %= yMax;

            a1 = a2 = -1;
            if (P->value->x < xMax / 2) a1 = 0;
            else if (P->value->x >= (xMax + 1) / 2) a1 = 1;
            if (P->value->y < yMax / 2) a2 = 0;
            else if (P->value->y >= (yMax + 1) / 2) a2 = 1;

            if (a1 != -1 && a2 != -1) ++a[a1][a2];

            P = P->next;
        }
        int safety =  a[0][0] * a[0][1] * a[1][0] * a[1][1];
        printf("S: %d\tD: %d\n", sec, safety);
        if (safety < 110000000) { break; }
        ++sec;
    }

    int board[xMax][yMax];
    for (int i = 0; i < xMax; ++i) for (int j = 0; j < yMax; ++j) board[i][j] = 0;
    ObjList P = robots;
    while (P != NULL) {
        ++board[P->value->x][P->value->y];
        P = P->next;
    }
    for (int i = 0; i < xMax; ++i) {
        for (int j = 0; j < yMax; ++j) printf("%c", (board[i][j] ? '0' : '.'));
        printf("\n");
    }

    emptyObjList(robots);
    return 0;
}

bool canmove(int sizeW, char W[sizeW][sizeW+1], int x, int y, Direction direction) {
    if (W[x][y] == '#') return false;
    else if (W[x][y] == '.') return true;
    else {
        int nextX = x + (direction == UP ? -1 : (direction == DOWN ? 1 : 0));
        int nextY = y + (direction == LEFT ? -1 : (direction == RIGHT ? 1 : 0));
        return canmove(sizeW, W, nextX, nextY, direction);
    }
}
void move(int sizeW, char W[sizeW][sizeW+1], int x, int y, Direction direction) {
    if (W[x][y] != '#' && W[x][y] != '.') {
        int nextX = x + (direction == UP ? -1 : (direction == DOWN ? 1 : 0));
        int nextY = y + (direction == LEFT ? -1 : (direction == RIGHT ? 1 : 0));
        move(sizeW, W, nextX, nextY, direction);
        W[nextX][nextY] = W[x][y];
        W[x][y] = '.';
    }
}
bool canmove2(int sizeW, char W[sizeW][2*sizeW+1], int x, int y, Direction direction) {
    if (W[x][y] == '#') return false;
    else if (W[x][y] == '.') return true;
    else if (W[x][y] == '@') {
        int nextX = x + (direction == UP ? -1 : (direction == DOWN ? 1 : 0));
        int nextY = y + (direction == LEFT ? -1 : (direction == RIGHT ? 1 : 0));
        return canmove2(sizeW, W, nextX, nextY, direction);
    } else if (direction == UP || direction == DOWN) {
        int nextX = x + (direction == UP ? -1 : 1);
        int nextY = y;
        return canmove2(sizeW, W, nextX, nextY, direction) &&
               canmove2(sizeW, W, nextX, nextY + (W[x][y] == '[' ? 1 : -1), direction);
    } else {
        int nextX = x;
        int nextY = y + (direction == LEFT ? -2 : 2);
        return canmove2(sizeW, W, nextX, nextY, direction);
    }
}
void move2(int sizeW, char W[sizeW][2*sizeW+1], int x, int y, Direction direction) {
    if (W[x][y] == '#' || W[x][y] == '.') {
        return;
    } else if (W[x][y] == '@') {
        int nextX = x + (direction == UP ? -1 : (direction == DOWN ? 1 : 0));
        int nextY = y + (direction == LEFT ? -1 : (direction == RIGHT ? 1 : 0));
        move2(sizeW, W, nextX, nextY, direction);
        W[nextX][nextY] = W[x][y];
        W[x][y] = '.';
    } else if (direction == UP || direction == DOWN) {
        int nextX = x + (direction == UP ? -1 : 1), y2 = y + (W[x][y] == '[' ? 1 : -1);
        move2(sizeW, W, nextX, y, direction);
        move2(sizeW, W, nextX, y2, direction);
        W[nextX][y] = W[x][y];
        W[nextX][y2] = W[x][y2];
        W[x][y2] = W[x][y] = '.';
    } else {
        int yDiff = (direction == LEFT ? -1 : 1);
        move2(sizeW, W, x, y + 2 * yDiff, direction);
        W[x][y + 2 * yDiff] = W[x][y + yDiff];
        W[x][y + yDiff] = W[x][y];
        W[x][y] = '.';
    }
}
int day15() {
    FILE *input = fopen("../inputs/day15.txt", "r");
    char line1[1024];
    fgets(line1, 1024, input);
    int sizeWarehouse = (int) strlen(line1) - 1;
    char warehouse[sizeWarehouse][sizeWarehouse+1];
    strcpy(warehouse[0], line1);
    warehouse[0][sizeWarehouse] = '\0';
    int i = 1;
    while (i < sizeWarehouse) {
        fgets(warehouse[i],sizeWarehouse+1, input);
        fgetc(input);
        ++i;
    }

    char warehouseX2[sizeWarehouse][sizeWarehouse * 2 + 1];
    for (int j = 0; j < sizeWarehouse; ++j) {
        for (int k = 0; k < sizeWarehouse; ++k) {
            switch (warehouse[j][k]) {
                case '@':
                    warehouseX2[j][2*k] = '@';
                    warehouseX2[j][2*k+1] = '.';
                    break;
                case 'O':
                    warehouseX2[j][2*k] = '[';
                    warehouseX2[j][2*k+1] = ']';
                    break;
                default:
                    warehouseX2[j][2*k] = warehouse[j][k];
                    warehouseX2[j][2*k+1] = warehouse[j][k];
                    break;
            }
        }
        warehouseX2[j][2*sizeWarehouse+1] = '\0';
    }

    int x = -1, y = -1;
    for (i = 0; i < sizeWarehouse; ++i) for (int j = 0; j < 2*sizeWarehouse; ++j) if (warehouseX2[i][j] == '@') { x = i; y = j; break; }

    while (fgets(line1, 1024, input)) {
        for (i = 0; line1[i] != '\n' && line1[i] != '\0'; ++i) {
            Direction dir;
            switch (line1[i]) {
                case '^': dir = UP;     break;
                case '>': dir = RIGHT;  break;
                case 'v': dir = DOWN;   break;
                case '<': dir = LEFT;   break;
            }
            if (canmove2(sizeWarehouse, warehouseX2, x, y, dir)) {
                move2(sizeWarehouse, warehouseX2, x, y, dir);
                switch (line1[i]) {
                    case '^': --x;  break;
                    case '>': ++y;  break;
                    case 'v': ++x;  break;
                    case '<': --y;  break;
                }
            }
            /*
            printf("D: %d\tX: %d\tY: %d\n", dir, x, y);
            for (int j = 0; j < sizeWarehouse; ++j) {
                for (int k = 0; k < 2*sizeWarehouse; ++k) {
                    printf("%c", warehouseX2[j][k]);
                }
                printf("\n");
            }
            printf("\n");*/
        }
    }

    int sum = 0;
    for (int j = 0; j < sizeWarehouse; ++j) for (int k = 0; k < 2*sizeWarehouse; ++k)
            if (warehouseX2[j][k] == '[') sum += 100 * j + k;

    printf("Sum: %d", sum);
    return 0;
}


void pathsToO(int sizeRace, int race[sizeRace][sizeRace], int x, int y, int searchedValue) {
    if (searchedValue > 0 && race[x][y] == searchedValue) {
        race[x][y] = -500;
        int diff1[4][2] = {{2,0},{0,-2},{0,2},{-2,0}};
        int diff2[4][2] = {{-1,1},{-1,-1},{1,1},{1,-1}};
        for (int i = 0; i < 4; ++i) {
            if (race[x+diff1[i][0]/2][y+diff1[i][1]/2] != -2 && race[x+diff1[i][0]][y+diff1[i][1]] == searchedValue-2) {
                race[x+diff1[i][0]/2][y+diff1[i][1]/2] = -500;
                pathsToO(sizeRace, race, x+diff1[i][0], y+diff1[i][1], searchedValue-2);
            }
            if (race[x+diff2[i][0]][y] != -2) {
                race[x+diff2[i][0]][y] = -500;
                pathsToO(sizeRace, race, x + diff2[i][0], y + diff2[i][1], searchedValue - 1002);
            } else if (race[x][y+diff2[i][1]] != -2) {
                race[x][y+diff2[i][1]] = -500;
                pathsToO(sizeRace, race, x + diff2[i][0], y + diff2[i][1], searchedValue - 1002);
            }
        }
    }
}
int day16() {
    FILE *input = fopen("../inputs/day16.txt", "r");
    char line[1024];
    fgets(line, 1024, input);
    int sizeRace = (int) strlen(line) - 1, race[sizeRace][sizeRace], i = 0, Sx, Sy, Ex, Ey;
    do {
        for (int j = 0; j < sizeRace; ++j) {
            switch (line[j]) {
                case '#':
                    race[i][j] = -2;
                    break;
                case 'E':
                    Ex = i; Ey = j;
                case '.':
                    race[i][j] = -1;
                    break;
                case 'S':
                    Sx = i; Sy = j;
                    race[i][j] = 0;
                    break;
            }
        }
        ++i;
    } while (fgets(line, 1024, input));

    V2DList L = NULL;
    if (race[Sx-1][Sy] != -2) {
        L = appendHeadV2DL(L, Sx - 1, Sy);
        race[Sx - 1][Sy] = 1001;
    }
    if (race[Sx][Sy+1] != -2) {
        L = appendHeadV2DL(L, Sx, Sy + 1);
        race[Sx][Sy + 1] = 1;
    }

    int diff1[4][2] = {{2,0},{0,-2},{0,2},{-2,0}};
    int diff2[4][2] = {{-1,1},{-1,-1},{1,1},{1,-1}};
    while (L != NULL) {
        //Search min
        V2DList P = L, N = L;
        while (N != NULL) {
            if (race[P->x][P->y] >= race[N->x][N->y]) {
                P = N;
            }
            N = N->next;
        }

        //Update neighbors
        for (i = 0; i < 4; ++i) {
            int nextX = P->x + diff1[i][0], nextY = P->y + diff1[i][1];
            if (race[nextX - diff1[i][0]/2][nextY - diff1[i][1]/2] != -2) {
                if (race[nextX][nextY] == -1) {
                    L = appendHeadV2DL(L, nextX, nextY);
                    race[nextX][nextY] = race[P->x][P->y] + 2;
                } else if (race[P->x][P->y] + 2 < race[nextX][nextY]) {
                    race[nextX][nextY] = race[P->x][P->y] + 2;
                }
            }
            nextX = P->x + diff2[i][0];
            nextY = P->y + diff2[i][1];
            if (race[nextX - diff2[i][0]][nextY] != -2 || race[nextX][nextY - diff2[i][1]] != -2) {
                if (race[nextX][nextY] == -1) {
                    L = appendHeadV2DL(L, nextX, nextY);
                    race[nextX][nextY] = race[P->x][P->y] + 1002;
                } else if (race[P->x][P->y] + 1002 < race[nextX][nextY]) {
                    race[nextX][nextY] = race[P->x][P->y] + 1002;
                }
            }

        }

        //Remove min
        if (L == P) {
            L = L->next;
        } else {
            N = L;
            while (N->next != P) {
                N = N->next;
            }
            N->next = N->next->next;
        }
        free(P);
    }
    emptyV2DL(L);

    FILE *file = fopen("../outputs/exit16.txt", "w");
    for (i = 0; i < sizeRace; ++i) {
        for (int j = 0; j < sizeRace; ++j) {
            switch (race[i][j]) {
                case -2:
                    fprintf(file, "#####\t");
                    break;
                case -1:
                    fprintf(file, ".....\t");
                    break;
                default:
                    fprintf(file, "%d\t", race[i][j]);
                    break;
            }
        }
        fprintf(file, "\n");
    }
    fclose(file);

    int score =  1 + min(race[Ex+1][Ey], race[Ex][Ey-1]);
    printf("Shorter route: %d\n", score);

    pathsToO(sizeRace, race, Ex+1, Ey, score-1);
    pathsToO(sizeRace, race, Ex, Ey-1, score-1);

    FILE *file2 = fopen("../outputs/paths16.txt", "w");
    for (i = 0; i < sizeRace; ++i) {
        for (int j = 0; j < sizeRace; ++j) {
            switch (race[i][j]) {
                case -2:
                    fprintf(file, "#####\t");
                    break;
                case -1:
                    fprintf(file, ".....\t");
                    break;
                default:
                    fprintf(file, "%d\t", race[i][j]);
                    break;
            }
        }
        fprintf(file, "\n");
    }
    fclose(file2);

    int count = 0;
    for (i = 0; i < sizeRace; ++i) for (int j = 0; j < sizeRace; ++j) if (race[i][j] == -500) ++count;

    printf("O: %d\n", count);

    emptyV2DL(L);
    return 0;
}

void execute(int nInstr, const int instr[nInstr], char *outStr, size_t a, size_t b, size_t c) {
    size_t comboOp[8] = {0,1,2,3,a,b,c,NAN};
    int instrPtr = 0;
    while (instrPtr < nInstr) {
        switch (instr[instrPtr]) {
            case 0:
                comboOp[4] >>= comboOp[instr[instrPtr+1]];
                break;
            case 1:
                comboOp[5] ^= (size_t) instr[instrPtr+1];
                break;
            case 2:
                comboOp[5] = comboOp[instr[instrPtr+1]] % 8;
                break;
            case 3:
                if (comboOp[4]) {
                    instrPtr = instr[instrPtr + 1];
                    continue;
                }
            case 4:
                comboOp[5] ^= comboOp[6];
                break;
            case 5:
                printf("%zu,", comboOp[instr[instrPtr+1]] % 8);
                break;
            case 6:
                comboOp[5] = comboOp[4] >> comboOp[instr[instrPtr+1]];
                break;
            case 7:
                comboOp[6] = comboOp[4] >> comboOp[instr[instrPtr+1]];
                break;
        }
        instrPtr += 2;
    }
    printf("\n");
}
bool executeCheck(int nInstr, const int instr[nInstr], int nToCheck, const int toCheck[nToCheck], size_t a, size_t b, size_t c) {
    int ctOut = 0;
    size_t comboOp[8] = {0,1,2,3,a,b,c,-1};
    int instrPtr = 0;
    while (instrPtr < nInstr) {
        switch (instr[instrPtr]) {
            case 0:
                comboOp[4] >>= comboOp[instr[instrPtr+1]];
                break;
            case 1:
                comboOp[5] ^= (size_t) instr[instrPtr+1];
                break;
            case 2:
                comboOp[5] = comboOp[instr[instrPtr+1]] % 8;
                break;
            case 3:
                if (comboOp[4]) {
                    instrPtr = instr[instrPtr + 1];
                    continue;
                }
            case 4:
                comboOp[5] ^= comboOp[6];
                break;
            case 5:
                if (toCheck[ctOut] != comboOp[instr[instrPtr+1]] % 8) return false;
                ++ctOut;
                if (ctOut > nToCheck) return false;
                break;
            case 6:
                comboOp[5] = comboOp[4] >> comboOp[instr[instrPtr+1]];
                break;
            case 7:
                comboOp[6] = comboOp[4] >> comboOp[instr[instrPtr+1]];
                break;
        }
        instrPtr += 2;
    }
    return (ctOut == nToCheck);
}
int day17() {
    FILE *input = fopen("../inputs/day17.txt", "r");

    size_t a, b, c;
    char line[1024];
    fgets(line, 1024, input);
    sscanf(line, "Register A: %zu", &a);
    fgets(line, 1024, input);
    sscanf(line, "Register B: %zu", &b);
    fgets(line, 1024, input);
    sscanf(line, "Register C: %zu", &c);
    fgets(line, 1024, input);
    fgets(line, 1024, input);

    int nInstr = ((int) (strlen(line) - 8))/2;
    int instr[nInstr];
    for (int i = 0; i < nInstr; ++i) {
        instr[i] = line[9+2*i] - '0';
    }

    a = 0;
    for (int i = 1; i <= nInstr; ++i) {
        a *= 8;
        for (int j = 0; j < 8; ++j) {
            if (executeCheck(nInstr, instr, i, &instr[nInstr - i], a + j, b, c)) {
                a += j;
                break;
            }
        }
    }
    printf("%zu\n", a);

    a -= 10000;

    while (!executeCheck(nInstr, instr, nInstr, instr, a, b, c)) {
        ++a;
    }
    printf("A: %zu\n", a);
    //printf("\nA: %d\tB: %d\tC: %d\n", a, b, c);

    //a = INT_MAX;
    execute(nInstr, instr, NULL, a, b, c);

    fclose(input);
    return 0;
}

int day18() {
    FILE *input = fopen("../inputs/day18.txt", "r");
    char line[64];
    int sizeRAM = 71, RAM[sizeRAM][sizeRAM];
    for (int i = 0; i < sizeRAM; ++i) for (int j = 0; j < sizeRAM; ++j) RAM[i][j] = sizeRAM*sizeRAM;

    int x,y;
    for (int i = 0; i < 2882; ++i) {
        fgets(line, 64, input);
        sscanf(line, "%d,%d", &x, &y);
        RAM[x][y] = -1;
    }

    V2DList L = NULL;
    L = appendHeadV2DL(L, 0, 0);
    int mov[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    RAM[0][0] = 0;
    while (L != NULL) {
        V2DList P = minV2DL(sizeRAM, RAM, L);
        for (int i = 0; i < 4; ++i) {
            int newX = P->x + mov[i][0], newY = P->y + mov[i][1];
            if (newX > -1 && newX < sizeRAM && newY > -1 && newY < sizeRAM && RAM[newX][newY] != -1) {
                if (RAM[newX][newY] > RAM[P->x][P->y] + 1) {
                    L = appendHeadV2DL(L, newX, newY);
                    RAM[newX][newY] = RAM[P->x][P->y] + 1;
                }
            }
        }
        L = removeV2DL(L, P);
    }


    x = sizeRAM-1, y = sizeRAM-1;
    int cost = RAM[x][y];
    if (cost != sizeRAM*sizeRAM){
        while (x != 0 || y != 0) {
            RAM[x][y] = -2;
            --cost;
            if (RAM[x - 1][y] == cost) --x;
            else if (RAM[x + 1][y] == cost) ++x;
            else if (RAM[x][y - 1] == cost) --y;
            else if (RAM[x][y + 1] == cost) ++y;
        }
    }

    FILE *out = fopen("../outputs/path18.txt", "w");
    FILE *exa = fopen("../outputs/laby18.txt", "w");
    for (int i = 0; i < sizeRAM; ++i) {
        for (int j = 0; j < sizeRAM; ++j) {
            switch (RAM[i][j]) {
                case -2:
                    fprintf(out, "    ");
                    fprintf(exa, "    ");
                    break;
                case -1:
                    fprintf(out, "####");
                    fprintf(exa, "####");
                    break;
                case 71*71:
                    fprintf(out, "XXXX");
                    fprintf(exa, "    ");
                    break;
                default:
                    fprintf(out, "%d\t", RAM[i][j]);
                    fprintf(exa, "    ");
            }
        }
        fprintf(out, "\n");
        fprintf(exa, "\n");
    }

    fclose(input);
    fclose(out);
    fclose(exa);
    return 0;
}

int day20() {
    FILE *input = fopen("../inputs/day20.txt", "r");
    char line[1024];
    fgets(line, 1024, input);
    int sizeRace = strlen(line) - 1, raceTrack[sizeRace][sizeRace], Sx, Sy, Ex, Ey;
    for (int i = 0; i < sizeRace; ++i) {
        for (int j = 0; j < sizeRace; ++j) {
            raceTrack[i][j] = (line[j] == '#' ? -1 : 0);
            if (line[j] == 'S') {Sx = i; Sy = j;}
            if (line[j] == 'E') {Ex = i; Ey = j;}
        }
        fgets(line, 1024, input);
    }

    int dir4[8] = {1,0,-1,0,0,1,0,-1};
    int x = Sx, y = Sy;
    raceTrack[Sx][Sy] = 1;
    while (x != Ex || y != Ey) {
        for (int i = 0; i < 8; i += 2) if (raceTrack[x+dir4[i]][y+dir4[i+1]] == 0) {
                raceTrack[x+dir4[i]][y+dir4[i+1]] = raceTrack[x][y] + 1;
                x += dir4[i];
                y += dir4[i+1];
                break;
            }
    }

    int raceL = raceTrack[Ex][Ey], shortCuts[raceL], d, s = 20;
    for (int i = 0; i < raceL; ++i) shortCuts[i] = 0;
    while (x != Sx || y != Sy) {
        for (int i = -s; i <= s; ++i) for (int j = abs(i)-s; j <= s-abs(i); ++j) {
                if (x + i >= 0 && x + i < sizeRace && y + j >= 0 && y + j < sizeRace && raceTrack[x + i][y + j] != -1) {
                    d = raceTrack[x][y] - raceTrack[x + i][y + j] - abs(i) - abs(j);
                    if (d > 0) {
                        ++shortCuts[d];
                        //printf("S%d\tF%d,%d\tT%d,%d\tCh%d\n", d, x + i, y + j, x, y, abs(i)+abs(j));
                    }
                }
            }
        for (int i = 0; i < 8; i += 2) if (raceTrack[x+dir4[i]][y+dir4[i+1]] == raceTrack[x][y] - 1) {
                x += dir4[i];
                y += dir4[i+1];
                break;
            }
    }

    /*
    for (int i = 0; i < sizeRace; ++i) {
        for (int j = 0; j < sizeRace; ++j) {
            printf("%d\t", raceTrack[i][j]);
        }
        printf("\n");
    }
    for (int i = 0; i < raceL; ++i) if (shortCuts[i]) printf("S%d: %d\n", i, shortCuts[i]);*/

    int ct = 0;
    for (int i = 100; i < raceL; ++i) ct += shortCuts[i];
    printf("Ct: %d\n", ct);

    fclose(input);
    return 0;
}

void dirPad(const char *in, char *out) {
    int n = 0, x = 0, y = 2;
    for (int i = 0; in[i] != '\0'; ++i) {
        int dx = -x, dy = -y;
        switch (in[i]) {
            case '^':           dy+=1;  break;
            case 'v':   dx+=1;  dy+=1;  break;
            case '<':   dx+=1;          break;
            case '>':   dx+=1;  dy+=2;  break;
            case 'A':           dy+=2;  break;
        }
        bool hover = (x == 0 || x + dx == 0) && (y == 0 || y + dy == 0);

        if (dy > 0) for (int j = 0; j < dy; ++j && ++n) out[n] = '>';
        else if (!hover) for (int j = 0; j < -dy; ++j && ++n) out[n] = '<';

        if (dx > 0) for (int j = 0; j < dx; ++j && ++n) out[n] = 'v';
        else for (int j = 0; j < -dx; ++j && ++n) out[n] = '^';

        if (dy < 0 && hover) for (int j = 0; j < -dy; ++j && ++n) out[n] = '<';

        x += dx;
        y += dy;
        out[n] = 'A';
        ++n;
    }
    out[n] = '\0';
}
void priceNp1(size_t P[5][5]) {
    size_t pricesNp1[5][5];
    int dx, dy;
    for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) {
            dx = dy = 0;
            switch (i) {
                case 0:           dy-=1;  break; //^-
                case 1:   dx-=1;          break; //<-
                case 2:   dx-=1;  dy-=1;  break; //v-
                case 3:   dx-=1;  dy-=2;  break; //>-
                case 4:           dy-=2;  break; //A-
            }
            switch (j) {
                case 0:           dy+=1;  break; //-^
                case 1:   dx+=1;          break; //-<
                case 2:   dx+=1;  dy+=1;  break; //-v
                case 3:   dx+=1;  dy+=2;  break; //->
                case 4:           dy+=2;  break; //-A
            }

            int n = 0, out[20];
            bool hover = (i == 1 || j == 1) && dx;

            if (dy > 0) for (int t = 0; t < dy; ++t && ++n) out[n] = 3;
            else if (!hover) for (int t = 0; t < -dy; ++t && ++n) out[n] = 1;

            if (dx > 0) for (int t = 0; t < dx; ++t && ++n) out[n] = 2;
            else for (int t = 0; t < -dx; ++t && ++n) out[n] = 0;

            if (dy < 0 && hover) for (int t = 0; t < -dy; ++t && ++n) out[n] = 1;

            out[n] = 4;

            pricesNp1[i][j] = P[4][out[0]];
            for (int t = 0; t < n; ++t) {
                pricesNp1[i][j] += P[out[t]][out[t+1]];
            }
        }
    for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) P[i][j] = pricesNp1[i][j];
}
int day21() {
    FILE *input = fopen("../inputs/day21.txt", "r");
    char line[64];

    size_t price[5][5]; int nRobots = 25;
    for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) price[i][j] = 1;
    for (int i = 0; i < nRobots; ++i) {
        priceNp1(price);
        printf("R%d: %zu\n", i, price[0][1]);
    }
    printf("\n");

    int numPad[11][2] = {{3,1},{2,0},{2,1},{2,2},{1,0},
                         {1,1},{1,2},{0,0},{0,1},{0,2},
                         {3,2}};
    size_t ct = 0;
    while (fgets(line, 64, input)) {
        int instr[50];
        int n = 0, x = 3, y = 2;
        for (int i = 0; line[i] != '\n' && line[i] != '\0'; ++i) {
            int dx = numPad[line[i] == 'A' ? 10 : line[i] - '0'][0] - x;
            int dy = numPad[line[i] == 'A' ? 10 : line[i] - '0'][1] - y;
            bool hover = (x == 3 || x + dx == 3) && (y == 0 || y + dy == 0);

            if (dy > 0) for (int j = 0; j < dy; ++j && ++n) instr[n] = 3;
            else if (!hover) for (int j = 0; j < -dy; ++j && ++n) instr[n] = 1;

            if (dx < 0) for (int j = 0; j < -dx; ++j && ++n) instr[n] = 0;
            else for (int j = 0; j < dx; ++j && ++n) instr[n] = 2;

            if (dy < 0 && hover) for (int j = 0; j < -dy; ++j && ++n) instr[n] = 1;

            x += dx;
            y += dy;
            instr[n] = 4;
            ++n;
        }
        printf("%s", line);

        size_t p = price[4][instr[0]];
        for (int i = 0; i < n-1; ++i) {
            p += price[instr[i]][instr[i+1]];
        }

        int l = 0;
        sscanf(line,"%d", &l);
        printf("Complexity: %zu x %d\n\n", p, l);
        ct += p * l;
    }
    printf("Count: %zu\n", ct);
    fclose(input);
    return 0;
}

int day22() {
    FILE *input = fopen("../inputs/day22.txt", "r");
    char line[64];

    size_t ct = 0;
    while (fgets(line, 64, input)) {
        size_t n;
        sscanf(line, "%zu", &n);
        for (int i = 0; i < 2000; ++i) {
            n ^= n << 6;
            n &= 16777215;
            n ^= n >> 5;
            n &= 16777215;
            n ^= n << 11;
            n &= 16777215;
        }
        ct += n;
    }
    printf("Count: %zu", ct);
    return 0;
}

int day23() {
    FILE *input = fopen("../inputs/day23.txt", "r");
    char line[64];
    V2DList LAN[26][26];
    for (int i = 0; i < 26; ++i) for (int j = 0; j < 26; ++j) LAN[i][j] = NULL;

    while (fgets(line, 64, input)) {
        appendHeadV2DL(LAN[line[0] - 'a'][line[1] - 'a'], line[3] - 'a', line[4] - 'a');
        appendHeadV2DL(LAN[line[3] - 'a'][line[4] - 'a'], line[0] - 'a', line[1] - 'a');
    }

    for (int i = 0; i < 26; ++i) {
        V2DList L = LAN['t' - 'a'][i];
        while (L) {
            V2DList P = LAN[L->x][L->y];
            L = L->next;
        }
    }
}

int main() {
    time_t now = clock();
    day23();
    printf("Time (ms) : %zu\n", (clock() - now) * 1000 / CLOCKS_PER_SEC);
    return 0;
}
