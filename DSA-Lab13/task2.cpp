#include <iostream>
#include <cstdlib>   // rand(), srand()
#include <ctime>     // clock()
using namespace std;

//helpers
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}

bool isSorted(int arr[], int n) {
    for (int i = 1; i < n; i++)
        if (arr[i - 1] > arr[i]) return false;
    return true;
}

void showResult(const char* name, bool ok) {
    cout << "[" << (ok ? "PASS" : "FAIL") << "] " << name << endl;
}


// STEP 1: countingByDigit  (stable counting sort on one digit)
// digit = (arr[i] / exp) % base   (exp is long long so it cannot overflow)

void countingByDigit(int arr[], int n, long long exp, int base) {
    int* count = new int[base]();
    int* output = new int[n];

    // count each digit
    for (int i = 0; i < n; i++) {
        int digit = (arr[i] / exp) % base;
        count[digit]++;
    }
    // prefix sums
    for (int i = 1; i < base; i++)
        count[i] += count[i - 1];
    // place from right to left (stable)
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % base;
        count[digit]--;
        output[count[digit]] = arr[i];
    }
    // copy back
    for (int i = 0; i < n; i++) arr[i] = output[i];

    delete[] count;
    delete[] output;
}


// STEP 2: Base-10 radix sort for NON-NEGATIVE numbers
// passes = number of digit passes done
// show   = print array after each pass

int radixSort10(int arr[], int n, bool show) {
    if (n <= 1) return 0;
    int maxVal = arr[0];
    for (int i = 1; i < n; i++)
        if (arr[i] > maxVal) maxVal = arr[i];

    int passes = 0;
    for (long long exp = 1; maxVal / exp > 0; exp *= 10) {
        countingByDigit(arr, n, exp, 10);
        passes++;
        if (show) {
            cout << "  After pass " << passes << " (exp = " << exp << "): ";
            printArray(arr, n);
        }
    }
    return passes;
}


// STEP 3: Radix sort that also handles NEGATIVE numbers
// split -> sort |negatives| -> reverse -> restore sign -> join

void radixSortWithNegatives(int arr[], int n, bool show) {
    int* neg = new int[n];
    int* pos = new int[n];
    int negCount = 0, posCount = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] < 0) neg[negCount++] = -arr[i];   // store absolute value
        else            pos[posCount++] = arr[i];
    }

    if (show) cout << " Negatives (absolute values) sorted:" << endl;
    radixSort10(neg, negCount, show);
    if (show) cout << " Non-negatives sorted:" << endl;
    radixSort10(pos, posCount, show);

    int index = 0;
    // reverse the sorted absolute values and restore the sign
    for (int i = negCount - 1; i >= 0; i--)
        arr[index++] = -neg[i];
    for (int i = 0; i < posCount; i++)
        arr[index++] = pos[i];

    delete[] neg;
    delete[] pos;
}


// STEP 4: Base-256 radix sort (exactly 4 passes, handles negatives)
// flip sign bit -> sort as unsigned by bytes -> flip back

int radixSort256(int arr[], int n) {
    unsigned int* a = new unsigned int[n];
    unsigned int* output = new unsigned int[n];

    // flip the sign bit so negatives come before positives
    for (int i = 0; i < n; i++)
        a[i] = (unsigned int)arr[i] ^ 0x80000000u;

    int passes = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        int count[256] = {0};
        for (int i = 0; i < n; i++)
            count[(a[i] >> shift) & 255]++;
        for (int i = 1; i < 256; i++)
            count[i] += count[i - 1];
        for (int i = n - 1; i >= 0; i--) {
            int digit = (a[i] >> shift) & 255;
            count[digit]--;
            output[count[digit]] = a[i];
        }
        for (int i = 0; i < n; i++) a[i] = output[i];
        passes++;
    }

    // flip the sign bit back
    for (int i = 0; i < n; i++)
        arr[i] = (int)(a[i] ^ 0x80000000u);

    delete[] a;
    delete[] output;
    return passes;
}


// Quick sort (Lomuto, last element pivot)  from Lab 12

int partitionLomuto(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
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
        int p = partitionLomuto(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}


// STEP 6: Multi-key date sorting (day -> month -> year)

struct Date {
    int d, m, y;
};

// stable counting sort on ONE field of the date
// field: 1 = day, 2 = month, 3 = year
void countingByField(Date arr[], int n, int field) {
    int minVal, maxVal;
    // find range of the chosen field
    for (int i = 0; i < n; i++) {
        int v = (field == 1) ? arr[i].d : (field == 2) ? arr[i].m : arr[i].y;
        if (i == 0 || v < minVal) minVal = v;
        if (i == 0 || v > maxVal) maxVal = v;
    }
    int k = maxVal - minVal + 1;
    int* count = new int[k]();
    Date* output = new Date[n];

    for (int i = 0; i < n; i++) {
        int v = (field == 1) ? arr[i].d : (field == 2) ? arr[i].m : arr[i].y;
        count[v - minVal]++;
    }
    for (int i = 1; i < k; i++) count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--) {
        int v = (field == 1) ? arr[i].d : (field == 2) ? arr[i].m : arr[i].y;
        count[v - minVal]--;
        output[count[v - minVal]] = arr[i];
    }
    for (int i = 0; i < n; i++) arr[i] = output[i];
    delete[] count;
    delete[] output;
}

void printDates(Date arr[], int n) {
    for (int i = 0; i < n; i++) {
        if (arr[i].d < 10) cout << "0";
        cout << arr[i].d << "/";
        if (arr[i].m < 10) cout << "0";
        cout << arr[i].m << "/" << arr[i].y << "  ";
        if ((i + 1) % 5 == 0) cout << endl;
    }
    if (n % 5 != 0) cout << endl;
}

// STEP 7: verification for dates (compare year, then month, then day)
bool datesSorted(Date arr[], int n) {
    for (int i = 1; i < n; i++) {
        Date a = arr[i - 1], b = arr[i];
        if (a.y > b.y) return false;
        if (a.y == b.y && a.m > b.m) return false;
        if (a.y == b.y && a.m == b.m && a.d > b.d) return false;
    }
    return true;
}


// MAIN

int main() {
    //Test 1: base-10, non-negative 
    cout << " TEST 1: Base-10 radix sort (non-negative)" << endl;
    int t1[8] = {170, 45, 75, 90, 802, 24, 2, 66};
    cout << "Input: ";
    printArray(t1, 8);
    radixSort10(t1, 8, true);
    cout << "Final: ";
    printArray(t1, 8);
    showResult("Base-10 non-negative test", isSorted(t1, 8));

    //Test 2: negative numbers 
    cout << "\nTEST 2: Negative numbers" << endl;
    int t2[9] = {170, -45, 75, -90, 802, 24, -2, 66, 0};
    cout << "Input: ";
    printArray(t2, 9);
    radixSortWithNegatives(t2, 9, true);
    cout << "Final: ";
    printArray(t2, 9);
    showResult("Negative number test", isSorted(t2, 9));

    //Test 3: base-256 
    cout << "\nTEST 3: Base-256 radix sort" << endl;
    int t3[9] = {170, -45, 75, -90, 802, 24, -2, 66, 0};
    cout << "Input: ";
    printArray(t3, 9);
    int p256 = radixSort256(t3, 9);
    cout << "Final: ";
    printArray(t3, 9);
    cout << "Passes used: " << p256 << endl;
    showResult("Base-256 test (with negatives)", isSorted(t3, 9));

    //Test 4: comparison on n = 100000
    cout << "\nTEST 4: Comparison (n = 100000)" << endl;
    srand(7);
    int n = 100000;
    int* original = new int[n];
    for (int i = 0; i < n; i++) {
        // random 32-bit-ish integers, both positive and negative
        int r = ((rand() & 0x7FFF) << 16) | (rand() & 0xFFFF);   // 0 .. 2^31-1
        original[i] = (rand() % 2 == 0) ? r : -r;
    }

    int* a = new int[n];
    int* b = new int[n];
    int* c = new int[n];
    int repeat = 10;
    clock_t start, end;

    // base 10 (with negatives)
    start = clock();
    for (int r = 0; r < repeat; r++) {
        for (int i = 0; i < n; i++) a[i] = original[i];
        radixSortWithNegatives(a, n, false);
    }
    end = clock();
    double time10 = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC / repeat;

    // pass count for base 10 = digits of the largest absolute value
    int maxAbs = 0;
    for (int i = 0; i < n; i++) {
        int v = original[i] < 0 ? -original[i] : original[i];
        if (v > maxAbs) maxAbs = v;
    }
    int passes10 = 0;
    for (long long e = 1; maxAbs / e > 0; e *= 10) passes10++;

    // base 256
    start = clock();
    for (int r = 0; r < repeat; r++) {
        for (int i = 0; i < n; i++) b[i] = original[i];
        radixSort256(b, n);
    }
    end = clock();
    double time256 = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC / repeat;

    // quick sort
    start = clock();
    for (int r = 0; r < repeat; r++) {
        for (int i = 0; i < n; i++) c[i] = original[i];
        quickSort(c, 0, n - 1);
    }
    end = clock();
    double timeQuick = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC / repeat;

    cout << "Algorithm\tPasses\tTime (ms)" << endl;
    cout << "Base 10\t\t" << passes10 << "\t" << time10 << endl;
    cout << "Base 256\t4\t" << time256 << endl;
    cout << "Quick sort\t-\t" << timeQuick << endl;
    showResult("Base 10 sorted result", isSorted(a, n));
    showResult("Base 256 sorted result", isSorted(b, n));
    showResult("Quick sort sorted result", isSorted(c, n));

    // all three must give the same answer
    bool same = true;
    for (int i = 0; i < n; i++)
        if (a[i] != b[i] || b[i] != c[i]) same = false;
    showResult("All three algorithms give identical output", same);

    delete[] original; delete[] a; delete[] b; delete[] c;

    //Test 5: date sorting 
    cout << "\nTEST 5: Date sorting (DD/MM/YYYY)" << endl;
    Date dates[16] = {
        {15, 8, 2021}, {3, 1, 2020}, {25, 12, 2019}, {3, 1, 2021},
        {9, 5, 2020},  {15, 8, 2020}, {31, 12, 2020}, {1, 1, 2019},
        {14, 2, 2022}, {28, 2, 2020}, {5, 11, 2018},  {5, 11, 2021},
        {20, 6, 2019}, {10, 10, 2022}, {1, 3, 2020},  {12, 7, 2018}
    };
    int dn = 16;
    cout << "Input dates:" << endl;
    printDates(dates, dn);

    countingByField(dates, dn, 1);       // pass 1: day
    cout << "\nAfter sorting by DAY:" << endl;
    printDates(dates, dn);

    countingByField(dates, dn, 2);       // pass 2: month
    cout << "\nAfter sorting by MONTH:" << endl;
    printDates(dates, dn);

    countingByField(dates, dn, 3);       // pass 3: year
    cout << "\nAfter sorting by YEAR (final):" << endl;
    printDates(dates, dn);
    showResult("Date sorting", datesSorted(dates, dn));

    //Test 6: extra PASS/FAIL checks
    cout << "\nTEST 6: Extra verification cases " << endl;
    int e1[1] = {5};
    radixSort256(e1, 1);
    showResult("Single element (base 256)", isSorted(e1, 1));

    int e2[6] = {7, 7, 7, 7, 7, 7};
    radixSort256(e2, 6);
    showResult("All equal (base 256)", isSorted(e2, 6));

    int e3[6] = {9, 8, 7, 6, 5, 4};
    radixSort10(e3, 6, false);
    showResult("Reverse order (base 10)", isSorted(e3, 6));

    int e4[6] = {2147483647, -2147483647 - 1, 0, -1, 1, 65536};
    radixSort256(e4, 6);
    showResult("Extreme int values (base 256)", isSorted(e4, 6));

    return 0;
}