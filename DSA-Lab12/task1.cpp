
#include <iostream>
using namespace std;

long long comparisons = 0, swaps = 0;

void printArray(int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "}";
}

void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) dest[i] = src[i];
}

void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swaps++;
            }
        }
        cout << "  Pass " << pass + 1 << ": "; printArray(arr, n); cout << "\n";
    }
}

void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swaps++;
                swapped = true;
            }
        }
        cout << "  Pass " << pass + 1 << ": "; printArray(arr, n); cout << "\n";
        if (!swapped) break;
    }
}

int main() {
    int n;
    int arr[100], temp[100];

    cout << "Enter number of elements (0 to 100): ";
    cin >> n;
    if (n < 0 || n > 100) { cout << "Invalid size.\n"; return 0; }

    cout << "Enter " << n << " integers: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    cout << "\nOriginal array: "; printArray(arr, n); cout << "\n";

    cout << "\nNormal Bubble Sort\n";
    copyArray(arr, temp, n); comparisons = 0; swaps = 0;
    bubbleSort(temp, n);
    cout << "Sorted: "; printArray(temp, n);
    cout << "\nComparisons = " << comparisons << ", Swaps = " << swaps << "\n";

    cout << "\nOptimized Bubble Sort\n";
    copyArray(arr, temp, n); comparisons = 0; swaps = 0;
    bubbleSortOptimized(temp, n);
    cout << "Sorted: "; printArray(temp, n);
    cout << "\nComparisons = " << comparisons << ", Swaps = " << swaps << "\n";

    return 0;
}