#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
# define size 9
typedef struct cell {
int value;
bool isfixed;
}Cell;

void initializeBoard(Cell (*ptr)[size]){
int arr[size][size]={
{5,3,0,0,7,0,0,0,0},
{6,0,0,1,9,5,0,0,0},
{0,9,8,0,0,0,0,6,0},
{8,0,0,0,6,0,0,0,3},
{4,0,0,8,0,3,0,0,1},
{7,0,0,0,2,0,0,0,6},
{0,6,0,0,0,0,2,8,0},
{0,0,0,4,1,9,0,0,5},
{0,0,0,0,8,0,0,7,9}
};

for(int i=0;i<size;i++){
for(int j=0;j<size;j++){
ptr[i][j].value=arr[i][j];
if (arr[i][j]!=0){
    ptr[i][j].isfixed=true;

}else{
  ptr[i][j].isfixed=false;
}
}
}











}

void displayBoard(Cell (*ptr)[size]){
printf("\n    ");


for(int i=1;i<=size;i++){
    printf("%d ", i);
        if(i%3==0){
            printf("  ");
            }

    }
printf("\n");
for(int i=0;i<size;i++){
        if(i%3==0){
            printf("   --------------------------\n");
            }
            printf("%d | ",i+1);
    for(int j=0;j<size;j++){
            if(j%3==0&&j!=0){
                printf("| ");
            }
            if(ptr[i][j].value==0){
                printf(". ");
            }else{
                printf("%d ", ptr[i][j].value);
                }


        }
        printf("|\n");


                }
                printf("   --------------------------\n\n");


}

bool IsMoveValid(Cell (*ptr)[size], int row, int column, int number){
for(int i=0;i<size;i++){
    if(ptr[row][i].value==number || ptr[i][column].value==number){
    return false;
    }
}
int startRow=row-row%3, startColumn=column-column%3;
for(int i=0;i<3;i++){
    for(int j=0;j<3;j++){
    if(ptr[startRow+i][startColumn+j].value==number){
    return false;
    }
    }
}


return true;

}

void playerMove(Cell(*ptr)[size]){
int row, column, number;
printf("enter row, column, number");
if(scanf("%d %d %d", &row,&column,&number)!=3){
printf("invalid input");
return;
}
row--,column--;
if (row<0||row>=size||column<0||column>=size||number<1||number>9){
printf("invalid values\n");
return;
}
if(ptr[row][column].isfixed){
printf("this cell is a clue cell and cant be changed");
return;
}
if(!IsMoveValid(ptr, row, column, number)){
  printf("invalid move");
  return;
}
ptr[row][column].value=number;
}
bool isGamecompleted(Cell(*ptr)[size]){
for(int i=0;i<size;i++){
for(int j=0;j<size;j++){
if(ptr[i][j].value==0 || !IsMoveValid(ptr, i,j, ptr[i][j].value) ){
    return false;
}
}
}
return true;

}

int main()
{
  Cell board[size][size];
  initializeBoard(board);

    while (!isGamecompleted(board)){
    displayBoard(board);
    playerMove(board);
    }

    return 0 ;
}
