#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int marks;
};

// comparisons = times two marks were compared, swaps = times two records changed places
struct Stats {
    long comparisons;
    long swaps;
};

void swapStudents(Student& a, Student& b) {
    Student t = a;
    a = b;
    b = t;
}

void copyList(Student* from, Student* to, int n) {
    for (int i = 0; i < n; i++)
        to[i] = from[i];
}

void printList(Student* s, int n) {
    cout << "  #   Name            Marks" << endl;
    for (int i = 0; i < n; i++) {
        cout << "  " << i + 1 << (i + 1 < 10 ? "   " : "  ") << s[i].name;
        for (int k = s[i].name.length(); k < 16; k++)
            cout << " ";
        cout << s[i].marks << endl;
    }
}

// descending: after pass i the i-th smallest mark has sunk to the end
Stats bubbleSort(Student* s, int n) {
    Stats st = {0, 0};
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            st.comparisons++;
            if (s[j].marks < s[j + 1].marks) {
                swapStudents(s[j], s[j + 1]);
                st.swaps++;
                swapped = true;
            }
        }
        if (!swapped)   // no swap in a full pass means the list is already sorted
            break;
    }
    return st;
}

// descending: pick the highest remaining mark and put it at position i
Stats selectionSort(Student* s, int n) {
    Stats st = {0, 0};
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            st.comparisons++;
            if (s[j].marks > s[best].marks)
                best = j;
        }
        if (best != i) {
            swapStudents(s[i], s[best]);
            st.swaps++;
        }
    }
    return st;
}

// descending: each shift moves one record a place right, the same as one adjacent swap
Stats insertionSort(Student* s, int n) {
    Stats st = {0, 0};
    for (int i = 1; i < n; i++) {
        Student key = s[i];
        int j = i - 1;
        while (j >= 0) {
            st.comparisons++;
            if (s[j].marks >= key.marks)
                break;
            s[j + 1] = s[j];
            st.swaps++;
            j--;
        }
        s[j + 1] = key;
    }
    return st;
}

int main() {
    int n;
    cout << "Enter number of students N: ";
    if (!(cin >> n) || n <= 0)
        return 1;
    Student* original = new Student[n];
    cout << "Enter name (one word) and marks (0-100) for each student:" << endl;
    for (int i = 0; i < n; i++) {
        if (!(cin >> original[i].name >> original[i].marks))
            return 1;
        if (original[i].marks < 0 || original[i].marks > 100) {
            cout << "Marks must be between 0 and 100, enter this student again" << endl;
            i--;
        }
    }

    cout << endl << "Original (unsorted) list:" << endl;
    printList(original, n);

    string names[3] = {"Bubble Sort", "Selection Sort", "Insertion Sort"};
    Stats st[3];
    Student* copy = new Student[n];
    for (int a = 0; a < 3; a++) {
        copyList(original, copy, n);   // every algorithm gets its own fresh copy
        if (a == 0)
            st[a] = bubbleSort(copy, n);
        else if (a == 1)
            st[a] = selectionSort(copy, n);
        else
            st[a] = insertionSort(copy, n);
        cout << endl << names[a] << " (descending by marks):" << endl;
        printList(copy, n);
        cout << "  Comparisons: " << st[a].comparisons << "   Swaps: " << st[a].swaps << endl;
    }

    cout << endl << "Summary for N = " << n << ":" << endl;
    cout << "  Algorithm         Comparisons   Swaps" << endl;
    int leastSwaps = 0, mostComp = 0;
    for (int a = 0; a < 3; a++) {
        cout << "  " << names[a];
        for (int k = names[a].length(); k < 18; k++)
            cout << " ";
        cout << st[a].comparisons;
        for (int k = to_string(st[a].comparisons).length(); k < 14; k++)
            cout << " ";
        cout << st[a].swaps << endl;
        if (st[a].swaps < st[leastSwaps].swaps)
            leastSwaps = a;
        if (st[a].comparisons > st[mostComp].comparisons)
            mostComp = a;
    }
    cout << endl << "Conclusion:" << endl;
    // list every algorithm on a tie, not just the first one
    cout << "  Least swaps (" << st[leastSwaps].swaps << "):";
    for (int a = 0; a < 3; a++)
        if (st[a].swaps == st[leastSwaps].swaps)
            cout << " " << names[a];
    cout << endl << "  Most comparisons (" << st[mostComp].comparisons << "):";
    for (int a = 0; a < 3; a++)
        if (st[a].comparisons == st[mostComp].comparisons)
            cout << " " << names[a];
    cout << endl;
    cout << "  For small N: Insertion Sort, it is simple, stable and stops early on (nearly) sorted input." << endl;

    delete[] original;
    delete[] copy;
    return 0;
}
