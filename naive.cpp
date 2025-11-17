#include <iostream>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <iomanip>

using namespace std;

vector<int> naiveMatch(string text, string pattern) {
    int n = text.size();
    int m = pattern.size();
    vector<int> positions;

    for (int i = 0; i <= n - m; i++) {
        int j;
        for (j = 0; j < m; j++) {
            if (text[i + j] != pattern[j])
                break;
        }
        if (j == m)
            positions.push_back(i);
    }
    return positions;
}

double runExperiment(int textLength, int patternLength) {
    string text, pattern;

    for (int i = 0; i < textLength; i++)
        text += 'a' + rand() % 26;

    for (int i = 0; i < patternLength; i++)
        pattern += 'a' + rand() % 26;

    clock_t start = clock();
    naiveMatch(text, pattern);
    clock_t end = clock();

    double time_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_ms;
}

int main() {
    srand(time(0));

    cout << "=== NAIVE STRING MATCHING DEMONSTRATION ===\n";

    string demoText = "abcaabcaabcaaabcaabcabbcaaacabcabca";
    string demoPattern = "abca";

    cout << "Text:    " << demoText << endl;
    cout << "Pattern: " << demoPattern << endl;

    vector<int> pos = naiveMatch(demoText, demoPattern);

    cout << "Pattern found at positions: ";
    if (pos.empty())
        cout << "Not found";
    else
        for (int p : pos) cout << p << " ";
    cout << "\n\n";

    cout << "=== TIME ANALYSIS (in milliseconds) ===\n";

    int textSizes[] = {1000, 2000, 5000, 10000};
    int patternSize = 5;
    int numSizes = 4;

    cout << "--------------------------------------------------------------------\n";
    cout << " Text Size |  Time1 (ms) |  Time2 (ms) |  Time3 (ms) |   Mean (ms)\n";
    cout << "--------------------------------------------------------------------\n";

    for (int i = 0; i < numSizes; i++) {
        int n = textSizes[i];

        double t1 = runExperiment(n, patternSize);
        double t2 = runExperiment(n, patternSize);
        double t3 = runExperiment(n, patternSize);

        double mean = (t1 + t2 + t3) / 3.0;

        cout << setw(10) << n << " |"
             << setw(12) << fixed << setprecision(3) << t1 << " |"
             << setw(12) << fixed << setprecision(3) << t2 << " |"
             << setw(12) << fixed << setprecision(3) << t3 << " |"
             << setw(12) << fixed << setprecision(3) << mean << "\n";
    }

    cout << "--------------------------------------------------------------------\n";

    return 0;
}
