
#include <stdio.h>
#include <stdlib.h>

int board[4][4] = {0};

// Function to display the game board
void displayBoard() {

    system("cls");

    printf("\n");
    printf("          TIC - TAC - TOE\n");
    printf("       Player 1: X   Player 2: O\n\n");

    for(int i = 0; i < 4; i++) {

        printf("       ");

        for(int j = 0; j < 4; j++) {

            if(board[i][j] == 0)
                printf("    ");

            else if(board[i][j] == 1)
                printf("  X ");

            else
                printf("  O ");

            if(j < 3)
                printf("|");
        }

        printf("\n");

        if(i < 3)
            printf("       ----+----+----+----\n");
    }

    printf("\n");
}


// Function to check winner
int checkWin() {

    for(int i = 0; i < 4; i++) {

        int row = 1, col = 1;

        for(int j = 1; j < 4; j++) {

            if(board[i][j] != board[i][0])
                row = 0;

            if(board[j][i] != board[0][i])
                col = 0;
        }

        if(row && board[i][0] != 0)
            return board[i][0];

        if(col && board[0][i] != 0)
            return board[0][i];
    }

    // Check diagonals
    int d1 = 1, d2 = 1;

    for(int i = 1; i < 4; i++) {

        if(board[i][i] != board[0][0])
            d1 = 0;

        if(board[i][3-i] != board[0][3])
            d2 = 0;
    }

    if(d1 && board[0][0] != 0)
        return board[0][0];

    if(d2 && board[0][3] != 0)
        return board[0][3];

    return 0;
}


// Main function
int main() {

    system("color 0A");

    int choice;
    int player = 1;
    int turn = 0;
    int winner;
    int ch;

    printf("\n================================\n");
    printf("       WELCOME TO THE GAME\n");
    printf("================================\n");

    while(turn < 16) {

        displayBoard();

        printf("Player %d's turn (%c)\n",
               player, (player == 1) ? 'X' : 'O');

        printf("Enter position (1-16): ");

        // Check if input is a valid number
        if(scanf("%d", &choice) != 1) {

            printf("\n================================\n");
            printf("       INVALID INPUT!\n");
            printf("       GAME OVER!\n");
            printf("================================\n");

            while((ch = getchar()) != '\n' && ch != EOF);

            return 0;
        }

        // Check valid position
        if(choice < 1 || choice > 16) {

            printf("\n================================\n");
            printf("       INVALID CHOICE!\n");
            printf("       GAME OVER!\n");
            printf("================================\n");

            return 0;
        }

        // Convert position into row and column
        int r = (choice - 1) / 4;
        int c = (choice - 1) % 4;

        // Check if position is occupied
        if(board[r][c] != 0) {

            printf("\n================================\n");
            printf("       POSITION ALREADY TAKEN!\n");
            printf("       TRY AGAIN!\n");
            printf("================================\n");

            continue;
        }

        // Place player's mark
        board[r][c] = player;

        turn++;

        // Check winner
        winner = checkWin();

        if(winner != 0) {

            displayBoard();

            printf("================================\n");
            printf("          PLAYER %d WINS!\n", winner);
            printf("================================\n");

            return 0;
        }

        // Switch players
        player = (player == 1) ? 2 : 1;
    }

    // If all positions are filled
    displayBoard();

    printf("================================\n");
    printf("            GAME DRAW!\n");
    printf("================================\n");

    return 0;
}
