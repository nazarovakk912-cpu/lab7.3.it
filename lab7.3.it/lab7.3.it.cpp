#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High);
void Input(int** a, const int rowCount, const int colCount);
void Print(int** a, const int rowCount, const int colCount);
bool Part1_Count(int** a, const int rowCount, const int colCount, int& count);
void Part2_SaddlePoint(int** a, const int rowCount, const int colCount);
bool IsMinInRowN(int** a, const int n, const int k, const int colCount);
bool IsMaxInColK(int** a, const int n, const int k, const int rowCount);

int main()
{
    srand((unsigned)time(NULL));
    int Low = -17;
    int High = 15;
    int rowCount, colCount;
    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    if (rowCount <= 0 || colCount <= 0) {
        cout << "Неприпустимі розміри матриці." << endl;
        return 1;
    }

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Input(a, rowCount, colCount);
    Print(a, rowCount, colCount);

    int count = 0;
    if (Part1_Count(a, rowCount, colCount, count))
        cout << "count (negative elements in rows that contain at least one zero) = " << count << endl;
    else
        cout << "there are no zero elements in the matrix" << endl;

    cout << endl;
    Part2_SaddlePoint(a, rowCount, colCount);
    cout << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;
    return 0;
}

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

void Input(int** a, const int rowCount, const int colCount)
{
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
        cout << endl;
    }
}

void Print(int** a, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

bool Part1_Count(int** a, const int rowCount, const int colCount, int& count)
{
    bool hasZero = false;
    count = 0;
    for (int i = 0; i < rowCount; ++i)
    {
        bool rowHasZero = false;

        for (int j = 0; j < colCount; ++j)
        {
            if (a[i][j] == 0)
            {
                rowHasZero = true;
                break; 
            }
        }
        if (rowHasZero)
        {
            hasZero = true;
            
            for (int j = 0; j < colCount; ++j)
                if (a[i][j] < 0) ++count;
        }
    }
    return hasZero;
}

bool IsMinInRowN(int** a, const int n, const int k, const int colCount)
{
    for (int j = 0; j < colCount; ++j)
        if (a[n][j] < a[n][k]) 
            return false;
    return true;
}

bool IsMaxInColK(int** a, const int n, const int k, const int rowCount)
{
    for (int i = 0; i < rowCount; ++i)
        if (a[i][k] > a[n][k]) 
            return false;
    return true;
}

void Part2_SaddlePoint(int** a, const int rowCount, const int colCount)
{
    cout << "Saddle points: min in row & max in column" << endl;
    cout << setw(4) << "No" << setw(6) << "Row" << setw(6) << "Col" << endl;
    int No = 0;
    for (int i = 0; i < rowCount; ++i)
    {
        for (int j = 0; j < colCount; ++j)
        {
            if (IsMinInRowN(a, i, j, colCount) && IsMaxInColK(a, i, j, rowCount))
            {
                cout << setw(4) << ++No << setw(6) << i << setw(6) << j << endl;
            }
        }
    }
    if (No == 0)
        cout << "None" << endl;
}