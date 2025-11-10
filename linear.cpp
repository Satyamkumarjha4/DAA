#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

int linearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; ++i)
        if (arr[i] == key)
            return i;
    return -1;
}

double runExperiment(int n) {
    int *arr = new int[n];
    for (int i = 0; i < n; ++i)
        arr[i] = rand() % (n * 10);

    int key = rand() % (n * 10);

    clock_t start = clock();
    linearSearch(arr, n, key);
    clock_t end = clock();

    delete[] arr;

    double time_taken_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_taken_ms;
}

int main() {
    srand(time(0));

    cout << "=== LINEAR SEARCH DEMONSTRATION ===\n";
    int demoArr[12];
    int n_demo = 12;
    cout << "Array elements: ";
    for (int i = 0; i < n_demo; ++i) {
        demoArr[i] = rand() % 50;
        cout << demoArr[i] << " ";
    }
    cout << endl;

    int key;
    cout << "Enter element to search: ";
    cin >> key;

    int result = linearSearch(demoArr, n_demo, key);
    if (result != -1)
        cout << "Element found at position: " << result + 1 << endl;
    else
        cout << "Element not found.\n";

    cout << "\n=== TIME ANALYSIS (in milliseconds) ===\n";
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

    cout << "\nExpected Time Complexity: O(n)\n";
    return 0;
}
