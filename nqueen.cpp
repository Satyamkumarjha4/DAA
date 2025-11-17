#include <bits/stdc++.h>
using namespace std;

vector<int> solution_pos;

bool placeQueenFirstSolution(int N, int row,
                             vector<int>& pos,
                             vector<char>& colUsed,
                             vector<char>& diag1,
                             vector<char>& diag2,
                             mt19937 &rng) {
    if (row == N) {
        solution_pos = pos;
        return true;
    }

    vector<int> cols(N);
    for (int i = 0; i < N; ++i) cols[i] = i;
    shuffle(cols.begin(), cols.end(), rng);

    for (int c : cols) {
        if (!colUsed[c] && !diag1[row - c + N - 1] && !diag2[row + c]) {
            pos[row] = c;
            colUsed[c] = 1;
            diag1[row - c + N - 1] = 1;
            diag2[row + c] = 1;

            if (placeQueenFirstSolution(N, row + 1, pos, colUsed, diag1, diag2, rng))
                return true;

            colUsed[c] = 0;
            diag1[row - c + N - 1] = 0;
            diag2[row + c] = 0;
        }
    }
    return false;
}

bool findFirstNQueenSolution(int N, int seed = 0) {
    solution_pos.clear();
    vector<int> pos(N, -1);
    vector<char> colUsed(N, 0);
    vector<char> diag1(2 * N - 1, 0);
    vector<char> diag2(2 * N - 1, 0);

    mt19937 rng(seed ? seed : (unsigned)chrono::high_resolution_clock::now().time_since_epoch().count());
    bool found = placeQueenFirstSolution(N, 0, pos, colUsed, diag1, diag2, rng);
    return found;
}

void printBoardFromSolution(int N) {
    if ((int)solution_pos.size() != N) {
        cout << "No solution to display.\n";
        return;
    }
    cout << "One solution for N = " << N << " (rows show columns of queens):\n";
    for (int r = 0; r < N; ++r) {
        int c = solution_pos[r];
        for (int j = 0; j < N; ++j) {
            if (j == c) cout << " Q";
            else cout << " .";
        }
        cout << '\n';
    }
}

double runTimedExperimentFindFirst(int N, unsigned seed) {
    clock_t start = clock();
    bool found = findFirstNQueenSolution(N, seed);
    clock_t end = clock();
    double time_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_ms;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=== N-QUEENS DEMONSTRATION (Backtracking) ===\n\n";
    int demoN = 8;
    bool demoFound = findFirstNQueenSolution(demoN);
    if (demoFound) {
        printBoardFromSolution(demoN);
    } else {
        cout << "No solution found for N = " << demoN << "\n";
    }

    cout << "\n=== TIME ANALYSIS (find first solution) ===\n";
    vector<int> sizes = {4, 8, 16, 32};
    cout << "---------------------------------------------------------------\n";
    cout << " Board N |   Time1 (ms) |   Time2 (ms) |   Time3 (ms) |   Mean (ms)\n";
    cout << "---------------------------------------------------------------\n";

    for (int N : sizes) {
        double t1 = runTimedExperimentFindFirst(N, 1 + (N * 101));
        double t2 = runTimedExperimentFindFirst(N, 2 + (N * 203));
        double t3 = runTimedExperimentFindFirst(N, 3 + (N * 307));
        double mean = (t1 + t2 + t3) / 3.0;

        cout << setw(8) << N << " |"
             << setw(13) << fixed << setprecision(3) << t1 << " |"
             << setw(13) << fixed << setprecision(3) << t2 << " |"
             << setw(13) << fixed << setprecision(3) << t3 << " |"
             << setw(11) << fixed << setprecision(3) << mean << "\n";
    }
    cout << "---------------------------------------------------------------\n";

    return 0;
}
