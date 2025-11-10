#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
}

void testBubbleSort() {
    int n = 12;
    int arr[n];
    cout << "Original Unsorted Array: ";
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
        cout << arr[i] << " ";
    }

    bubbleSort(arr, n);

    cout << "\nSorted Array:           ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << "\n";
}

double runExperiment(int n) {
    int *arr = new int[n];
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 10000;

    clock_t start = clock();
    bubbleSort(arr, n);
    clock_t end = clock();

    delete[] arr;

    double time_taken_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_taken_ms;
}

int main() {
    srand(time(0));

    cout << "===== Bubble Sort Demonstration =====\n";
    testBubbleSort();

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
    cout << "Best Case (Already Sorted): O(n)\n";

    return 0;
}
