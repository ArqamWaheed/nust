#include <iostream>
using namespace std;

void printArray(int** a, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        cout << "  Row " << i << ":";
        for (int j = 0; j < cols; j++)
            cout << "\t" << a[i][j];
        cout << endl;
    }
}

// insertion sort on the key row, every shift moves the whole column
void sortColumns(int** a, int rows, int cols, int keyRow, bool ascending) {
    int* column = new int[rows];
    for (int c = 1; c < cols; c++) {
        for (int i = 0; i < rows; i++)
            column[i] = a[i][c];
        int key = column[keyRow];
        int j = c - 1;
        // strict comparison, so columns with equal keys keep their original order
        while (j >= 0 && (ascending ? a[keyRow][j] > key : a[keyRow][j] < key)) {
            for (int i = 0; i < rows; i++)
                a[i][j + 1] = a[i][j];
            j--;
        }
        for (int i = 0; i < rows; i++)
            a[i][j + 1] = column[i];
    }
    delete[] column;
}

void freeArray(int** a, int rows) {
    for (int i = 0; i < rows; i++)
        delete[] a[i];
    delete[] a;
}

int main() {
    int rows, cols;
    cout << "Enter number of rows and columns: ";
    if (!(cin >> rows >> cols) || rows <= 0 || cols <= 0) {
        cout << "Rows and columns must be positive integers" << endl;
        return 1;
    }
    int** a = new int*[rows];
    for (int i = 0; i < rows; i++)
        a[i] = new int[cols];

    for (int i = 0; i < rows; i++) {
        cout << "Enter " << cols << " integers for row " << i << ": ";
        for (int j = 0; j < cols; j++) {
            if (!(cin >> a[i][j])) {
                cout << "Invalid input" << endl;
                freeArray(a, rows);
                return 1;
            }
        }
    }

    int keyRow = -1;
    while (keyRow < 0 || keyRow >= rows) {
        cout << "Enter row index to sort by (0 to " << rows - 1 << "): ";
        if (!(cin >> keyRow)) {
            cout << "Invalid input" << endl;
            freeArray(a, rows);
            return 1;
        }
    }
    int order = 0;
    while (order != 1 && order != 2) {
        cout << "Enter 1 for ascending or 2 for descending: ";
        if (!(cin >> order)) {
            cout << "Invalid input" << endl;
            freeArray(a, rows);
            return 1;
        }
    }

    cout << endl << "Original array:" << endl;
    printArray(a, rows, cols);

    sortColumns(a, rows, cols, keyRow, order == 1);

    cout << endl << "Columns sorted by row " << keyRow
         << (order == 1 ? " (ascending):" : " (descending):") << endl;
    printArray(a, rows, cols);

    freeArray(a, rows);
    return 0;
}
