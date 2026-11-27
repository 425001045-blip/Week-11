#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void bubbleSort(vector<int>& a, int& cmp, int& swaps) {
    cmp = 0;
    swaps = 0;
    if (a.size() <= 1) return;

    for (size_t i = 0; i < a.size() - 1; ++i) {
        bool swapped = false;
        for (size_t j = 0; j < a.size() - 1 - i; ++j) {
            cmp++;
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(vector<int>& a, int& cmp, int& swaps) {
    cmp = 0;
    swaps = 0;
    if (a.size() <= 1) return;

    for (size_t i = 0; i < a.size() - 1; ++i) {
        size_t minIdx = i;
        for (size_t j = i + 1; j < a.size(); ++j) {
            cmp++;
            if (a[j] < a[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swap(a[i], a[minIdx]);
            swaps++;
        }
    }
}

void insertionSort(vector<int>& a, int& cmp, int& shifts, int& swaps) {
    cmp = 0;
    shifts = 0;
    swaps = 0;
    if (a.size() <= 1) return;

    for (size_t i = 1; i < a.size(); ++i) {
        int key = a[i];
        size_t j = i;
        while (j > 0) {
            cmp++;
            if (a[j - 1] > key) {
                a[j] = a[j - 1];
                shifts++;
                j--;
            } else {
                break;
            }
        }
        a[j] = key;
    }
}

void printVec(const vector<int>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    cout << "]";
}

void runCase(const string& label, const vector<int>& base) {
    vector<int> expected = base;
    sort(expected.begin(), expected.end());

    cout << "\n=== " << label << " ===\n";

    vector<int> v1 = base;
    int c1 = 0, s1 = 0;
    bubbleSort(v1, c1, s1);
    cout << "Bubble    | cmp: " << c1 << " | swaps: " << s1
         << " | ok: " << (v1 == expected ? "YES" : "NO") << " | ";
    printVec(v1);
    cout << "\n";

    vector<int> v2 = base;
    int c2 = 0, s2 = 0;
    selectionSort(v2, c2, s2);
    cout << "Selection | cmp: " << c2 << " | swaps: " << s2
         << " | ok: " << (v2 == expected ? "YES" : "NO") << " | ";
    printVec(v2);
    cout << "\n";

    vector<int> v3 = base;
    int c3 = 0, sh3 = 0, sw3 = 0;
    insertionSort(v3, c3, sh3, sw3);
    cout << "Insertion | cmp: " << c3 << " | shifts: " << sh3
         << " | swaps: " << sw3 << " | ok: " << (v3 == expected ? "YES" : "NO") << " | ";
    printVec(v3);
    cout << "\n";
}

int main() {
   vector<int> randomVec = {53, 17, 25, 47, 21, 40, 27, 37, 45, 31};
    vector<int> sortedVec = {17, 21, 25, 27, 31, 37, 40, 45, 47, 53};
    vector<int> reverseVec = {53, 47, 45, 40, 37, 31, 27, 25, 21, 17};
    vector<int> nearlyVec = {17, 21, 25, 27, 37, 31, 40, 45, 47, 53};
    vector<int> dupVec = {53, 17, 31, 17, 53, 31, 17, 53, 31, 17};

    runCase("Random order", randomVec);
    runCase("Already sorted", sortedVec);
    runCase("Reverse sorted", reverseVec);
    runCase("Nearly sorted", nearlyVec);
    runCase("Duplicate heavy", dupVec);

    runCase("Empty edge case", {});
    runCase("Single-element edge case", {7});

    return 0;
}

