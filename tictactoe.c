#include <stdio.h>

void initialise(int size, char array[2 * size - 1][2 * size - 1]){
    int x = 2 * size - 1;
    char (*ptr)[x] = array;
    for(int i = 0; i < x; i++){
        for(int j = 0; j < x; j++){
            if(i % 2 != 0){
                (*(ptr + i))[j] = '-';
            }else{
                if(j % 2 != 0){
                (*(ptr + i))[j] = '|';
                }else{
                    (*(ptr + i))[j] = ' ';
                }
            }
        }
    }
}
void displayGame(int size, char array[2 * size - 1][2 * size - 1]){
    int x = 2 * size - 1;
    char (*ptr)[x] = array;
    for(int i = 0; i < x; i++){
        for(int j = 0; j < x; j++){
            printf("%c", (*(ptr + i))[j]);
        }
        printf("\n");
    }
}
void addTurn(int size, char array[2 * size - 1][2 * size - 1], char symbol, int addRow, int addCol){
    array[addRow][addCol] = symbol;
}
int validate(int size, char array[2 * size - 1][2 * size - 1], int addRow, int addCol, char symbol){
    int count;
    int x = 2 * size - 1;
    count = 0;
    for(int i = 0; i < x; i += 2){
        if(array[addRow][i] == symbol){
            count++;
            if (count >= size){
                return 1;
            }
        }else{
            count = 0;
        }
    }
    count = 0;
    for(int i = 0; i < x; i+= 2){
        if(array[i][addCol] == symbol){
            count++;
            if (count >= size){
                return 1;
            }
        }else{
            count = 0;
        }
    }
    int r = addRow, c = addCol;
    while(r > 0 && c > 0){
        r -= 2;
        c -= 2;
    }
    count = 0;
    while(r < x && c < x){
        if (array[r][c] == symbol){
            count++;
            if (count >= size){
                return 1;
            }
        }else{
            count = 0;
        }
        r += 2;
        c += 2;
    }
    r = addRow;
    c = addCol;
    while(r > 0 && c < x - 1){
        r -= 2;
        c += 2;
    }
    count = 0;
    while(r < x && c >= 0){
        if(array[r][c] == symbol){
            count++;
            if(count >= size){
                return 1;
            }
        }else{
            count = 0;
        }
        r += 2;
        c -= 2;
    }
    return 0;
}
int main(){
    int size, placed, end = 0, won = 0, addRow, addCol, added = 0, draw = 0;
    printf("Welcome to the Tic Tac Toe Game !\n");
    printf("\n");
    printf("Enter the size of board you want: ");
    scanf("%d", &size);
    char arr[2 * size - 1][2 * size - 1];
    initialise(size, arr);
    printf("\n");
    printf("Player 1 is \"x\" and Player 2 is \"o\"\n");
    printf("\n");
    while(!end){
        displayGame(size, arr);
        printf("\n");
        placed = 0;
        while(placed == 0){
            printf("Enter your cordinates Player 1: ");
            scanf("%d%d", &addRow, &addCol);
            printf("\n");
            addRow = (addRow - 1) * 2;
            addCol = (addCol - 1) * 2;
            if(addRow >= 0 && addRow < 2*size-1 && addCol >= 0 && addCol < 2*size-1 && arr[addRow][addCol] == ' '){
                addTurn(size, arr, 'x', addRow, addCol);
                added++;
                placed = 1;
            }else{
                printf("Invalid move\n");
            }
        }
        end = validate(size, arr, addRow, addCol, 'x');
        if(end){
            won = 1;
            break;
        }
        if(added == size*size && !end){
            displayGame(size, arr);
            printf("The game is a draw!\n");
            draw = 1;
            break;
        }
        displayGame(size, arr);
        placed = 0;
        printf("\n");
        while(placed == 0){
            printf("Enter your cordinates Player 2: ");
            scanf("%d%d", &addRow, &addCol);
            printf("\n");
            addRow = (addRow - 1) * 2;
            addCol = (addCol - 1) * 2;
            if(addRow >= 0 && addRow < 2*size-1 && addCol >= 0 && addCol < 2*size-1 && arr[addRow][addCol] == ' '){
                addTurn(size, arr, 'o', addRow, addCol);
                added++;
                placed = 1;
            }else{
                printf("Invalid move\n");
            }
        }
        end = validate(size, arr, addRow, addCol, 'o');
        if(end){
            won = 2;
            break;
        }
        if((added == size*size) && !end){ 
            displayGame(size, arr);
            printf("The game is a draw!\n");
            draw = 1;
            break;
        }
    }
    if(!draw){
        displayGame(size, arr);
        printf("Player %d has won the game !", won);
    }
}