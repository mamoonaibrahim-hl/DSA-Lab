#include <iostream>
using namespace std;

long long comparisons = 0;
int totalN = 0;                           // array size, used only for printing

void printArray(int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        cout << arr[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "}";
}

// prints the array with [ ] around the pivot position
void printArrayMark(int arr[], int n, int mark) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        if (i == mark) cout << "[" << arr[i] << "]";
        else           cout << arr[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "}";
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        comparisons++;                    // arr[j] vs pivot
        if (arr[j] <= pivot) {
            i++;
            int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
        }
    }
    int t = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = t;
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);

        cout << "  pivot=" << arr[p] << " at index " << p << "  ";
        printArrayMark(arr, totalN, p);
        cout << "  left=";
        if (low <= p - 1) cout << "[" << low << ".." << p - 1 << "]"; else cout << "empty";
        cout << " right=";
        if (p + 1 <= high) cout << "[" << p + 1 << ".." << high << "]"; else cout << "empty";
        cout << "\n";

        quickSort(arr, low, p - 1);       // pivot excluded
        quickSort(arr, p + 1, high);      // pivot excluded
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

    totalN = n;
    cout << "\nOriginal array: "; printArray(arr, n); cout << "\n\n";

    quickSort(arr, 0, n - 1);

    cout << "\nSorted: "; printArray(arr, n);
    cout << "\nComparisons = " << comparisons << "\n";

    return 0;
}