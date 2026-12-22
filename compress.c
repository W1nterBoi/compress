#include <stdio.h>
#include <stdlib.h>
#define MAX 256

FILE* fptr;
int i = 32, j;
char data[2];
int dataSet[MAX] = {0};
struct Node{
    int frequency;
    char character;
    struct Node *right;
    struct Node *left ;
};

struct Node *root = NULL;

void sortNodes(struct Node* nodes, int count){
    for(i = 0; i < count-1; i++){
        for(j = 0; j < count-i-1; j++){
            if(nodes[j+1].frequency > nodes[j].frequency){
                int temp = nodes[j].frequency; nodes[j].frequency = nodes[j+1].frequency; nodes[j+1].frequency = temp;
                    temp = nodes[j].character; nodes[j].character = nodes[j+1].character; nodes[j+1].character = temp;
            }
        }
    }
}

int main(){

    fptr = fopen("C:/bonk/werk it/compress/hobbit.txt", "rb");

    if (fptr == NULL) {
        printf("The file is not opened.");
    }

    
    while (fgets(data, 2, fptr) != NULL){
        //printf("%s", data);
        for(i = 32; i < MAX; i++){
            if((int)*data == i){
                dataSet[i]++;
            }
        }
    }
    
    struct Node *nodes = (struct Node*)malloc(256*sizeof(struct Node));

    int count = 0;

    for(i = 32; i < MAX; i++){
        if(dataSet[i]){
            nodes[count].character = i;
            nodes[count].frequency = dataSet[i];
            count++;
        }
    }

    sortNodes(nodes, count);

    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->character = 0; newNode->frequency = nodes[count-1].frequency + nodes[count-2].frequency;
    newNode->left = &nodes[count-1]; newNode->right = &nodes[count-2];

    nodes[count+1] = nodes[count-2];

    nodes[count-2] = *newNode; 
    count=count-1;

    sortNodes(nodes, count);

    int ik = 0;
    while(ik != 60){
        newNode->character = 0; newNode->frequency = nodes[count-1].frequency + nodes[count-2].frequency;
        newNode->left = &nodes[count-1]; newNode->right = &nodes[count-2];

        nodes[count+1] = nodes[count-2];

        nodes[count-2] = *newNode; 
        count=count-1;

        sortNodes(nodes, count);
        ik++;
    }

    for(i = 0; i < count; i++){
        printf("%c: %d\n", nodes[i].character, nodes[i].frequency);
    }

    fclose(fptr);

    return 0;
}