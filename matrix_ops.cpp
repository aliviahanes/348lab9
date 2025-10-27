#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip> // For formatting output
using namespace std;

using Matrix = vector<vector<int>>;

// Function to print a matrix
void printMatrix(const Matrix &M) {
    for (auto &row : M) {
        for (auto val : row) 
            cout << setw(4) << val; // aligned columns
        cout << "\n";
    }
}

// Function to load matrices from file
bool loadMatrices(const string &filename, Matrix &A, Matrix &B, int &N) {
    ifstream infile(filename);
    if (!infile) {
        cout << "Unable to open file: " << filename << "\n";
        return false;
    }

    infile >> N;
    A.resize(N, vector<int>(N));
    B.resize(N, vector<int>(N));

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            infile >> A[i][j];

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            infile >> B[i][j];

    infile.close();
    return true;
}

// Function to add two matrices
Matrix addMatrices(const Matrix &A, const Matrix &B) {
    int N = A.size();
    Matrix C(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

// Function to multiply two matrices
Matrix multiplyMatrices(const Matrix &A, const Matrix &B) {
    int N = A.size();
    Matrix C(N, vector<int>(N, 0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            for (int k = 0; k < N; ++k)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

// Function to sum main and secondary diagonals
pair<int,int> sumDiagonals(const Matrix &M) {
    int N = M.size();
    int mainDiag = 0, secDiag = 0;
    for (int i = 0; i < N; ++i) {
        mainDiag += M[i][i];
        secDiag += M[i][N-1-i];
    }
    return {mainDiag, secDiag};
}

// Swap rows
void swapRows(Matrix &M, int r1, int r2) {
    int N = M.size();
    if (r1 >= 0 && r1 < N && r2 >= 0 && r2 < N) {
        swap(M[r1], M[r2]);
        printMatrix(M);
    } else {
        cout << "Invalid row indices.\n";
    }
}

// Swap columns
void swapCols(Matrix &M, int c1, int c2) {
    int N = M.size();
    if (c1 >= 0 && c1 < N && c2 >= 0 && c2 < N) {
        for (int i = 0; i < N; ++i)
            swap(M[i][c1], M[i][c2]);
        printMatrix(M);
    } else {
        cout << "Invalid column indices.\n";
    }
}

// Update element
void updateMatrix(Matrix &M, int row, int col, int value) {
    int N = M.size();
    if (row >= 0 && row < N && col >= 0 && col < N) {
        M[row][col] = value;
        printMatrix(M);
    } else {
        cout << "Invalid row or column index.\n";
    }
}

int getMatrixChoice() {
    int m;
    while (true) {
        cout << "Which matrix? (1 for A, 2 for B): ";
        cin >> m;
        if (cin.fail()) {          // handles non-integer input
            cin.clear();           // clear error flag
            cin.ignore(1000,'\n'); // discard invalid input
        } else if (m == 1 || m == 2) {
            return m;
        }
        cout << "Invalid choice. Please enter 1 or 2.\n";
    }
}



// Menu interface
int main() {
    string filename;
    cout << "Enter filename containing matrices: ";
    cin >> filename;

    Matrix A, B;
    int N;
    if (!loadMatrices(filename, A, B, N)) return 1;

    cout << "\nMatrix A:\n"; printMatrix(A);
    cout << "\nMatrix B:\n"; printMatrix(B);

    int choice;
    do {
        cout << "\n--- Matrix Operations Menu ---\n";
        cout << "1. Add matrices\n";
        cout << "2. Multiply matrices\n";
        cout << "3. Sum diagonals of a matrix\n";
        cout << "4. Swap rows\n";
        cout << "5. Swap columns\n";
        cout << "6. Update an element\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1: {
                cout << "Result of A + B:\n";
                printMatrix(addMatrices(A, B));
                break;
            }
            case 2: {
                cout << "Result of A * B:\n";
                printMatrix(multiplyMatrices(A, B));
                break;
            }
            case 3: {
                Matrix &M = (getMatrixChoice() == 1) ? A : B;

                auto [mainDiag, secDiag] = sumDiagonals(M);
                cout << "Main diagonal sum = " << mainDiag << "\n";
                cout << "Secondary diagonal sum = " << secDiag << "\n";
                break;
            }
            case 4: {
                int r1, r2;
                Matrix &M = (getMatrixChoice() == 1) ? A : B;

                cout << "Enter two row indices to swap: ";
                cin >> r1 >> r2;
                swapRows(M, r1, r2);
                break;
            }
            case 5: {
                int c1, c2;
                Matrix &M = (getMatrixChoice() == 1) ? A : B;

                cout << "Enter two column indices to swap: ";
                cin >> c1 >> c2;
                swapCols(M, c1, c2);
                break;
            }
            case 6: {
                int r, c, val;
                Matrix &M = (getMatrixChoice() == 1) ? A : B;

                cout << "Enter row index, column index, and new value: ";
                cin >> r >> c >> val;
                updateMatrix(M, r, c, val);
                break;
            }
            case 0: cout << "Exiting program.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
