/*
 * Recursion - heavy. The impact of functional programing :)
 */

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */

static void printBoard(char** board, int n)
{
    for (int y = 0; y < n; ++y)
    {
        for (int x = 0; x < n; ++x)
            printf("%c ", board[y][x]);
        putchar('\n');
    }
    putchar('\n');
}

static char** initiateBoard(int n)
{
    char** board = malloc(n * sizeof(char*));
    for (int i = 0; i < n; ++i)
    {
        board[i] = calloc(n + 1, sizeof(char));
        for (int j = 0; j < n; ++j)
            board[i][j] = '.';
    }

    return board;
}

static void freeBoard(char** board, int n)
{
    for (int i = 0; i < n; ++i)
        free(board[i]);
    free(board);    
}

static bool noQueen(char** board, int n, int x, int y)
{
    for (int x1 = x - 1; x1 >= 0; --x1)
        if (board[y][x1] == 'Q') return false;
    for (int x1 = x + 1; x1 < n; ++x1)
        if (board[y][x1] == 'Q') return false;
    for (int y1 = y - 1; y1 >= 0; --y1)
        if (board[y1][x] == 'Q') return false;
    for (int y1 = y + 1; y1 < n; ++y1)
        if (board[y1][x] == 'Q') return false;

    for (int x1 = x - 1, y1 = y - 1; x1 >= 0 && y1 >= 0; --x1, --y1)
        if (board[y1][x1] == 'Q') return false;
    for (int x1 = x + 1, y2 = y + 1; x1 < n && y1 < n; ++x1, ++y1)
        if (board[y1][x1] == 'Q') return false;
    for (int x1 = x - 1, y1 = y + 1; x1 >= 0 && y1 < n; --x1, ++y1)
        if (board[y1][x1] == 'Q') return false;
    for (int x1 = x + 1, y1 = y - 1; x1 < n && y1 >= 0; ++x1, --y1)
        if (board[y1][x1] == 'Q') return false;

    return true;
}

inline char** saveSolution(char** board, int n)
{
    char** solution = malloc(n * sizeof(char*));
    for (int i = 0; i < n; ++i)
        solution[i] = strdup(board[i]);

    return solution;
}

static void placeQueen(char** board, int n, int x, int y, int queen, char**** result, int* returnSize)
{
    if (queen == 0)
    {
        *returnSize += 1;
        *result = realloc(*result, *returnSize * sizeof(char**));
        (*result)[*returnSize - 1] = saveSolution(board, n);

        //printBoard(board, n);

        return;
    }

    if (x == n)
    {
        x = 0;
        ++y;
    }

    if (y == n) return;

    if (board[y][x] == '.' && noQueen(board, n, x, y))
    {
        board[y][x] = 'Q';
        placeQueen(board, n, x + 1, y, queen - 1, result, returnSize);
        board[y][x] = '.';
    }

    placeQueen(board, n, x + 1, y, queen, result, returnSize);
}

char*** solveNQueens(int n, int* returnSize, int** returnColumnSizes) 
{
    *returnSize = 0;
    char*** result = malloc(sizeof(char**));

    char** board = initiateBoard(n);
    placeQueen(board, n, 0, 0, n, &result, returnSize);
    freeBoard(board, n);

    *returnColumnSizes = malloc(*returnSize * sizeof(int));
    for (int i = 0; i < *returnSize; ++i)
        (*returnColumnSizes)[i] = n;

    return result;
}
