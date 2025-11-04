#include <iostream>
#include <iomanip>
using namespace std;

// --- Функції ---
void InputMatrix(int** a, int rowCount, int colCount);
void PrintMatrix(int** a, int rowCount, int colCount);
int FirstZeroColumn(int** a, int rowCount, int colCount);
int RowCharacteristic(int* row, int colCount);
void SortRowsByCharacteristic(int** a, int rowCount, int colCount);

int main() {
    int rowCount, colCount;

    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    // Динамічна матриця
    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    // Введення
    InputMatrix(a, rowCount, colCount);

    // Вивід початкової матриці
    cout << "\nOriginal matrix:\n";
    PrintMatrix(a, rowCount, colCount);

    // 1. Перший стовпець з нулем
    int firstZeroCol = FirstZeroColumn(a, rowCount, colCount);
    if (firstZeroCol != -1)
        cout << "First column containing zero: " << firstZeroCol << endl;
    else
        cout << "No column contains zero.\n";

    // 2. Сортування рядків за характеристикою
    SortRowsByCharacteristic(a, rowCount, colCount);
    cout << "\nMatrix after sorting rows by characteristic (sum of negative even elements):\n";
    PrintMatrix(a, rowCount, colCount);

    // Звільнення пам'яті
    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

// --- Реалізація функцій ---
void InputMatrix(int** a, int rowCount, int colCount) {
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < colCount; j++) {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
    }
}

void PrintMatrix(int** a, int rowCount, int colCount) {
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < colCount; j++)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
}

// Повертає номер першого стовпця з хоча б одним нулем, -1 якщо таких немає
int FirstZeroColumn(int** a, int rowCount, int colCount) {
    for (int j = 0; j < colCount; j++) {
        for (int i = 0; i < rowCount; i++) {
            if (a[i][j] == 0)
                return j;
        }
    }
    return -1;
}

// Характеристика рядка: сума від’ємних парних елементів
int RowCharacteristic(int* row, int colCount) {
    int sum = 0;
    for (int j = 0; j < colCount; j++) {
        if (row[j] < 0 && row[j] % 2 == 0)
            sum += row[j];
    }
    return sum;
}

// Сортування рядків за спаданням характеристики
void SortRowsByCharacteristic(int** a, int rowCount, int colCount) {
    for (int i = 0; i < rowCount - 1; i++) {
        for (int j = i + 1; j < rowCount; j++) {
            if (RowCharacteristic(a[i], colCount) < RowCharacteristic(a[j], colCount)) {
                // Обмін рядків
                int* temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }
    }
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
