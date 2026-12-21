#include <stdio.h>
#include <stdlib.h>

FILE* fptr;
int i = 32, j;
char data[2];
int dataSet[256] = {0};
int count = 0;

struct Node{
    int frequency;
    char character;
    struct Node *right;
    struct Node *left ;
};

struct Node *root = NULL;

void sort(int arr[2][count]){
    for(i = 0; i < count - 1; i++){
        for(j = 0; j < count - i - 1; j++){
            if(arr[1][j+1] > arr[1][j]){
                int temp = arr[1][j]; arr[1][j] = arr[1][j+1]; arr[1][j+1] = temp; 
                    temp = arr[0][j]; arr[0][j] = arr[0][j+1]; arr[0][j+1] = temp; 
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
        for(i = 32; i < 256; i++){
            if((int)*data == i){
                dataSet[i]++;
            }
        }
    }
    printf("\n");
    for(i = 32; i < 256; i++){
        if(dataSet[i]){
            count++;
        }
    }
    int arr[2][count], j = 0;
    for(i = 32; i < 256; i++){
        if(dataSet[i]){
            arr[0][j] = i;
            arr[1][j] = dataSet[i];
            j++;
        }
    }

    sort(arr);
    
    
    count--;
    
    
    
    struct Node *leftChild = (struct Node*)malloc(sizeof(struct Node));
    leftChild->frequency = arr[1][count];
    leftChild->character = arr[0][count];
    leftChild->left = NULL; leftChild->right = NULL;
    struct Node *rightChild = (struct Node*)malloc(sizeof(struct Node));
    rightChild->frequency = arr[1][count-1];
    rightChild->character = arr[0][count-1];
    rightChild->left = NULL; leftChild->right = NULL;
    
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->frequency = leftChild->frequency + rightChild->frequency;
    newNode->left = leftChild; newNode->right = rightChild;
    root = newNode;
    

    count = count - 2;
    arr[0][count] = 0; arr[1][count] = root->frequency;
    for(i = 0; i <= count; i++){
        printf("%c: %d\n", arr[0][i], arr[1][i]);
    }
    printf("        %c: %d\n", arr[0][count], arr[1][count]);
    sort(arr);

    
    return 0;
}