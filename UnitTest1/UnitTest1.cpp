#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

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

namespace UnitTest71
{
    TEST_CLASS(UnitTest71)
    {
    public:

        TEST_METHOD(TestSort)
        {
            const int rows = 4;
            const int cols = 6;

            int** T = new int* [rows];

            T[0] = new int[cols] { 5, 2, 7, 0, 0, 0 };
            T[1] = new int[cols] { 3, 4, 1, 0, 0, 0 };
            T[2] = new int[cols] { 5, 8, 2, 0, 0, 0 };
            T[3] = new int[cols] { 5, 8, 1, 0, 0, 0 };

            Sort(T, rows, cols);

            Assert::AreEqual(3, T[0][0]);

            Assert::AreEqual(5, T[1][0]);
            Assert::AreEqual(8, T[1][1]);
            Assert::AreEqual(1, T[1][2]);

            Assert::AreEqual(5, T[2][0]);
            Assert::AreEqual(8, T[2][1]);
            Assert::AreEqual(2, T[2][2]);

            Assert::AreEqual(5, T[3][0]);
            Assert::AreEqual(2, T[3][1]);

            for (int i = 0; i < rows; i++)
                delete[] T[i];

            delete[] T;
        }

        TEST_METHOD(TestCalc)
        {
            const int rows = 2;
            const int cols = 3;

            int** T = new int* [rows];

            T[0] = new int[cols] { 10, 7, -5 };
            T[1] = new int[cols] { 15, 3, 20 };

            int s = 0;
            int k = 0;

            Calc(T, rows, cols, s, k);

            Assert::AreEqual(3, k);
            Assert::AreEqual(5, s);

            Assert::AreEqual(10, T[0][0]);
            Assert::AreEqual(0, T[0][1]);
            Assert::AreEqual(0, T[0][2]);

            Assert::AreEqual(15, T[1][0]);
            Assert::AreEqual(0, T[1][1]);
            Assert::AreEqual(20, T[1][2]);

            for (int i = 0; i < rows; i++)
                delete[] T[i];

            delete[] T;
        }
    };
}