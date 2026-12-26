/*
    CS-250 Data Structures and Algorithms
    Lab 15: Hashing and Collision Resolution

    Name:            Arqam Waheed
    Registration No: 553514
    Section:         BSDS 3A

    Compile: g++ -std=c++11 553514_Lab14.cpp -o lab
    Run:     ./lab        (Windows: lab.exe)
    There is no input, all the tests run on their own.

    Acknowledgement: This lab was solved with the help of the AI tool Claude.
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int M = 11;
const int EMPTY = -1;
const int DELETED = -2;

const int LINEAR = 1;
const int QUADRATIC = 2;
const int DOUBLE_HASH = 3;

int passed = 0, failed = 0;

void result(bool ok) {
    cout << (ok ? "PASS" : "FAIL") << endl;
    if (ok)
        passed++;
    else
        failed++;
}

void check(string name, int expected, int actual) {
    cout << "  " << name << " | expected: " << expected << " | actual: " << actual << " | ";
    result(expected == actual);
}

void check(string name, bool expected, bool actual) {
    cout << "  " << name << " | expected: " << (expected ? "true" : "false")
         << " | actual: " << (actual ? "true" : "false") << " | ";
    result(expected == actual);
}

void check(string name, string expected, string actual) {
    cout << "  " << name << " | expected: " << expected << " | actual: " << actual << " | ";
    result(expected == actual);
}

// ---------------- Task 1: separate chaining ----------------

bool insertKey(vector<vector<int>>& table, int key) {
    if (key < 0)
        return false;
    table[key % table.size()].push_back(key);
    return true;
}

bool searchKey(const vector<vector<int>>& table, int key) {
    if (key < 0)
        return false;
    int b = key % table.size();
    for (int i = 0; i < (int)table[b].size(); i++)
        if (table[b][i] == key)
            return true;
    return false;
}

// Finding the key costs up to the length of the bucket. erase() then moves every
// later key in the bucket one place left, so it is also O(bucket length).
bool removeKey(vector<vector<int>>& table, int key) {
    if (key < 0)
        return false;
    int b = key % table.size();
    for (int i = 0; i < (int)table[b].size(); i++) {
        if (table[b][i] == key) {
            table[b].erase(table[b].begin() + i);
            return true;
        }
    }
    return false;
}

int countKeys(const vector<vector<int>>& table) {
    int n = 0;
    for (int b = 0; b < (int)table.size(); b++)
        n += table[b].size();
    return n;
}

string bucketText(const vector<int>& bucket) {
    string s;
    for (int i = 0; i < (int)bucket.size(); i++)
        s += (i > 0 ? " " : "") + to_string(bucket[i]);
    return s == "" ? "(empty)" : s;
}

void displayTable(const vector<vector<int>>& table) {
    for (int b = 0; b < (int)table.size(); b++)
        cout << "    bucket " << b << ": " << bucketText(table[b]) << endl;
    int n = countKeys(table);
    cout << "    stored keys = " << n << ", load factor = " << n << "/" << table.size()
         << " = " << (double)n / table.size() << endl;
}

// ---------------- Tasks 2, 3 and 4: open addressing ----------------

int stepSize(int key) {
    return 7 - (key % 7);
}

// The three methods only differ in this formula. i is the attempt number and the
// index always comes from the original hash value, not from the previous index.
int probeIndex(int method, int key, int i) {
    if (method == LINEAR)
        return (key % M + i) % M;
    if (method == QUADRATIC)
        return (key % M + i * i) % M;
    return (key % M + i * stepSize(key)) % M;
}

struct HashTable {
    int slot[M];
    int method;
    string path;    // slots visited by the last operation
    int probes;     // how many slots that was, repeated visits included

    HashTable(int m) {
        method = m;
        probes = 0;
        for (int i = 0; i < M; i++)
            slot[i] = EMPTY;
    }

    int visit(int key, int i) {
        int index = probeIndex(method, key, i);
        path += (i > 0 ? " " : "") + to_string(index);
        probes++;
        return index;
    }

    // a DELETED slot is reused straight away because the key is assumed to be absent
    bool insertKey(int key) {
        path = "";
        probes = 0;
        if (key < 0)
            return false;
        for (int i = 0; i < M; i++) {
            int index = visit(key, i);
            if (slot[index] == EMPTY || slot[index] == DELETED) {
                slot[index] = key;
                return true;
            }
        }
        return false;
    }

    // goes past DELETED, stops at EMPTY or after M attempts
    int searchKey(int key) {
        path = "";
        probes = 0;
        if (key < 0)
            return -1;
        for (int i = 0; i < M; i++) {
            int index = visit(key, i);
            if (slot[index] == key)
                return index;
            if (slot[index] == EMPTY)
                return -1;
        }
        return -1;
    }

    // uses searchKey, so it follows the same probe sequence
    bool removeKey(int key) {
        int index = searchKey(key);
        if (index == -1)
            return false;
        slot[index] = DELETED;
        return true;
    }

    // DELETED slots are not stored keys, so they are not counted
    int countKeys() {
        int n = 0;
        for (int i = 0; i < M; i++)
            if (slot[i] >= 0)
                n++;
        return n;
    }

    void display() {
        for (int i = 0; i < M; i++) {
            cout << "    slot " << i << ": ";
            if (slot[i] == EMPTY)
                cout << "EMPTY";
            else if (slot[i] == DELETED)
                cout << "DELETED";
            else
                cout << slot[i];
            cout << endl;
        }
        cout << "    stored keys = " << countKeys() << ", load factor = " << countKeys() << "/" << M
             << " = " << (double)countKeys() / M << endl;
    }
};

// inserts the key and checks both the result and the visited slots
void testInsert(HashTable& t, int key, bool expected, string expectedPath) {
    string name = "insert " + to_string(key);
    check(name, expected, t.insertKey(key));
    check(name + " visited", expectedPath, t.path);
}

void testSearch(HashTable& t, int key, int expected, string expectedPath) {
    string name = "search " + to_string(key);
    check(name + " (index)", expected, t.searchKey(key));
    check(name + " visited", expectedPath, t.path);
}

// 0 to 10 fill the table, 11 must fail, then it must fit once a key is deleted
void testFullTable(int method, string failPath, string reusePath) {
    HashTable t(method);
    bool all = true;
    for (int key = 0; key <= 10; key++)
        if (!t.insertKey(key))
            all = false;
    check("insert 0 to 10", true, all);
    check("stored keys", 11, t.countKeys());
    testInsert(t, 11, false, failPath);
    check("search 99 in full table (index)", -1, t.searchKey(99));
    check("search 99 probes", 11, t.probes);
    check("delete 5", true, t.removeKey(5));
    testInsert(t, 11, true, reusePath);
    check("search 11 (index)", 5, t.searchKey(11));
    check("stored keys", 11, t.countKeys());
    t.display();
}

// ---------------- Tests ----------------

void testChaining() {
    cout << endl << "===== Task 1: Separate chaining (m = 7) =====" << endl;
    vector<vector<int>> table(7);
    int keys[6] = {7, 18, 25, 10, 15, 20};
    for (int i = 0; i < 6; i++) {
        insertKey(table, keys[i]);
        cout << "  insert " << keys[i] << " -> bucket " << keys[i] % 7 << endl;
    }
    cout << "  Before deletion:" << endl;
    displayTable(table);
    check("stored keys", 6, countKeys(table));
    check("bucket 4 (18 and 25 collide)", "18 25", bucketText(table[4]));
    check("bucket 2", "(empty)", bucketText(table[2]));
    check("search 25", true, searchKey(table, 25));
    check("search 99", false, searchKey(table, 99));
    check("remove 25", true, removeKey(table, 25));
    check("search 25 again", false, searchKey(table, 25));
    check("remove 99", false, removeKey(table, 99));
    check("search 18 (same bucket as 25)", true, searchKey(table, 18));
    check("insert -5 (negative key)", false, insertKey(table, -5));
    cout << "  After deletion:" << endl;
    displayTable(table);
    check("stored keys", 5, countKeys(table));
}

void testLinear() {
    cout << endl << "===== Task 2: Linear probing (m = 11) =====" << endl;
    cout << "  -- Empty table --" << endl;
    HashTable t(LINEAR);
    testSearch(t, 5, -1, "5");
    check("delete 5", false, t.removeKey(5));
    check("insert -1 (negative key)", false, t.insertKey(-1));
    check("search -1 (must not match EMPTY)", -1, t.searchKey(-1));

    cout << "  -- Collisions, wraparound and DELETED --" << endl;
    testInsert(t, 10, true, "10");
    testInsert(t, 21, true, "10 0");
    testInsert(t, 32, true, "10 0 1");
    check("delete 21", true, t.removeKey(21));
    t.display();
    testSearch(t, 32, 1, "10 0 1");
    testInsert(t, 43, true, "10 0");
    check("43 reused the deleted slot (index)", 0, t.searchKey(43));
    testSearch(t, 99, -1, "0 1 2");
    t.display();

    cout << "  -- Full table --" << endl;
    testFullTable(LINEAR, "0 1 2 3 4 5 6 7 8 9 10", "0 1 2 3 4 5");
}

/*
    For h = 4 the squares 0, 1, 4, 9, 16, 25, ... mod 11 only give the offsets
    0, 1, 4, 9, 5, 3 and then the same ones in reverse order, because i and 11 - i have
    the same square mod 11. So only 6 of the 11 slots can be reached: 4, 5, 8, 2, 9, 7.
    Slots 0, 1, 3, 6 and 10 stay empty. The first six keys take all the reachable slots,
    so 70 fails even though the table is only 6/11 full.

    After deleting 15, slot 5 is DELETED and not EMPTY. The search for 59 goes past it and
    still finds 59 in slot 7. An insertion can use the slot again, so 70 now goes there.
*/
void testQuadratic() {
    cout << endl << "===== Task 3: Quadratic probing (m = 11) =====" << endl;
    HashTable t(QUADRATIC);
    testInsert(t, 4, true, "4");
    testInsert(t, 15, true, "4 5");
    testInsert(t, 26, true, "4 5 8");
    testInsert(t, 37, true, "4 5 8 2");
    testInsert(t, 48, true, "4 5 8 2 9");
    testInsert(t, 59, true, "4 5 8 2 9 7");
    testInsert(t, 70, false, "4 5 8 2 9 7 7 9 2 8 5");
    t.display();

    bool reached[M] = {false};
    for (int i = 0; i < M; i++)
        reached[probeIndex(QUADRATIC, 70, i)] = true;
    string missed;
    for (int i = 0; i < M; i++)
        if (!reached[i] && t.slot[i] == EMPTY)
            missed += (missed == "" ? "" : " ") + to_string(i);
    check("empty slots 70 never reaches", "0 1 3 6 10", missed);

    check("delete 15", true, t.removeKey(15));
    testSearch(t, 59, 7, "4 5 8 2 9 7");
    testInsert(t, 70, true, "4 5");
    testSearch(t, 81, -1, "4 5 8 2 9 7 7 9 2 8 5");
    t.display();
}

/*
    In Task 3 the key 70 failed after 11 probes. Here it goes in on the 2nd probe, because
    keys with the same h1 = 4 have different steps h2 and leave slot 4 in different directions.

    11 is prime, so a step from 1 to 7 has no common factor with 11. If two attempts i and j
    gave the same slot, (i - j) * h2 would be divisible by 11, which cannot happen when i and j
    are different and both below 11. So the 11 attempts visit 11 different slots.
*/
void testDouble() {
    cout << endl << "===== Task 4: Double hashing (m = 11) =====" << endl;
    HashTable t(DOUBLE_HASH);
    int keys[7] = {4, 15, 26, 37, 48, 59, 70};
    int steps[7] = {3, 6, 2, 5, 1, 4, 7};
    string paths[7] = {"4", "4 10", "4 6", "4 9", "4 5", "4 8", "4 0"};
    for (int i = 0; i < 7; i++) {
        cout << "  key " << keys[i] << ": h1 = " << keys[i] % M << ", h2 = " << stepSize(keys[i]) << endl;
        check("h2", steps[i], stepSize(keys[i]));
        testInsert(t, keys[i], true, paths[i]);
    }
    t.display();

    testSearch(t, 37, 9, "4 9");
    testSearch(t, 81, -1, "4 7");
    check("delete 4", true, t.removeKey(4));
    testSearch(t, 4, -1, "4 7");
    // every other key starts at slot 4, so all these searches cross the DELETED slot
    for (int i = 1; i < 7; i++)
        check("search " + to_string(keys[i]) + " after deleting 4", true, t.searchKey(keys[i]) != -1);
    t.display();

    cout << "  -- Full table --" << endl;
    testFullTable(DOUBLE_HASH, "0 3 6 9 1 4 7 10 2 5 8", "0 3 6 9 1 4 7 10 2 5");
}

// same keys, each table starts empty
void compareProbes() {
    cout << endl << "===== Probes for inserting 4 15 26 37 48 59 70 =====" << endl;
    int keys[7] = {4, 15, 26, 37, 48, 59, 70};
    string names[3] = {"Linear", "Quadratic", "Double hashing"};
    int expected[3] = {28, 32, 13};
    for (int method = LINEAR; method <= DOUBLE_HASH; method++) {
        HashTable t(method);
        int total = 0;
        cout << "  " << names[method - 1] << ":";
        for (int i = 0; i < 7; i++) {
            bool ok = t.insertKey(keys[i]);
            total += t.probes;
            cout << " " << t.probes << (ok ? "" : "(failed)");
        }
        cout << endl;
        check("total probes", expected[method - 1], total);
    }
}

/*
    Review questions

    1. Why continue past DELETED but stop at EMPTY?
       A DELETED slot had a key in it before, so the key I am looking for may have been pushed
       further along the sequence. An EMPTY slot was never used, so the insertion would have put
       the key there. If the search reaches EMPTY the key is not in the table.

    2. Why can quadratic probing fail while linear probing still finds space?
       Linear probing moves one slot at a time, so in m attempts it checks every slot. Quadratic
       probing repeats slots, and with m = 11 it only reaches 6 of them. If those 6 are taken
       it fails even when other slots are empty.

    3. How does the second hash function affect the probe sequence?
       It sets the step size. Keys with the same h1 usually get a different h2, so they follow
       different paths and do not keep colliding with each other. h2 must not be 0, otherwise
       the same slot would be checked every time.

    4. What does load factor measure, and how can it affect search cost?
       alpha = n / m is how full the table is. In chaining it is the average bucket length, so an
       average search takes about 1 + alpha steps. In open addressing it cannot go above 1, and
       the probe sequences get longer as it gets close to 1. DELETED slots are not counted in
       alpha, but searches still have to go past them.

    5. Worst-case search time
       Chaining: O(n), where n is the number of stored keys, when they are all in one bucket.
       Open addressing: O(m), where m is the number of slots, because a search stops after at
       most m attempts.
*/

int main() {
    testChaining();
    testLinear();
    testQuadratic();
    testDouble();
    compareProbes();
    cout << endl << "PASS: " << passed << ", FAIL: " << failed << endl;
    return failed > 0;
}
