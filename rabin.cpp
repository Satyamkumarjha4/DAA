#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <iomanip>
using namespace std;

#define d 256
#define q 101

vector<int> rabinKarp(string text, string pattern) {
    int n = text.length();
    int m = pattern.length();
    vector<int> matches;

    int h = 1;
    for (int i = 0; i < m - 1; i++)
        h = (h * d) % q;

    int p = 0, t = 0;

    for (int i = 0; i < m; i++) {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }

    for (int i = 0; i <= n - m; i++) {
        if (p == t) {
            bool match = true;
            for (int j = 0; j < m; j++) {
                if (text[i + j] != pattern[j]) {
                    match = false;
                    break;
                }
            }
            if (match)
                matches.push_back(i);
        }

        if (i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;
            if (t < 0)
                t += q;
        }
    }

    return matches;
}

string generateRandomText(int len) {
    string s = "";
    for (int i = 0; i < len; i++)
        s += char('a' + rand() % 26);
    return s;
}

double runExperiment(int patternSize) {
    string text = generateRandomText(10000);
    string pattern = generateRandomText(patternSize);

    clock_t start = clock();
    rabinKarp(text, pattern);
    clock_t end = clock();

    return double(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

int main() {
    srand(time(0));

    cout << "=== RABIN–KARP DEMONSTRATION ===\n";

    string demoText = "abcaabcaabcaaabcaabcabbcaaacabcabca";
    string demoPattern = "abca";

    cout << "Text  (100 chars):\n" << demoText << "\n\n";
    cout << "Pattern (6 chars): " << demoPattern << "\n";

    vector<int> matches = rabinKarp(demoText, demoPattern);

    cout << "Matches found at positions: ";
    if (matches.empty())
        cout << "None";
    else
        for (int pos : matches) cout << pos << " ";
    cout << "\n\n";

    cout << "=== TIME ANALYSIS (in milliseconds) ===\n";

    int patternSizes[] = {1000, 2000, 5000, 10000};
    int numSizes = 4;

    cout << "--------------------------------------------------------------------\n";
    cout << " Pattern Size |   Time1 (ms) |   Time2 (ms) |   Time3 (ms) | Mean (ms)\n";
    cout << "--------------------------------------------------------------------\n";

    for (int i = 0; i < numSizes; i++) {
        int p = patternSizes[i];

        double t1 = runExperiment(p);
        double t2 = runExperiment(p);
        double t3 = runExperiment(p);

        double mean = (t1 + t2 + t3) / 3.0;

        cout << setw(12) << p << " |"
             << setw(13) << fixed << setprecision(3) << t1 << " |"
             << setw(13) << fixed << setprecision(3) << t2 << " |"
             << setw(13) << fixed << setprecision(3) << t3 << " |"
             << setw(10) << fixed << setprecision(3) << mean << "\n";
    }

    cout << "--------------------------------------------------------------------\n";

    return 0;
}
