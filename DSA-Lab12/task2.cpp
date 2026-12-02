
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

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        if (minIndex != i) {
            int t = arr[i]; arr[i] = arr[minIndex]; arr[minIndex] = t;
            swaps++;
        }
        cout << "  Pass " << i + 1 << ": "; printArray(arr, n); cout << "\n";
    }
}

int main() {
    int n;
    int arr[100];

    cout << "Enter number of elements (0 to 100): ";
    cin >> n;
    if (n < 0 || n > 100) { cout << "Invalid size.\n"; return 0; }

    cout << "Enter " << n << " integers: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    cout << "\nOriginal array: "; printArray(arr, n); cout << "\n\n";

    selectionSort(arr, n);

    cout << "\nSorted: "; printArray(arr, n);
    cout << "\nComparisons = " << comparisons << ", Swaps = " << swaps << "\n";

    return 0;
}