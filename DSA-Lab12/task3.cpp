
#include <iostream>
using namespace std;

long long comparisons = 0, shifts = 0;

void printArray(int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "}";
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        long long shiftsBefore = shifts;

        while (j >= 0) {                  // check j >= 0 before arr[j]
            comparisons++;
            if (arr[j] > key) {           // '>' keeps equal keys in order (stable)
                arr[j + 1] = arr[j];      // shift right
                shifts++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;                 // place key in the gap

        cout << "  i=" << i << " key=" << key
             << " shifted=" << (shifts - shiftsBefore) << " -> ";
        printArray(arr, n); cout << "\n";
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

    insertionSort(arr, n);

    cout << "\nSorted: "; printArray(arr, n);
    cout << "\nComparisons = " << comparisons << ", Shifts = " << shifts << "\n";

    return 0;
}