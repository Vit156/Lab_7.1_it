#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>

using namespace std;


void Create(int** Z, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** Z, const int rowCount, const int colCount);
void DeleteMatrix(int** Z, const int rowCount);
void SwapCols(int** Z, int col1, int col2, const int rowCount);
void Sort(int** Z, const int rowCount, const int colCount);
void Calc(int** Z, const int rowCount, const int colCount, int& count, int& sum);

int main()
{
    srand((unsigned)time(NULL));

    const int rowCount = 9;
    const int colCount = 7;
    const int Low = 4;
    const int High = 45;

    int** Z = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        Z[i] = new int[colCount];

    Create(Z, rowCount, colCount, Low, High);

    cout << "Matrix Z (9x7):" << endl;
    Print(Z, rowCount, colCount);

    Sort(Z, rowCount, colCount);
    cout << "Sorted matrix Z (key: <- -> <-):" << endl;
    Print(Z, rowCount, colCount);

    int count = 0;
    int sum = 0;
    Calc(Z, rowCount, colCount, count, sum);

    cout << "Number of elements satisfying the criteria : " << count << endl << endl;
    cout << "Sum of elements by criteria : " << sum << endl << endl;
    cout << "Modified matrix :" << endl;
    Print(Z, rowCount, colCount);

    DeleteMatrix(Z, rowCount);

    return 0;
}

void Create(int** Z, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            Z[i][j] = Low + rand() % (High - Low + 1);
        }
    }
}

void Print(int** Z, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            cout << setw(4) << Z[i][j];
        }
        cout << endl;
    }
    cout << endl;
}

void DeleteMatrix(int** Z, const int rowCount)
{
    for (int i = 0; i < rowCount; i++)
        delete[] Z[i];
    delete[] Z;
}

void SwapCols(int** Z, int col1, int col2, const int rowCount)
{
    for (int i = 0; i < rowCount; i++)
    {
        int temp = Z[i][col1];
        Z[i][col1] = Z[i][col2];
        Z[i][col2] = temp;
    }
}

void Sort(int** Z, const int rowCount, const int colCount)
{
    for (int i = 0; i < colCount - 1; i++)
    {
        for (int j = 0; j < colCount - i - 1; j++)
        {
            bool swap = false;

            if (Z[0][j] < Z[0][j + 1])
            {
                swap = true;
            }
            else if (Z[0][j] == Z[0][j + 1])
            {
                if (Z[1][j] > Z[1][j + 1])
                {
                    swap = true;
                }
                else if (Z[1][j] == Z[1][j + 1])
                {
                    if (Z[2][j] < Z[2][j + 1])
                    {
                        swap = true;
                    }
                }
            }

            if (swap)
            {
                SwapCols(Z, j, j + 1, rowCount);
            }
        }
    }
}

void Calc(int** Z, const int rowCount, const int colCount, int& count, int& sum)
{
    count = 0;
    sum = 0;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            if ((Z[i][j] % 2 == 0) && (i % 2 == 0) && (j % 2 == 0))
            {
                sum += Z[i][j];
                count++;
                Z[i][j] = 0;
            }
        }
    }
}