// Lab_7_1_rec.cpp
// <Резниченко Орина>
// Лабораторна робота №7.1.рек
// Пошук заданих елементів та впорядкування рядків матриці
// Варіант 18

#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;

void CreateRec(int** a, int row, int col, const int rowCount, const int colCount, const int Low, const int High);
void PrintRec(int** a, int row, int col, const int rowCount, const int colCount);
void CalcRec(int** a, int row, int col, const int rowCount, const int colCount, int& S, int& k);
void SortRec(int** a, int rowCount, int colCount, int i0);
void BubblePassRec(int** a, int rowCount, int colCount, int i1);
bool ShouldSwap(int** a, int i1, int i2);
void ChangeRows(int** a, int r1, int r2, int col, const int colCount);

int main()
{
    srand((unsigned)time(NULL));

    const int rowCount = 7;
    const int colCount = 6;
    const int Low = -12;
    const int High = 23;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    CreateRec(a, 0, 0, rowCount, colCount, Low, High);
    PrintRec(a, 0, 0, rowCount, colCount);

    int S = 0;
    int k = 0;
    CalcRec(a, 0, 0, rowCount, colCount, S, k);

    PrintRec(a, 0, 0, rowCount, colCount);
    cout << "S = " << S << endl;
    cout << "k = " << k << endl;
    SortRec(a, rowCount, colCount, 0);
    PrintRec(a, 0, 0, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void CreateRec(int** a, int row, int col, const int rowCount, const int colCount, const int Low, const int High)
{
    if (row == rowCount) return;
    a[row][col] = Low + rand() % (High - Low + 1);

    if (col < colCount - 1)
        CreateRec(a, row, col + 1, rowCount, colCount, Low, High);
    else
        CreateRec(a, row + 1, 0, rowCount, colCount, Low, High);
}

void PrintRec(int** a, int row, int col, const int rowCount, const int colCount)
{
    if (row == rowCount) { cout << endl; return; }
    cout << setw(5) << a[row][col];
    if (col < colCount - 1)
        PrintRec(a, row, col + 1, rowCount, colCount);
    else {
        cout << endl;
        PrintRec(a, row + 1, 0, rowCount, colCount);
    }
}

void CalcRec(int** a, int row, int col, const int rowCount, const int colCount, int& S, int& k)
{
    if (row == rowCount) return;

    if (a[row][col] % 2 != 0 || a[row][col] >= 0) {
        S += a[row][col];
        k++;
        a[row][col] = 0;
    }

    if (col < colCount - 1)
        CalcRec(a, row, col + 1, rowCount, colCount, S, k);
    else
        CalcRec(a, row + 1, 0, rowCount, colCount, S, k);
}

void SortRec(int** a, int rowCount, int colCount, int i0)
{
    if (i0 == rowCount - 1) return;
    BubblePassRec(a, rowCount - i0, colCount, 0);
    SortRec(a, rowCount, colCount, i0 + 1);
}

void BubblePassRec(int** a, int rowCount, int colCount, int i1)
{
    if (i1 == rowCount - 1) return;
    if (ShouldSwap(a, i1, i1 + 1))
        ChangeRows(a, i1, i1 + 1, 0, colCount);
    BubblePassRec(a, rowCount, colCount, i1 + 1);
}

bool ShouldSwap(int** a, int i1, int i2)
{
    if (a[i1][0] > a[i2][0]) return true;
    if (a[i1][0] == a[i2][0] && a[i1][1] > a[i2][1]) return true;
    if (a[i1][0] == a[i2][0] && a[i1][1] == a[i2][1] && a[i1][3] < a[i2][3]) return true;
    return false;
}

void ChangeRows(int** a, int r1, int r2, int col, const int colCount)
{
    if (col == colCount) return;
    int tmp = a[r1][col];
    a[r1][col] = a[r2][col];
    a[r2][col] = tmp;
    ChangeRows(a, r1, r2, col + 1, colCount);
}