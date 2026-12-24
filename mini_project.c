#include <stdio.h>

#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int checkWinner(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
void playGame();

void initializeBoard(char board[SIZE][SIZE])
{
    int i, j;

    for(i = 0; i < SIZE; i++)
    {
        for(j = 0; j < SIZE; j++)
        {
            board[i][j] = ' ';
        }
    }
}

void displayBoard(char board[SIZE][SIZE])
{
    int i, j;

    printf("\n");

    for(i = 0; i < SIZE; i++)
    {
        for(j = 0; j < SIZE; j++)
        {
            printf(" %c ", board[i][j]);

            if(j < SIZE - 1)
                printf("|");
        }

        printf("\n");

        if(i < SIZE - 1)
            printf("---+---+---\n");
    }

    printf("\n");
}

int checkWinner(char board[SIZE][SIZE])
{
    int i;

    for(i = 0; i < SIZE; i++)
    {
        if(board[i][0] != ' ' &&
           board[i][0] == board[i][1] &&
           board[i][1] == board[i][2])
            return 1;

        if(board[0][i] != ' ' &&
           board[0][i] == board[1][i] &&
           board[1][i] == board[2][i])
            return 1;
    }

    if(board[0][0] != ' ' &&
       board[0][0] == board[1][1] &&
       board[1][1] == board[2][2])
        return 1;

    if(board[0][2] != ' ' &&
       board[0][2] == board[1][1] &&
       board[1][1] == board[2][0])
        return 1;

    return 0;
}

int isBoardFull(char board[SIZE][SIZE])
{
    int i, j;

    for(i = 0; i < SIZE; i++)
    {
        for(j = 0; j < SIZE; j++)
        {
            if(board[i][j] == ' ')
                return 0;
        }
    }

    return 1;
}

void playGame()
{
    char board[SIZE][SIZE];
    char currentPlayer = 'X';

    int row, col;

    initializeBoard(board);

    while(1)
    {
        displayBoard(board);

        printf("Player %c turn\n", currentPlayer);

        printf("Enter row (1-3): ");
        if(scanf("%d", &row) != 1)
        {
            printf("Invalid input!\n");
            return;
        }

        printf("Enter column (1-3): ");
        if(scanf("%d", &col) != 1)
        {
            printf("Invalid input!\n");
            return;
        }

        if(row < 1 || row > 3 ||
           col < 1 || col > 3)
        {
            printf("Invalid position! Try again.\n");
            continue;
        }

        if(board[row - 1][col - 1] != ' ')
        {
            printf("Position already occupied!\n");
            continue;
        }

        board[row - 1][col - 1] = currentPlayer;

        if(checkWinner(board))
        {
            displayBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            break;
        }

        if(isBoardFull(board))
        {
            displayBoard(board);
            printf("Game Draw!\n");
            break;
        }

        if(currentPlayer == 'X')
            currentPlayer = 'O';
        else
            currentPlayer = 'X';
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n===== TIC TAC TOE GAME =====\n");
        printf("1. Start Game\n");
        printf("2. Exit\n");

        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            return 0;
        }

        switch(choice)
        {
            case 1:
                playGame();
                break;

            case 2:
                printf("Thank you for playing!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 2);

    return 0;
}
