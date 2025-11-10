#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

// Function to perform the sum of elements and return time in milliseconds
double runExperiment(int n) {
    int *arr = new int[n];
    for (int i = 0; i < n; ++i)
        arr[i] = rand() % int(n/10);  // Random numbers between 0-999

    clock_t start = clock();

    long long sum = 0;
    for (int i = 0; i < n; ++i)
        sum += arr[i];

    clock_t end = clock();

    delete[] arr;

    double time_taken_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_taken_ms;
}

int main() {
    srand(time(0));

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
    return 0;
}
