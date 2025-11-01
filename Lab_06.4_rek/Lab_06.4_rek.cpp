#include <iostream>
#include <iomanip>
#include <windows.h>
using namespace std;

// Рекурсивна функція створення масиву випадкових дійсних чисел
void create(double* arr, int SIZE, double MIN, double MAX, int i = 0)
{
    if (i >= SIZE) return;
    arr[i] = (MAX - MIN) * rand() / RAND_MAX + MIN;
    create(arr, SIZE, MIN, MAX, i + 1);
}

// Рекурсивна функція виведення масиву
void print(double* arr, int SIZE, int i = 0)
{
    if (i >= SIZE) { cout << endl; return; }
    cout << fixed << setprecision(2) << arr[i] << "  ";
    print(arr, SIZE, i + 1);
}

// Рекурсивна функція підрахунку кількості додатних елементів масиву
int count(double* arr, int SIZE, int i = 0)
{
    if (i >= SIZE) return 0;
    return (arr[i] > 0 ? 1 : 0) + count(arr, SIZE, i + 1);
}

// Рекурсивна функція для обчислення суми елементів після останнього нуля
double sum(double* arr, int SIZE, int i = 0, int lastZeroIndex = -1, bool searchPhase = true)
{
    if (searchPhase)
    {
        if (i == SIZE) return sum(arr, SIZE, lastZeroIndex + 1, lastZeroIndex, false);
        if (arr[i] == 0) lastZeroIndex = i;
        return sum(arr, SIZE, i + 1, lastZeroIndex, true);
    }
    else
    {
        if (i >= SIZE) return 0;
        return arr[i] + sum(arr, SIZE, i + 1, lastZeroIndex, false);
    }
}

// Рекурсивне копіювання елементів, що задовольняють умову
void copyCondition(double* arr, double* temp, int SIZE, int& index, bool firstPart, int i = 0)
{
    if (i >= SIZE) return;

    if ((firstPart && (int)arr[i] <= 1) || (!firstPart && (int)arr[i] > 1))
        temp[index++] = arr[i];

    copyCondition(arr, temp, SIZE, index, firstPart, i + 1);
}

// Рекурсивне копіювання з temp у arr
void copyBack(double* arr, double* temp, int SIZE, int i = 0)
{
    if (i >= SIZE) return;
    arr[i] = temp[i];
    copyBack(arr, temp, SIZE, i + 1);
}

// Рекурсивна функція перестановки елементів
void sort(double* arr, int SIZE)
{
    double* temp = new double[SIZE];
    int index = 0;
    copyCondition(arr, temp, SIZE, index, true);
    copyCondition(arr, temp, SIZE, index, false);
    copyBack(arr, temp, SIZE);
    delete[] temp;
}

int main()
{
    srand((unsigned)time(NULL));

    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    wcout.imbue(locale(".UTF8"));

    int SIZE;
    double MIN, MAX;

    wcout << L"Введіть розмір масиву (SIZE): ";
    wcin >> SIZE;
    wcout << L"Введіть діапазон елементів масиву (MIN): ";
    wcin >> MIN;
    wcout << L"Введіть діапазон елементів масиву (MAX): ";
    wcin >> MAX;
    wcout << endl;

    double* arr = new double[SIZE];
    create(arr, SIZE, MIN, MAX);

    wcout << L"Початковий масив:" << endl;
    print(arr, SIZE);
    wcout << endl;

    wcout << L"Кількість додатних елементів масиву: " << count(arr, SIZE) << endl;
    wcout << L"Сума елементів після останнього нуля: " << sum(arr, SIZE) << endl;

    sort(arr, SIZE);

    wcout << endl << L"Масив після перестановки:" << endl;
    print(arr, SIZE);

    delete[] arr;

    return 0;
}