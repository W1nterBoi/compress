#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 256

FILE* fptr;
int i = 32, j;
char data[2];
int dataSet[MAX] = {0};
struct Node{
    int frequency;
    char character;
    int weight;
    int huffmanCode;
    struct Node *right;
    struct Node *left ;
};

struct Node *root = NULL;

void sortNodes(struct Node** nodes, int count){
    for(i = 0; i < count-1; i++){
        for(j = 0; j < count-i-1; j++){
            if(nodes[j+1]->frequency > nodes[j]->frequency){
                struct Node *temp = nodes[j];
                nodes[j] = nodes[j+1];
                nodes[j+1] = temp;
            }
        }
    }
}

void dfs(struct Node *root){
    if (root == NULL) return;

        struct Node* stack[256];
        int top = -1;

        stack[++top] = root;

        while (top >= 0) {
            struct Node* temp = stack[top--];
            if (temp->right != NULL) stack[++top] = temp->right;
            if (temp->left != NULL)  stack[++top] = temp->left;

            if(temp->left == NULL && temp->right == NULL){
                for(i = top; i >= 0; i--){
                    printf("%d", stack[i]->weight);
                }
                printf("\n");
            }
        }
        printf("\n");   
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
    
    struct Node **nodes = (struct Node**)malloc(MAX*sizeof(struct Node*));

    int count = 0;

    for(i = 32; i < MAX; i++){
        if(dataSet[i]){
            nodes[count] = (struct Node*)malloc(sizeof(struct Node));
            nodes[count]->character = i;
            nodes[count]->frequency = dataSet[i];
            nodes[count]->weight = 0;
            nodes[count]->left = NULL;
            nodes[count]->right = NULL;
            count++;
        }
    }
    
    sortNodes(nodes, count);
    
//    for(i = 0; i < count; i++) printf("%c: %d\n", nodes[i]->character, nodes[i]->frequency);

    while(count > 1){
        struct Node *leftchild = nodes[count-1];
        struct Node *rightchild = nodes[count-2];
        struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));

        newNode->character = 0;
        newNode->frequency = leftchild->frequency + rightchild->frequency;
        newNode->left = leftchild;
        leftchild->weight = 0;
        newNode->right = rightchild;
        rightchild->weight = 1;

        nodes[count-2] = newNode;
        count--;
        sortNodes(nodes, count);
    }

    root = nodes[0];

    fclose(fptr);

    return 0;
}