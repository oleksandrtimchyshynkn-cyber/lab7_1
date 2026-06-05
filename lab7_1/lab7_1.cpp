#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

void Create(int** T, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** T, const int rowCount, const int colCount);
void Sort(int** T, const int rowCount, const int colCount);
void Change(int** T, const int row1, const int row2, const int colCount);
void Calc(int** T, const int rowCount, const int colCount, int& s, int& k);

int main()
{
    srand((unsigned)time(NULL));

    const int Low = -42;
    const int High = 51;
    const int rowCount = 7;
    const int colCount = 6;

    int** T = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        T[i] = new int[colCount];

    int s = 0;
    int k = 0;

    Create(T, rowCount, colCount, Low, High);

    cout << "Original matrix:" << endl;
    Print(T, rowCount, colCount);

    Sort(T, rowCount, colCount);

    cout << "Sorted matrix:" << endl;
    Print(T, rowCount, colCount);

    Calc(T, rowCount, colCount, s, k);

    cout << "Count = " << k << endl;
    cout << "Sum = " << s << endl;

    cout << "Modified matrix:" << endl;
    Print(T, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] T[i];

    delete[] T;

    return 0;
}

void Create(int** T, const int rowCount, const int colCount,
    const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            T[i][j] = Low + rand() % (High - Low + 1);
}

void Print(int** T, const int rowCount, const int colCount)
{
    cout << endl;

    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(5) << T[i][j];

        cout << endl;
    }

    cout << endl;
}

void Change(int** T, const int row1, const int row2, const int colCount)
{
    int tmp;

    for (int j = 0; j < colCount; j++)
    {
        tmp = T[row1][j];
        T[row1][j] = T[row2][j];
        T[row2][j] = tmp;
    }
}

void Sort(int** T, const int rowCount, const int colCount)
{
    for (int i0 = 0; i0 < rowCount - 1; i0++)
    {
        for (int i1 = 0; i1 < rowCount - i0 - 1; i1++)
        {
            if ((T[i1][0] > T[i1 + 1][0]) ||
                (T[i1][0] == T[i1 + 1][0] &&
                    T[i1][1] < T[i1 + 1][1]) ||
                (T[i1][0] == T[i1 + 1][0] &&
                    T[i1][1] == T[i1 + 1][1] &&
                    T[i1][2] > T[i1 + 1][2]))
            {
                Change(T, i1, i1 + 1, colCount);
            }
        }
    }
}

void Calc(int** T, const int rowCount, const int colCount, int& s, int& k)
{
    s = 0;
    k = 0;

    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            if (!(T[i][j] > 0 && T[i][j] % 5 == 0))
            {
                s += T[i][j];
                k++;
                T[i][j] = 0;
            }
        }
    }
}