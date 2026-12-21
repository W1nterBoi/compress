#include <stdio.h>
#include <stdlib.h>

FILE* fptr;
int i = 32;
char data[2];
int dataSet[256] = {0};
int count = 0;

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

    for(i = 0; i < count - 1; i++){
        for(j = 0; j < count - i - 1; j++){
            if(arr[1][j] > arr[1][j+1]){
                int temp = arr[1][j+1]; arr[1][j+1] = arr[1][j]; arr[1][j] = temp; 
                    temp = arr[0][j+1]; arr[0][j+1] = arr[0][j]; arr[0][j] = temp; 
            }
        }
    }

    for(i = 0; i < count; i++){
        printf("%c: %d\n", arr[0][i], arr[1][i]);
    }
    

    return 0;
}