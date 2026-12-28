#include <iostream>
#include <time.h>

int Heuristic(int (*mx)[4], int size, int* ptr, int position = 0);
//int (*mx)[4] int** mx
void freeMx(int*** Mx, int rows);
int** CreateMx(int rows, int columns, int A, int B);
void printMx(int** Mx, int rows, int columns);

int main()
{
    srand(time(0));
    const int size = 4;
    //int** mx = CreateMx(size, size, 1, 10);
    //if (!mx) freeMx(&mx, size);
    //printMx(mx, size, size);
    //std::cout << "\n" << std::endl;

    int mx[size][size]{
        {0, 10, 5, 17},
        {6, 0, 1, 1},
        {9, 10, 0, 4},
        {16, 3, 7, 0}
    };
    int path[size+1];
    for (int i = 0; i < size+1; i++) path[i] = -1;
    int position = 3;
    int res = Heuristic(mx, size, path, position);
    //freeMx(&mx, size);

    std::cout << "There is your solution: \n";
    for (int i = 0; i < size; i++) {
        std::cout << path[i] + 1 << "->";
    }
    std::cout << position + 1 << "\n";
    std::cout << res;

    return 0;
}

int Heuristic (int (*mx)[4], int size, int* ptr, int position) {
//int (*mx)[4] int** mx
    if (!mx || !ptr || size <= 0 || position < 0 || position >= size) return -1;
    int line = position;
    int res = 0;
    int visited_count = 0;
    *ptr = position;

    while (visited_count < size) {
        int min_ind = -1;
        for (int k = 0; k < size; k++) {
            if (mx[line][k] == 0) continue;
            if (min_ind == -1 || ((mx[line][k]) < mx[line][min_ind] && k != position)) {
                min_ind = k;
            }
        }
        if (min_ind == -1) {
            break;
        }

        visited_count++;
        ptr++;
        *ptr = min_ind;
        res += mx[*(ptr - 1)][*ptr];

        for (int k = 0; k < size; k++) {
            mx[line][k] = 0;
            mx[k][min_ind] = 0;
        }

        if (visited_count < size) {
            for (int i = 0; i < size; i++) {
                for (int k = 0; k < size; k++) {
                    std::cout << mx[i][k] << " ";
                }
                std::cout << "\n";
            }
            std::cout << "\n";
        }
        

        line = min_ind;
    }

    return res;
}

void freeMx(int*** Mx, int rows)
{
    if (Mx && *Mx && rows > 0)
    {
        for (int i = 0; i < rows; i++)
        {
            delete((*Mx)[i]);
            (*Mx)[i] = NULL;
        }
        delete(*Mx);
        *Mx = NULL;
    }
}

int** CreateMx(int rows, int columns, int A, int B)
{
    int** dmas = new int*[rows];
    if (dmas && rows > 0 && columns > 0)
    {
        for (int i = 0; i < rows; i++)
        {
            dmas[i] = new int[columns];
            for (int k = 0; k < columns; k++)
            {
                if (i == k) {
                    dmas[i][k] = 0;
                    continue;
                }
                dmas[i][k] = A + rand() % (B - A + 1);
            }
        }
    }
    else
    {
        freeMx(&dmas, rows);
    }
    return dmas;
}

void printMx(int** Mx, int rows, int columns)
{
    if (Mx && rows > 0 && columns > 0)
    {
        for (int ix = 0; ix < rows; ix++)
        {
            if (Mx[ix])
            {
                for (int kx = 0; kx < columns; kx++)
                {
                    printf("%d ", Mx[ix][kx]);
                }
            }
            else
            {
                printf("Null");
            }
            printf("\n");
        }
    }
    else
    {
        printf("Empty matrix \n");
    }
}
