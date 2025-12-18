#include <stdio.h> // for input/output functions

// define a structure to represent a player
typedef struct{
    char name[20];     // player's name
    char symbol;       // 'X' or 'O'
    int isAI;          // 1 if AI, 0 if Human
} Player;

char board[6][7];   
   // game board with 6 rows and 7 columns
FILE *gamePointer;     // file pointer for writing results

// initialize the board by filling all cells with space character
void intiBoard(int rows,int cols){
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            board[i][j]=' ';
        }
    }
}

// display the board to the console
void printBoard(int rows, int cols){
    printf("\n");
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            printf("| %c ", board[i][j]);
        }
        printf("|\n");
    }
    for(int j=0; j<cols; j++){
        printf("  %d ", j); // Column numbers
    }
    printf("\n\n");
}

// check if a move is valid (within bounds and column not full)
int isValidMove(int col,int cols){
    if(col<0 || col>=cols){
        return 0;
    }
    if(board[0][col]!=' '){
        return 0;
    }
    return 1;
}

// place a player's symbol in the chosen column
int makeMove(Player player,int col,int rows,int cols){
    if(!isValidMove(col,cols)){
        return 0;
    }
    for(int i=rows-1;i>=0;i--){ // Start from bottom row
        if(board[i][col]==' '){
            board[i][col]=player.symbol;
            return 1;
        }
    }
    return 0;
}

//remove the topmost disc from the given column
int undoMove(int col,int rows){
    for(int i=0;i<rows;i++){
        if(board[i][col]!=' '){
            board[i][col]=' ';
            return 1;
        }
    }
    return 0;
}

// check if a player has won the game
int checkWin(char symbol,int rows,int cols){
    // horizontal check
    for(int r=0;r<rows;r++){
        for(int c=0;c<cols-3;c++){
            if(board[r][c]==symbol && board[r][c+1]==symbol && board[r][c+2]==symbol && board[r][c+3]==symbol ){
                return 1;
            }
        }
    }

    // vertical check
    for(int r=0;r<rows-3;r++){
        for(int c=0;c<cols;c++){
            if(board[r][c]==symbol && board[r+1][c]==symbol && board[r+2][c]==symbol && board[r+3][c]==symbol ){
                return 1;
            } 
        }
    }

    // diagonal (top-left to bottom-right)
    for(int r=0;r<rows-3;r++){
        for(int c=0;c<cols-3;c++){
            if(board[r][c]==symbol && board[r+1][c+1]==symbol && board[r+2][c+2]==symbol && board[r+3][c+3]==symbol ){
                return 1;
            } 
        }
    }

    // diagonal (bottom-left to top-right)
    for(int r=3;r<rows;r++){
        for(int c=0;c<cols-3;c++){
            if(board[r][c]==symbol && board[r-1][c+1]==symbol && board[r-2][c+2]==symbol && board[r-3][c+3]==symbol ){
                return 1;
            } 
        }
    }

    return 0;
}

// check if the board is completely filled
int isBoardFull(int cols){
    for(int c = 0;c < cols; c++){
        if(isValidMove(c,cols)){
            return 0;
        }
    }
    return 1;
}

// AI chooses the best move based on simple rule-based logic
int getRoleMove(char aisymbol, char opponentsymbol, int rows, int cols) {
    // try to win
    for (int c = 0; c < cols; c++) {
        if (!isValidMove(c, cols)) 
         continue;

        makeMove((Player){"", aisymbol, 1}, c, rows, cols);
        if (checkWin(aisymbol, rows, cols)) {
            undoMove(c, rows);
            return c;
        }
        undoMove(c, rows);
    }

    // try to block opponent's win
    for (int c = 0; c < cols; c++) {
        if (!isValidMove(c, cols)) 
        continue;

        makeMove((Player){"", opponentsymbol, 0}, c, rows, cols);
        if (checkWin(opponentsymbol, rows, cols)) {
            undoMove(c, rows);
            return c;
        }
        undoMove(c, rows);
    }

    // try to pick a safe move (not leading to immediate loss)
    for (int priority = 0; priority <= cols / 2; priority++) {
        int candidates[2] = {cols / 2 - priority, cols / 2 + priority};
        for (int i = 0; i < 2; i++) {
            int c = candidates[i];
            if (c < 0 || c >= cols || !isValidMove(c, cols)) {
            continue;
            }

            // Simulate move
            makeMove((Player){"", aisymbol, 1}, c, rows, cols);

            int danger = 0;
            // Check if opponent can win after this move
            for (int oc = 0; oc < cols; oc++) {
                if (!isValidMove(oc, cols)) 
                continue;

                makeMove((Player){"", opponentsymbol, 0}, oc, rows, cols);
                if (checkWin(opponentsymbol, rows, cols)) {
                    danger = 1;
                }
                undoMove(oc, rows);
                if (danger){ 
                  break;
                }
            }

            undoMove(c, rows);

            if (!danger) {
            return c;
            }
        }
    }

    // As a last resort, return any valid move
    for (int c = 0; c < cols; c++) {
        if (isValidMove(c, cols)) 
        return c;
    }

   
}


// Main game logic
int main(){
    Player AI={"AI_Player",'X',1};     // Define AI player
    Player Human={"Human",'O',0}; 
     gamePointer=fopen("Result", "a");  // Open file to save game result
    if(gamePointer == NULL){
        printf("error open results .\n");
    }     

    intiBoard(6,7);                    // Initialize the board
    printBoard(6,7); 
                    // Print initial empty board

    Player current=AI;                 // AI starts first

    while(1){
        int col;
        if(current.isAI==1){          // If it's AI's turn
            col=getRoleMove(AI.symbol,Human.symbol,6,7);
        }
        else{                         // If it's human's turn
            printf("your move (0-%d); ",6);
            scanf("%d",&col);
        }

        if(!makeMove(current,col,6,7)){  // Try to make the move
            printf("invalid input \ntry again");
            continue;
        }

        printBoard(6,7);                 // Show updated board

        if(checkWin(current.symbol,6,7)){  // Check for win
            printf("%s wins!\n",current.name);
            fprintf(gamePointer,"%s Wins!\n",current.name);
           
            
            break;
        }

        if(isBoardFull(7)){               // Check for draw
            printf("it is draw \n");
            fprintf(gamePointer,"it is a draw \n");
            
            break;
        }

        if(current.isAI==1){              // Switch turn
            current=Human;
        }
        else{
            current=AI;
        }
    }

     fclose(gamePointer);               // Close result file
    return 0;
}
