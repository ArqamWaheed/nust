#include <iostream>
#include <string>
using namespace std;

void swapInts(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
}

// true if a has to sit above b in the chosen type of heap
bool goesAbove(int a, int b, bool minHeap) {
    return minHeap ? a < b : a > b;
}

void printArray(int* a, int n) {
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    cout << endl;
}

// push a[i] down until both of its children are in the right order
void heapifyDown(int* a, int n, int i, bool minHeap, int& swaps) {
    while (2 * i + 1 < n) {
        int child = 2 * i + 1;
        if (child + 1 < n && goesAbove(a[child + 1], a[child], minHeap))
            child++;
        if (!goesAbove(a[child], a[i], minHeap))
            break;
        swapInts(a[i], a[child]);
        swaps++;
        i = child;
    }
}

// in-place, O(n): leaves are already heaps, so start at the last non-leaf node
int buildHeap(int* a, int n, bool minHeap) {
    int swaps = 0;
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(a, n, i, minHeap, swaps);
        cout << "  heapify node " << i << ": ";
        printArray(a, n);
    }
    return swaps;
}

bool isHeap(int* a, int n, bool minHeap) {
    for (int i = 1; i < n; i++)
        if (goesAbove(a[i], a[(i - 1) / 2], minHeap))
            return false;
    return true;
}

// one line per level of the tree
void printLevels(int* a, int n) {
    int level = 0;
    for (int start = 0; start < n; start = 2 * start + 1) {
        cout << "  Level " << level++ << ": ";
        for (int i = start; i < n && i < 2 * start + 1; i++)
            cout << a[i] << " ";
        cout << endl;
    }
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Size must be a positive integer" << endl;
        return 1;
    }
    int* a = new int[n];
    cout << "Enter " << n << " integers: ";
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) {
            cout << "Invalid input" << endl;
            delete[] a;
            return 1;
        }
    }
    int choice = 0;
    while (choice != 1 && choice != 2) {
        cout << "Enter 1 for Min-Heap or 2 for Max-Heap: ";
        if (!(cin >> choice)) {
            cout << "Invalid input" << endl;
            delete[] a;
            return 1;
        }
    }
    bool minHeap = choice == 1;
    string name = minHeap ? "Min-Heap" : "Max-Heap";

    cout << endl << "Original array: ";
    printArray(a, n);
    cout << endl << "Building " << name << " from the last non-leaf node to the root:" << endl;
    int swaps = buildHeap(a, n, minHeap);

    cout << endl << name << " array: ";
    printArray(a, n);
    printLevels(a, n);
    cout << "Swaps: " << swaps << endl;
    cout << "Valid " << name << ": " << (isHeap(a, n, minHeap) ? "yes" : "no") << endl;

    delete[] a;
    return 0;
}
