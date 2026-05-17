#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_MAT_COUNT 26

typedef struct S_mat {
    char name[10];
    int row;
    int column;
    float arr[];
} Mat;

void clearBuffer() {
     int c;
     while ((c = getchar()) != '\n' && c != EOF) ;
}

void enterMat(Mat **mats) {
    printf("[Enter Matices]\n");
    int serial = -1;
    while(serial < 0 || serial > 25) {
        printf("Choose Matrix (0 - 25) : ");
        scanf("%d", &serial);
        clearBuffer();
    }
    
    char name[10];
    printf("Matrix name: ");
    scanf("%s", name);
    
    int row = -1, column = -1;
    while(row < 0 || column < 0) {
        printf("Enter Dimensions (e.x. 4x3): ");
        scanf("%dx%d", &row, &column);
        clearBuffer();
    }

    Mat* m = malloc(sizeof (Mat) + row*column * sizeof(float));
    m->row = row;
    m->column = column;
    strcpy(m->name, name);

    printf("Enter Data: \n");
    for(int i = 0; i < row * column; i++) {
        while( scanf("%f", &m->arr[i]) != 1) clearBuffer();
    }

    mats[serial] = m;
}

void printMat(Mat **mats) {
    printf("[Print Matices]\n");
    int serial = -1;

    int empty = 1;
    printf("Matices:\n");
    for(int i = 0; i < MAX_MAT_COUNT; i++) {
        if(mats[i]) {
            empty = 0;
            printf("%d. %s\n", i, mats[i]->name);
        }
    }

    if(empty) {
        printf("There are none.\n");
        return;
    }
    while(serial < 0 || serial > 25) {
        printf("Select Matrix (serial): ");
        scanf("%d", &serial);
        clearBuffer();
    }

    if(mats[serial]) {
        printf("%s:\n", mats[serial]->name);
        for (int i = 0; i < mats[serial]->row * mats[serial]->column; i++) {
            printf(((i + 1) % mats[serial]->column == 0) ? "%8.2f|\n"
                   : (i % mats[serial]->column == 0)     ? "|%-8.2f "
                   : "%-8.2f ",
                   mats[serial]->arr[i]);
        }
    } else {
        printf("No such entry.\n");
    }
}

void clean(Mat **mats) {
    for(int i = 0; i < MAX_MAT_COUNT; i++) {
        if(mats[i]) {
            free(mats[i]);
            mats[i] = NULL;
        }
    }
}

void menu() {
    printf("[Menu]\n");
    printf("Operations: \n");
    printf("0. Menu\n");
    printf("1. Enter Matrix\n");
    printf("2. Print Matrix\n");
    printf("3. Exit\n");
}

int main() {
    Mat *mats[MAX_MAT_COUNT] = {0};

    menu();
    
    int quit = 0;
    while(!quit) {
        int option = -1;
        while(option < 0 || option > 3) {
            printf("\nChoose Operation: ");
            scanf("%d", &option);
            clearBuffer();
        }
        
        switch(option) {
        case 0:
            puts(" ");
            menu();
            continue;
        case 1:
            puts(" ");
            enterMat(mats);
            continue;
        case 2:
            puts(" ");
            printMat(mats);
            continue;
        default:
            break;
        }
    }
    
    clean(mats);
    return 0;
}
