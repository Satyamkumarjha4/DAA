#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

// Function to perform insertion sort
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        // Move elements greater than key ahead by one position
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Function to test algorithm correctness with small array
void testInsertionSort() {
    int arr[12];
    int n = 12;

    cout << "Original Unsorted Array: ";
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
        cout << arr[i] << " ";
    }

    insertionSort(arr, n);

    cout << "\nSorted Array:           ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << "\n";
}

// Function to measure time taken for insertion sort
double runExperiment(int n) {
    int *arr = new int[n];
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 10000;

    clock_t start = clock();
    insertionSort(arr, n);
    clock_t end = clock();

    delete[] arr;

    double time_taken_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_taken_ms;
}

int main() {
    srand(time(0));

    cout << "===== Insertion Sort Demonstration =====\n";
    testInsertionSort();

    cout << "\n===== Time Analysis =====\n";
    int inputSizes[] = {1000, 2000, 5000, 10000};
    int numSizes = 4;

    cout << "------------------------------------------------------------------------\n";
    cout << "Input Size |   Time1 (ms) |   Time2 (ms) |   Time3 (ms) |    Mean (ms) |\n";
    cout << "------------------------------------------------------------------------\n";

    for (int i = 0; i < numSizes; ++i) {
        int n = inputSizes[i];
        double t1 = runExperiment(n);
        double t2 = runExperiment(n);
        double t3 = runExperiment(n);
        double mean = (t1 + t2 + t3) / 3.0;

        cout << setw(10) << n << " |"
             << setw(13) << fixed << setprecision(3) << t1 << " |"
             << setw(13) << fixed << setprecision(3) << t2 << " |"
             << setw(13) << fixed << setprecision(3) << t3 << " |"
             << setw(13) << fixed << setprecision(3) << mean << " |\n";
    }

    cout << "------------------------------------------------------------------------\n";

    cout << "\nExpected Time Complexity: O(n^2)\n";
    return 0;
}
