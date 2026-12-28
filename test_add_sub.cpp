// test_add_sub.cpp 
// Tests the serializer, addition and subtraction (project Deliverable 2).
//
// Compile:  g++ test_add_sub.cpp -o test_add_sub
// Run all tests:             ./test_add_sub
// Show ERROR (rows differ):  ./test_add_sub rows
// Show ERROR (cols differ):  ./test_add_sub cols
#include "matrix_ops.h"

// Global so the large arrays are not on the stack
Matrix a, b, result;

// Fills m from 1D lists written row by row (im = 0 means all real)
void fillMatrix(Matrix &m, int rows, int cols, const float re[], const float im[] = 0) {
    m.rows = rows;
    m.cols = cols;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            m.real[r][c] = re[r * cols + c];
            m.imag[r][c] = im ? im[r * cols + c] : 0;
        }
    }
}

int failures = 0;

void check(const string &name, const string &expected, const string &actual) {
    if (expected == actual) {
        cout << "PASS  " << name << "  " << actual << endl;
    } else {
        cout << "FAIL  " << name << "  expected " << expected << " got " << actual << endl;
        failures++;
    }
}

int main(int argc, char *argv[]) {
    float zeros[6] = {0, 0, 0, 0, 0, 0};

    // ERROR demos: these end the program
    if (argc > 1) {
        string mode = argv[1];
        fillMatrix(a, 2, 2, zeros);
        if (mode == "rows")
            fillMatrix(b, 3, 2, zeros);
        else
            fillMatrix(b, 2, 3, zeros);
        addMatrices(a, b, result);
        return 0;
    }

    // Example 1 from the project document
    float a1[] = {1, -2.5f, 3, 4, 5.25f, 6, 7, 8, 9.12f};
    float b1[] = {3, 4.2f, 10.2f, 12, -1, 0, 67, 2, 13};
    fillMatrix(a, 3, 3, a1);
    fillMatrix(b, 3, 3, b1);
    addMatrices(a, b, result);
    check("Example 1 add", "[4 1.7 13.2;16 4.25 6;74 10 22.12]", matrixToString(result));

    // Complex values
    float aRe[] = {1, 3, 0, -6}, aIm[] = {2, -4, 5, 0};
    float bRe[] = {1, -3, 2, 6}, bIm[] = {-2, 4, 0, 1};
    fillMatrix(a, 2, 2, aRe, aIm);
    fillMatrix(b, 2, 2, bRe, bIm);
    addMatrices(a, b, result);
    check("Complex add", "[2 0;2+i5 i1]", matrixToString(result));
    subtractMatrices(a, b, result);
    check("Complex sub", "[i4 6-i8;-2+i5 -12-i1]", matrixToString(result));

    // 1 x 1
    float five[] = {5}, minusFive[] = {-5};
    fillMatrix(a, 1, 1, five);
    fillMatrix(b, 1, 1, minusFive);
    addMatrices(a, b, result);
    check("1x1 add", "[0]", matrixToString(result));
    subtractMatrices(a, b, result);
    check("1x1 sub", "[10]", matrixToString(result));

    // Non-square 2 x 3
    float a2[] = {1, 2, 3, 4, 5, 6}, b2[] = {6, 5, 4, 3, 2, 1};
    fillMatrix(a, 2, 3, a2);
    fillMatrix(b, 2, 3, b2);
    addMatrices(a, b, result);
    check("2x3 add", "[7 7 7;7 7 7]", matrixToString(result));
    subtractMatrices(a, b, result);
    check("2x3 sub", "[-5 -3 -1;1 3 5]", matrixToString(result));

    // Size checks
    fillMatrix(a, 2, 2, zeros);
    fillMatrix(b, 3, 2, zeros);
    check("Row mismatch", "rejected", sameSize(a, b) ? "accepted" : "rejected");
    fillMatrix(b, 2, 3, zeros);
    check("Column mismatch", "rejected", sameSize(a, b) ? "accepted" : "rejected");

    // Formatting: rounding and negative zero
    float fRe[] = {0.342105f, -0.00001f, -0.263158f}, fIm[] = {0, -0.00001f, 0.00001f};
    fillMatrix(a, 1, 3, fRe, fIm);
    check("Rounding", "[0.3421 0 -0.2632]", matrixToString(a));

    cout << "Failures: " << failures << endl;
    return failures;
}