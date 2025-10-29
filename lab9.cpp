#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>

using namespace std;

void readMatricesFromFile(const string& filename, int& N, vector<vector<int>>& matrix1, vector<vector<int>>& matrix2);
void printMatrix(const vector<vector<int>>& matrix, const string& title);
vector<vector<int>> addMatrices(const vector<vector<int>>& m1, const vector<vector<int>>& m2);
vector<vector<int>> multiplyMatrices(const vector<vector<int>>& m1, const vector<vector<int>>& m2);
void sumDiagonals(const vector<vector<int>>& matrix);
void swapRows(vector<vector<int>>& matrix, int row1, int row2);
void swapColumns(vector<vector<int>>& matrix, int col1, int col2);
void updateElement(vector<vector<int>>& matrix, int row, int col, int value);

int main() {
    string filename;
    int N;
    vector<vector<int>> matrix1, matrix2;
    
    //Problem 1: Read matrices from file
    cout << "Enter the filename: ";
    cin >> filename;
    
    readMatricesFromFile(filename, N, matrix1, matrix2);
    printMatrix(matrix1, "Matrix 1:");
    printMatrix(matrix2, "Matrix 2:");
    
    //Problem 2: Add matrices
    vector<vector<int>> sum = addMatrices(matrix1, matrix2);
    printMatrix(sum, "Sum of Matrix 1 and Matrix 2:");
    
    //Problem 3: Multiply matrices
    vector<vector<int>> product = multiplyMatrices(matrix1, matrix2);
    printMatrix(product, "Product of Matrix 1 and Matrix 2:");
    
    //Problem 4: Sum of diagonals
    cout << "\nDiagonal sums for Matrix 1:" << endl;
    sumDiagonals(matrix1);
    
    //Problem 5: Swap rows
    cout << "\n--- Problem 5: Swap Rows ---" << endl;
    int matrixChoice;
    cout << "Choose matrix (1 or 2): ";
    cin >> matrixChoice;
    int row1, row2;
    cout << "Enter row1: ";
    cin >> row1;
    cout << "Enter row2: ";
    cin >> row2;
    
    if (matrixChoice == 1) {
        vector<vector<int>> matrix1_copy = matrix1;
        swapRows(matrix1_copy, row1, row2);
        printMatrix(matrix1_copy, "Matrix 1 after row swap:");
    } else if (matrixChoice == 2) {
        vector<vector<int>> matrix2_copy = matrix2;
        swapRows(matrix2_copy, row1, row2);
        printMatrix(matrix2_copy, "Matrix 2 after row swap:");
    } else {
        cout << "Invalid matrix choice!" << endl;
    }
    
    //Problem 6: Swap columns
    cout << "\n--- Problem 6: Swap Columns ---" << endl;
    cout << "Choose matrix (1 or 2): ";
    cin >> matrixChoice;
    int col1, col2;
    cout << "Enter col1: ";
    cin >> col1;
    cout << "Enter col2: ";
    cin >> col2;
    
    if (matrixChoice == 1) {
        vector<vector<int>> matrix1_copy = matrix1;
        swapColumns(matrix1_copy, col1, col2);
        printMatrix(matrix1_copy, "Matrix 1 after column swap:");
    } else if (matrixChoice == 2) {
        vector<vector<int>> matrix2_copy = matrix2;
        swapColumns(matrix2_copy, col1, col2);
        printMatrix(matrix2_copy, "Matrix 2 after column swap:");
    } else {
        cout << "Invalid matrix choice!" << endl;
    }
    
    //Problem 7: Update element
    cout << "\n--- Problem 7: Update Element ---" << endl;
    cout << "Choose matrix (1 or 2): ";
    cin >> matrixChoice;
    int row, col, value;
    cout << "Enter row: ";
    cin >> row;
    cout << "Enter col: ";
    cin >> col;
    cout << "Enter new value: ";
    cin >> value;
    
    if (matrixChoice == 1) {
        vector<vector<int>> matrix1_copy = matrix1;
        updateElement(matrix1_copy, row, col, value);
        printMatrix(matrix1_copy, "Matrix 1 after update:");
    } else if (matrixChoice == 2) {
        vector<vector<int>> matrix2_copy = matrix2;
        updateElement(matrix2_copy, row, col, value);
        printMatrix(matrix2_copy, "Matrix 2 after update:");
    } else {
        cout << "Invalid matrix choice!" << endl;
    }
    
    return 0;
}

// Problem 1: Read matrices from file
void readMatricesFromFile(const string& filename, int& N, vector<vector<int>>& matrix1, vector<vector<int>>& matrix2) {
    ifstream file(filename);
    
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        exit(1);
    }
    
    file >> N;
    
    // Resize matrices
    matrix1.resize(N, vector<int>(N));
    matrix2.resize(N, vector<int>(N));
    
    // Read first matrix
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            file >> matrix1[i][j];
        }
    }
    
    // Read second matrix
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            file >> matrix2[i][j];
        }
    }
    
    file.close();
}

// Print matrix with formatting
void printMatrix(const vector<vector<int>>& matrix, const string& title) {
    cout << "\n" << title << endl;
    int N = matrix.size();
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << setw(4) << matrix[i][j];
        }
        cout << endl;
    }
}

// Problem 2: Add two matrices
vector<vector<int>> addMatrices(const vector<vector<int>>& m1, const vector<vector<int>>& m2) {
    int N = m1.size();
    vector<vector<int>> result(N, vector<int>(N));
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = m1[i][j] + m2[i][j];
        }
    }
    
    return result;
}

// Problem 3: Multiply two matrices
vector<vector<int>> multiplyMatrices(const vector<vector<int>>& m1, const vector<vector<int>>& m2) {
    int N = m1.size();
    vector<vector<int>> result(N, vector<int>(N, 0));
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                result[i][j] += m1[i][k] * m2[k][j];
            }
        }
    }
    
    return result;
}

// Problem 4: Sum of diagonal elements
void sumDiagonals(const vector<vector<int>>& matrix) {
    int N = matrix.size();
    int mainDiagonalSum = 0;
    int secondaryDiagonalSum = 0;
    
    for (int i = 0; i < N; i++) {
        mainDiagonalSum += matrix[i][i];
        secondaryDiagonalSum += matrix[i][N - 1 - i];
    }
    
    cout << "Sum of main diagonal: " << mainDiagonalSum << endl;
    cout << "Sum of secondary diagonal: " << secondaryDiagonalSum << endl;
}

// Problem 5: Swap matrix rows
void swapRows(vector<vector<int>>& matrix, int row1, int row2) {
    int N = matrix.size();
    
    if (row1 < 0 || row1 >= N || row2 < 0 || row2 >= N) {
        cout << "Error: Invalid row indices" << endl;
        return;
    }
    
    swap(matrix[row1], matrix[row2]);
}

// Problem 6: Swap matrix columns, not sure if this is right either
void swapColumns(vector<vector<int>>& matrix, int col1, int col2) {
    int N = matrix.size();
    
    if (col1 < 0 || col1 >= N || col2 < 0 || col2 >= N) {
        cout << "Error: Invalid column indices" << endl;
        return;
    }
    
    for (int i = 0; i < N; i++) {
        swap(matrix[i][col1], matrix[i][col2]);
    }
}

// Problem 7: Update matrix element, not sure if this is right, I pray it works
void updateElement(vector<vector<int>>& matrix, int row, int col, int value) {
    int N = matrix.size();
    
    if (row < 0 || row >= N || col < 0 || col >= N) {
        cout << "Error: Invalid indices" << endl;
        return;
    }
    
    matrix[row][col] = value;
}