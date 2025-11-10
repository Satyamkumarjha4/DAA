#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <chrono>   // for high-resolution timing

using namespace std;
using namespace std::chrono;

int binarySearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == key)
            return mid;
        else if (arr[mid] > key)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return -1;
}

double runExperiment(int n) {
    int *arr = new int[n];
    for (int i = 0; i < n; ++i)
        arr[i] = rand() % (n * 10);

    sort(arr, arr + n);
    int key = rand() % (n * 10);

    auto start = high_resolution_clock::now();
    binarySearch(arr, n, key);
    auto end = high_resolution_clock::now();

    delete[] arr;

    // Duration in nanoseconds
    double time_taken_ns = duration_cast<nanoseconds>(end - start).count();
    return time_taken_ns;
}

int main() {
    srand(time(0));

    cout << "=== BINARY SEARCH DEMONSTRATION ===\n";
    int demoArr[12];
    int n_demo = 12;

    cout << "Unsorted array: ";
    for (int i = 0; i < n_demo; ++i) {
        demoArr[i] = rand() % 50;
        cout << demoArr[i] << " ";
    }
    cout << endl;

    sort(demoArr, demoArr + n_demo);
    cout << "Sorted array:   ";
    for (int i = 0; i < n_demo; ++i)
        cout << demoArr[i] << " ";
    cout << endl;

    int key;
    cout << "Enter element to search: ";
    cin >> key;

    int result = binarySearch(demoArr, n_demo, key);
    if (result != -1)
        cout << "Element found at position: " << result + 1 << endl;
    else
        cout << "Element not found.\n";

    cout << "\n=== TIME ANALYSIS (in nanoseconds) ===\n";
    int inputSizes[] = {1000, 2000, 5000, 10000};
    int numSizes = 4;

    cout << "------------------------------------------------------------------------\n";
    cout << "Input Size |   Time1 (ns) |   Time2 (ns) |   Time3 (ns) |    Mean (ns) |\n";
    cout << "------------------------------------------------------------------------\n";

    for (int i = 0; i < numSizes; ++i) {
        int n = inputSizes[i];
        double t1 = runExperiment(n);
        double t2 = runExperiment(n);
        double t3 = runExperiment(n);
        double mean = (t1 + t2 + t3) / 3.0;

        cout << setw(10) << n << " |"
             << setw(13) << fixed << setprecision(0) << t1 << " |"
             << setw(13) << fixed << setprecision(0) << t2 << " |"
             << setw(13) << fixed << setprecision(0) << t3 << " |"
             << setw(13) << fixed << setprecision(0) << mean << " |\n";
    }

    cout << "------------------------------------------------------------------------\n";

    cout << "\nExpected Time Complexity: O(log n)\n";
    return 0;
}
