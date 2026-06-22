#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 9
#define MAX_INPUT 20
typedef struct {
    int value;
    int isFixed;
} Cell;
void initializeBoard(Cell board[SIZE][SIZE]);
void displayBoard(Cell board[SIZE][SIZE]);
int isMoveValid(Cell board[SIZE][SIZE], int row, int col, int num);
int isBoardFull(Cell board[SIZE][SIZE]);
int isBoardCorrect(Cell board[SIZE][SIZE]);
void getPlayerMove(Cell board[SIZE][SIZE]);
void getHint(Cell board[SIZE][SIZE], int row, int col);
void saveGame(Cell board[SIZE][SIZE]);
int loadGame(Cell board[SIZE][SIZE]);
int readInt(const char *prompt, int min, int max);
int main() {
    Cell board[SIZE][SIZE];
    int choice;
    initializeBoard(board);
    printf("=== SUDOKU GAME ===\n");
    while (1) {
        displayBoard(board);
        printf("\n1. Enter Move\n");
        printf("2. Hint\n");
        printf("3. Save Game\n");
        printf("4. Load Game\n");
        printf("5. Exit\n");
        choice = readInt("Choose: ", 1, 5);
        if (choice == 1) {
            getPlayerMove(board);
            if (isBoardFull(board)) {
                if (isBoardCorrect(board)) {
                    displayBoard(board);
                    printf("\n YOU WIN!\n");
                    break;
                } else {
                    printf("Board is full but incorrect! Keep trying.\n");
                }
            }
        }
        else if (choice == 2) {
            int r = readInt("Row (1-9): ", 1, 9);
            int c = readInt("Col (1-9): ", 1, 9);
            getHint(board, r - 1, c - 1);
        }
        else if (choice == 3) {
            saveGame(board);
        }
        else if (choice == 4) {
            if (loadGame(board))
                printf("Game loaded successfully!\n");
            else
                printf("No save file found!\n");
        }
        else {
            printf("Goodbye!\n");
            break;
        }
    }
    return 0;
}
// Initialize board
void initializeBoard(Cell board[SIZE][SIZE]) {
    int temp[SIZE][SIZE] = {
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
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].value = temp[i][j];
            board[i][j].isFixed = (temp[i][j] != 0);
        }
    }
}
// Display board
void displayBoard(Cell board[SIZE][SIZE]) {
    printf("\n    1 2 3   4 5 6   7 8 9\n");
    for (int i = 0; i < SIZE; i++) {
        if (i % 3 == 0)
            printf("  +-------+-------+-------+\n");
        printf("%d | ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j].value == 0)
                printf(". ");
            else
                printf("%d ", board[i][j].value);
            if ((j + 1) % 3 == 0)
                printf("| ");
        }
        printf("\n");
    }
    printf("  +-------+-------+-------+\n");
}
// Player move — FIXED: clears old value before validation
void getPlayerMove(Cell board[SIZE][SIZE]) {
    int row = readInt("Row (1-9): ", 1, 9) - 1;
    int col = readInt("Col (1-9): ", 1, 9) - 1;
    int num = readInt("Number (1-9): ", 1, 9);
    if (board[row][col].isFixed) {
        printf("Cannot change original clue!\n");
        return;
    }
    int oldValue = board[row][col].value;
    board[row][col].value = 0;
    if (isMoveValid(board, row, col, num)) {
        board[row][col].value = num;
        printf("Move placed!\n");
    } else {
        board[row][col].value = oldValue;
        printf("Invalid move!\n");
    }
}
// Validation
int isMoveValid(Cell board[SIZE][SIZE], int row, int col, int num) {
    for (int j = 0; j < SIZE; j++)
        if (board[row][j].value == num)
            return 0;
    for (int i = 0; i < SIZE; i++)
        if (board[i][col].value == num)
            return 0;
    int r0 = row - row % 3;
    int c0 = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[r0 + i][c0 + j].value == num)
                return 0;
    return 1;
}
// Win check (full)
int isBoardFull(Cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j].value == 0)
                return 0;
    return 1;
}
// Full correctness check
int isBoardCorrect(Cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int num = board[i][j].value;
            if (num == 0)
                return 0;
            board[i][j].value = 0;
            if (!isMoveValid(board, i, j, num)) {
                board[i][j].value = num;
                return 0;
            }
            board[i][j].value = num;
        }
    }
    return 1;
}
// Hint — FIXED: clears current value before checking
void getHint(Cell board[SIZE][SIZE], int row, int col) {
    int oldValue = board[row][col].value;
    board[row][col].value = 0;
    printf("Possible numbers: ");
    for (int n = 1; n <= 9; n++)
        if (isMoveValid(board, row, col, n))
            printf("%d ", n);
    printf("\n");
    board[row][col].value = oldValue;
}
// Save
void saveGame(Cell board[SIZE][SIZE]) {
    FILE *f = fopen("sudoku.txt", "w");
    if (!f) {
        printf("Save failed!\n");
        return;
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            fprintf(f, "%d %d ",
                board[i][j].value,
                board[i][j].isFixed);
        }
        fprintf(f, "\n");
    }
    fclose(f);
    printf("Game saved!\n");
}
// Load
int loadGame(Cell board[SIZE][SIZE]) {
    FILE *f = fopen("sudoku.txt", "r");
    if (!f) return 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            fscanf(f, "%d %d",
                &board[i][j].value,
                &board[i][j].isFixed);
        }
    }
    fclose(f);
    return 1;
}
// Safe input
int readInt(const char *prompt, int min, int max) {
    char buffer[MAX_INPUT];
    int value;
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin)) {
            if (sscanf(buffer, "%d", &value) == 1 &&
                value >= min && value <= max)
                return value;
            printf("Invalid input!\n");
        }}}