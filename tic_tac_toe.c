#include <stdio.h>

char board[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};

void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void printBoard() {
    printf("\n");
    printf(" %c | %c | %c \n", board[0], board[1], board[2]);
    printf("---|---|---\n");
    printf(" %c | %c | %c \n", board[3], board[4], board[5]);
    printf("---|---|---\n");
    printf(" %c | %c | %c \n\n", board[6], board[7], board[8]);
}

// Returns +10 if AI ('O') wins, -10 if Human ('X') wins, 0 otherwise
int evaluate() {
    int wins[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // Rows
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // Columns
        {0, 4, 8}, {2, 4, 6}             // Diagonals
    };

    for (int i = 0; i < 8; i++) {
        if (board[wins[i][0]] == board[wins[i][1]] &&
            board[wins[i][1]] == board[wins[i][2]]) {
            if (board[wins[i][0]] == 'O') return 10;
            if (board[wins[i][0]] == 'X') return -10;
        }
    }
    return 0;
}

int isMovesLeft() {
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') return 1;
    }
    return 0;
}

int minimax(int depth, int isAI) {
    int score = evaluate();

    if (score == 10) return score - depth;   // Prefer faster AI wins
    if (score == -10) return score + depth;  // Prefer slower losses
    if (!isMovesLeft()) return 0;            // Draw

    if (isAI) {
        int best = -1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                char backup = board[i];
                board[i] = 'O';
                int val = minimax(depth + 1, 0);
                if (val > best) best = val;
                board[i] = backup;
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                char backup = board[i];
                board[i] = 'X';
                int val = minimax(depth + 1, 1);
                if (val < best) best = val;
                board[i] = backup;
            }
        }
        return best;
    }
}

int findBestMove() {
    int bestVal = -1000;
    int bestMove = -1;

    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            char backup = board[i];
            board[i] = 'O';
            int moveVal = minimax(0, 0);
            board[i] = backup;

            if (moveVal > bestVal) {
                bestMove = i;
                bestVal = moveVal;
            }
        }
    }
    return bestMove;
}

int main() {
    int mode = 0, choice, moves = 0;
    char player = 'X';

    printf("Choose game mode:\n");
    printf("1. Human vs Human\n");
    printf("2. Human (X) vs AI (O)\n");

    while (mode != 1 && mode != 2) {
        printf("Enter 1 or 2: ");
        if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
            clearInput();
            printf("Invalid choice. Please enter 1 or 2.\n");
        }
    }

    while (1) {
        printBoard();

        if (mode == 2 && player == 'O') {
            int aiMove = findBestMove();
            board[aiMove] = 'O';
            printf("AI chose position %d.\n", aiMove + 1);
        } else {
            printf("Player %c, enter a position (1-9): ", player);
            if (scanf("%d", &choice) != 1) {
                clearInput();
                printf("Invalid input. Enter a number from 1 to 9.\n");
                continue;
            }

            if (choice < 1 || choice > 9 || board[choice - 1] == 'X' || board[choice - 1] == 'O') {
                printf("Invalid move. Try again.\n");
                continue;
            }
            board[choice - 1] = player;
        }

        moves++;

        if (evaluate() != 0) {
            printBoard();
            if (mode == 2 && player == 'O') {
                printf("AI wins!\n");
            } else {
                printf("Player %c wins!\n", player);
            }
            break;
        }

        if (moves == 9) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }

        player = (player == 'X') ? 'O' : 'X';
    }

    return 0;
}