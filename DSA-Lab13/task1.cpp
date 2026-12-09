#include <iostream>
#include <cstdlib>   // rand(), srand()
#include <ctime>     // clock()
using namespace std;

struct Student {
    int id;
    int marks;
};

//helper: print an array of students
void printStudents(Student arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "(ID " << arr[i].id << ", " << arr[i].marks << ")  ";
        if ((i + 1) % 5 == 0) cout << endl;
    }
    if (n % 5 != 0) cout << endl;
}

//helper: print an int array
void printCount(int count[], int k) {
    for (int i = 0; i < k; i++) cout << count[i] << " ";
    cout << endl;
}

//helper: check ascending order 
bool isSorted(Student arr[], int n) {
    for (int i = 1; i < n; i++)
        if (arr[i - 1].marks > arr[i].marks) return false;
    return true;
}

//COUNTING SORT 
// show = true  -> print count[] before and after prefix sums
// show = false -> silent (used for benchmark / big ranges)
void countingSort(Student arr[], int n, bool show) {
    // Edge case: nothing to sort
    if (n <= 1) return;

    // Step 1: find the range
    int minVal = arr[0].marks;
    int maxVal = arr[0].marks;
    for (int i = 1; i < n; i++) {
        if (arr[i].marks < minVal) minVal = arr[i].marks;
        if (arr[i].marks > maxVal) maxVal = arr[i].marks;
    }
    int k = maxVal - minVal + 1;

    // Warning for a very large range
    if (k > 10 * n) {
        cout << "WARNING: range k = " << k << " is much larger than n = " << n
             << ". Counting sort wastes memory here!" << endl;
    }

    // Step 2: allocate arrays (count starts at zero because of "()")
    int* count = new int[k]();
    Student* output = new Student[n];

    // Step 3: count how many times each mark occurs
    for (int i = 0; i < n; i++)
        count[arr[i].marks - minVal]++;

    if (show) {
        cout << "count[] BEFORE prefix sums (index 0 means mark " << minVal << "):" << endl;
        printCount(count, k);
    }

    // Step 4: prefix sums -> count[i] = number of elements <= (i + minVal)
    for (int i = 1; i < k; i++)
        count[i] += count[i - 1];

    if (show) {
        cout << "count[] AFTER prefix sums:" << endl;
        printCount(count, k);
    }

    // Step 5: place elements from RIGHT to LEFT (keeps equal keys in order)
    for (int i = n - 1; i >= 0; i--) {
        int index = arr[i].marks - minVal;
        count[index]--;
        output[count[index]] = arr[i];
    }

    // Step 6: copy back and free memory
    for (int i = 0; i < n; i++)
        arr[i] = output[i];

    delete[] count;
    delete[] output;
}

//INSERTION SORT (for the benchmark)
void insertionSort(Student arr[], int n) {
    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].marks > key.marks) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
   
    // PART A: 24 records, marks from -50 to +150
    // IDs 101..105 all have marks = 40  (stability test)

    cout << "PART A: Main test (24 records)" << endl;
    Student students[24] = {
        {101, 40}, {102, -20}, {103, 150}, {104, 40}, {105, 0},
        {106, -50}, {107, 40}, {108, 75}, {109, -20}, {110, 40},
        {111, 120}, {112, 40}, {113, 15}, {114, -5}, {115, 90},
        {116, 150}, {117, -50}, {118, 60}, {119, 0}, {120, 33},
        {121, 99}, {122, -12}, {123, 5}, {124, 110}
    };
    int n = 24;

    cout << "\nInput records:" << endl;
    printStudents(students, n);

    cout << endl;
    countingSort(students, n, true);

    cout << "\nSorted records (ascending by marks):" << endl;
    printStudents(students, n);
    cout << "isSorted check: " << (isSorted(students, n) ? "PASS" : "FAIL") << endl;

    
    // PART B: Stability test - IDs with marks = 40
    // original order of IDs was 101, 104, 107, 110, 112
    
    cout << "\nPART B: Stability test" << endl;
    cout << "Original ID order for marks = 40 : 101 104 107 110 112" << endl;
    cout << "ID order after sorting           : ";
    int expected[5] = {101, 104, 107, 110, 112};
    int pos = 0;
    bool stable = true;
    for (int i = 0; i < n; i++) {
        if (students[i].marks == 40) {
            cout << students[i].id << " ";
            if (students[i].id != expected[pos]) stable = false;
            pos++;
        }
    }
    cout << endl;
    cout << "Stability: " << (stable ? "PASS (order unchanged)" : "FAIL") << endl;

    
    // PART C: Edge cases
    
    cout << "\nPART C: Edge cases " << endl;

    // 1) empty array
    Student empty[1];
    countingSort(empty, 0, false);
    cout << "1) Empty array        : handled, nothing to sort -> PASS" << endl;

    // 2) single element
    Student one[1] = {{1, 77}};
    countingSort(one, 1, false);
    cout << "2) Single element     : (ID " << one[0].id << ", " << one[0].marks << ") -> PASS" << endl;

    // 3) all elements equal
    Student same[6] = {{1, 10}, {2, 10}, {3, 10}, {4, 10}, {5, 10}, {6, 10}};
    countingSort(same, 6, false);
    cout << "3) All equal          : IDs after sort = ";
    bool okSame = true;
    for (int i = 0; i < 6; i++) {
        cout << same[i].id << " ";
        if (same[i].id != i + 1) okSame = false;
    }
    cout << (okSame ? "-> PASS (order kept)" : "-> FAIL") << endl;

    // 4) very large range: -1,000,000 to 1,000,000
    Student wide[5] = {{1, 1000000}, {2, -1000000}, {3, 0}, {4, 500}, {5, -999}};
    cout << "4) Very large range   : ";
    countingSort(wide, 5, false);
    cout << "   Result: ";
    for (int i = 0; i < 5; i++) cout << wide[i].marks << " ";
    cout << (isSorted(wide, 5) ? "-> PASS" : "-> FAIL") << endl;

    
    // PART D: Benchmark  (counting sort vs insertion sort)
    // marks are random in range -50..150
  
    cout << "\nPART D: Benchmark " << endl;
    srand(42);
    int sizes[3] = {1000, 10000, 100000};

    cout << "n\t\tCounting Sort (ms)\tInsertion Sort (ms)" << endl;
    for (int s = 0; s < 3; s++) {
        int size = sizes[s];
        Student* a = new Student[size];
        Student* b = new Student[size];
        for (int i = 0; i < size; i++) {
            a[i].id = i + 1;
            a[i].marks = rand() % 201 - 50;   // -50 .. 150
            b[i] = a[i];                      // same data for both sorts
        }

        // counting sort is very fast, so repeat it 100 times and average
        int repeat = 100;
        clock_t start = clock();
        for (int r = 0; r < repeat; r++) {
            Student* temp = new Student[size];
            for (int i = 0; i < size; i++) temp[i] = a[i];
            countingSort(temp, size, false);
            if (r == repeat - 1)
                for (int i = 0; i < size; i++) a[i] = temp[i];
            delete[] temp;
        }
        clock_t end = clock();
        double countingMs = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC / repeat;

        start = clock();
        insertionSort(b, size);
        end = clock();
        double insertionMs = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

        cout << size << "\t\t" << countingMs << "\t\t\t" << insertionMs;
        cout << "\t[" << (isSorted(a, size) && isSorted(b, size) ? "PASS" : "FAIL") << "]" << endl;

        delete[] a;
        delete[] b;
    }
    return 0;
}