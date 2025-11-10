#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

typedef vector<vector<int>> Matrix;

Matrix addMatrix(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

Matrix subMatrix(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] - B[i][j];
    return C;
}

Matrix strassenMultiply(const Matrix &A, const Matrix &B) {
    int n = A.size();
    if (n == 1) {
        Matrix C(1, vector<int>(1));
        C[0][0] = A[0][0] * B[0][0];
        return C;
    }

    int k = n / 2;
    Matrix A11(k, vector<int>(k)), A12(k, vector<int>(k)),
           A21(k, vector<int>(k)), A22(k, vector<int>(k));
    Matrix B11(k, vector<int>(k)), B12(k, vector<int>(k)),
           B21(k, vector<int>(k)), B22(k, vector<int>(k));

    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < k; ++j) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }

    Matrix M1 = strassenMultiply(addMatrix(A11, A22), addMatrix(B11, B22));
    Matrix M2 = strassenMultiply(addMatrix(A21, A22), B11);
    Matrix M3 = strassenMultiply(A11, subMatrix(B12, B22));
    Matrix M4 = strassenMultiply(A22, subMatrix(B21, B11));
    Matrix M5 = strassenMultiply(addMatrix(A11, A12), B22);
    Matrix M6 = strassenMultiply(subMatrix(A21, A11), addMatrix(B11, B12));
    Matrix M7 = strassenMultiply(subMatrix(A12, A22), addMatrix(B21, B22));

    Matrix C11 = addMatrix(subMatrix(addMatrix(M1, M4), M5), M7);
    Matrix C12 = addMatrix(M3, M5);
    Matrix C21 = addMatrix(M2, M4);
    Matrix C22 = addMatrix(subMatrix(addMatrix(M1, M3), M2), M6);

    Matrix C(n, vector<int>(n));
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < k; ++j) {
            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }

    return C;
}

double runExperiment(int n) {
    Matrix A(n, vector<int>(n)), B(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            A[i][j] = rand() % 100;
            B[i][j] = rand() % 100;
        }

    clock_t start = clock();
    Matrix C = strassenMultiply(A, B);
    clock_t end = clock();

    double time_ms = double(end - start) * 1000.0 / CLOCKS_PER_SEC;
    return time_ms;
}

int main() {
    srand(time(0));

    cout << "=== STRASSEN’S MATRIX MULTIPLICATION DEMONSTRATION ===\n";
    int n_demo = 4;
    Matrix A(n_demo, vector<int>(n_demo));
    Matrix B(n_demo, vector<int>(n_demo));

    cout << "Matrix A:\n";
    for (int i = 0; i < n_demo; ++i) {
        for (int j = 0; j < n_demo; ++j) {
            A[i][j] = rand() % 10;
            cout << setw(3) << A[i][j];
        }
        cout << endl;
    }

    cout << "\nMatrix B:\n";
    for (int i = 0; i < n_demo; ++i) {
        for (int j = 0; j < n_demo; ++j) {
            B[i][j] = rand() % 10;
            cout << setw(3) << B[i][j];
        }
        cout << endl;
    }

    Matrix C = strassenMultiply(A, B);
    cout << "\nResultant Matrix C (A×B):\n";
    for (int i = 0; i < n_demo; ++i) {
        for (int j = 0; j < n_demo; ++j)
            cout << setw(5) << C[i][j];
        cout << endl;
    }


    cout << "\n=== TIME ANALYSIS (in milliseconds) ===\n";
    int inputSizes[] = {4, 8, 16, 32, 64};
    int numSizes = 5;

    cout << "--------------------------------------------------------------------\n";
    cout << " Matrix Size |  Time1 (ms) |  Time2 (ms) |  Time3 (ms) |  Mean (ms)\n";
    cout << "--------------------------------------------------------------------\n";

    for (int i = 0; i < numSizes; ++i) {
        int n = inputSizes[i];
        double t1 = runExperiment(n);
        double t2 = runExperiment(n);
        double t3 = runExperiment(n);
        double mean = (t1 + t2 + t3) / 3.0;

        cout << setw(12) << n << " |"
             << setw(12) << fixed << setprecision(3) << t1 << " |"
             << setw(12) << fixed << setprecision(3) << t2 << " |"
             << setw(12) << fixed << setprecision(3) << t3 << " |"
             << setw(10) << fixed << setprecision(3) << mean << "\n";
    }

    cout << "--------------------------------------------------------------------\n";
    return 0;
}
