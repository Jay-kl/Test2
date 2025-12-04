#include "Matrix.h"
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace fre;
using namespace std;

// Helper function to compare doubles with tolerance
bool isClose(double a, double b, double epsilon = 1e-6) {
    return std::abs(a - b) < epsilon;
}

// Helper function to compare vectors with tolerance
bool vectorsEqual(const Vector& V1, const Vector& V2, double epsilon = 1e-6) {
    if (V1.size() != V2.size()) return false;
    for (size_t i = 0; i < V1.size(); i++) {
        if (!isClose(V1[i], V2[i], epsilon)) return false;
    }
    return true;
}

void printTestResult(const string& testName, bool passed) {
    cout << "[" << (passed ? "PASS" : "FAIL") << "] " << testName << endl;
}

void testMatrixVectorMultiplication() {
    cout << "\n=== Testing Matrix * Vector ===" << endl;
    
    // Test 1: 2x2 matrix * 2D vector
    Matrix M1 = {{1.0, 2.0}, {3.0, 4.0}};
    Vector V1 = {5.0, 6.0};
    Vector result1 = M1 * V1;
    Vector expected1 = {17.0, 39.0}; // [1*5+2*6, 3*5+4*6]
    
    cout << "Matrix: " << endl;
    Matrix temp1 = M1;
    cout << temp1;
    Vector tempV1 = V1;
    cout << "Vector: " << tempV1;
    Vector tempR1 = result1;
    cout << "Result: " << tempR1;
    printTestResult("2x2 Matrix * Vector", vectorsEqual(result1, expected1));
    
    // Test 2: 3x3 identity matrix * vector
    Matrix M2 = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
    Vector V2 = {2.0, 3.0, 4.0};
    Vector result2 = M2 * V2;
    printTestResult("Identity Matrix * Vector", vectorsEqual(result2, V2));
}

void testVectorAddition() {
    cout << "\n=== Testing Vector + Vector ===" << endl;
    
    Vector V1 = {1.0, 2.0, 3.0};
    Vector V2 = {4.0, 5.0, 6.0};
    Vector result = V1 + V2;
    Vector expected = {5.0, 7.0, 9.0};
    
    Vector tempV1 = V1, tempV2 = V2, tempR = result;
    cout << "V1: " << tempV1;
    cout << "V2: " << tempV2;
    cout << "V1 + V2: " << tempR;
    printTestResult("Vector Addition", vectorsEqual(result, expected));
}

void testScalarVectorAddition() {
    cout << "\n=== Testing Scalar + Vector ===" << endl;
    
    double a = 10.0;
    Vector V = {1.0, 2.0, 3.0};
    Vector result = a + V;
    Vector expected = {11.0, 12.0, 13.0};
    
    Vector tempV = V, tempR = result;
    cout << "Scalar: " << a << endl;
    cout << "Vector: " << tempV;
    cout << "Scalar + Vector: " << tempR;
    printTestResult("Scalar + Vector", vectorsEqual(result, expected));
}

void testScalarVectorMultiplication() {
    cout << "\n=== Testing Scalar * Vector ===" << endl;
    
    double a = 2.5;
    Vector V = {2.0, 4.0, 6.0};
    Vector result = a * V;
    Vector expected = {5.0, 10.0, 15.0};
    
    Vector tempV = V, tempR = result;
    cout << "Scalar: " << a << endl;
    cout << "Vector: " << tempV;
    cout << "Scalar * Vector: " << tempR;
    printTestResult("Scalar * Vector", vectorsEqual(result, expected));
}

void testVectorElementwiseMultiplication() {
    cout << "\n=== Testing Vector * Vector (element-wise) ===" << endl;
    
    Vector V1 = {2.0, 3.0, 4.0};
    Vector V2 = {5.0, 6.0, 7.0};
    Vector result = V1 * V2;
    Vector expected = {10.0, 18.0, 28.0};
    
    Vector tempV1 = V1, tempV2 = V2, tempR = result;
    cout << "V1: " << tempV1;
    cout << "V2: " << tempV2;
    cout << "V1 * V2: " << tempR;
    printTestResult("Vector Element-wise Multiplication", vectorsEqual(result, expected));
}

void testVectorExp() {
    cout << "\n=== Testing exp(Vector) ===" << endl;
    
    Vector V = {0.0, 1.0, 2.0};
    Vector result = exp(V);
    Vector expected = {1.0, std::exp(1.0), std::exp(2.0)};
    
    Vector tempV = V, tempR = result;
    cout << "Vector: " << tempV;
    cout << "exp(Vector): " << tempR;
    printTestResult("Vector Exponential", vectorsEqual(result, expected));
}

void testVectorDotProduct() {
    cout << "\n=== Testing Vector ^ Vector (dot product) ===" << endl;
    
    Vector V1 = {1.0, 2.0, 3.0};
    Vector V2 = {4.0, 5.0, 6.0};
    double result = V1 ^ V2;
    double expected = 32.0; // 1*4 + 2*5 + 3*6
    
    Vector tempV1 = V1, tempV2 = V2;
    cout << "V1: " << tempV1;
    cout << "V2: " << tempV2;
    cout << "V1 ^ V2 (dot product): " << result << endl;
    printTestResult("Vector Dot Product", isClose(result, expected));
}

void testVectorSubtraction() {
    cout << "\n=== Testing Vector - Vector ===" << endl;
    
    Vector V1 = {10.0, 20.0, 30.0};
    Vector V2 = {3.0, 5.0, 7.0};
    Vector result = V1 - V2;
    Vector expected = {7.0, 15.0, 23.0};
    
    Vector tempV1 = V1, tempV2 = V2, tempR = result;
    cout << "V1: " << tempV1;
    cout << "V2: " << tempV2;
    cout << "V1 - V2: " << tempR;
    printTestResult("Vector Subtraction", vectorsEqual(result, expected));
}

void testVectorDivision() {
    cout << "\n=== Testing Vector / Scalar ===" << endl;
    
    Vector V = {10.0, 20.0, 30.0};
    double a = 5.0;
    Vector result = V / a;
    Vector expected = {2.0, 4.0, 6.0};
    
    Vector tempV = V, tempR = result;
    cout << "Vector: " << tempV;
    cout << "Scalar: " << a << endl;
    cout << "Vector / Scalar: " << tempR;
    printTestResult("Vector Division by Scalar", vectorsEqual(result, expected));
}

void testCumulativeSum() {
    cout << "\n=== Testing Cumulative Sum ===" << endl;
    
    Vector V = {1.0, 2.0, 3.0, 4.0};
    Vector result = cumulativeSum(V);
    Vector expected = {1.0, 3.0, 6.0, 10.0};
    
    Vector tempV = V, tempR = result;
    cout << "Vector: " << tempV;
    cout << "Cumulative Sum: " << tempR;
    printTestResult("Cumulative Sum", vectorsEqual(result, expected));
}

void testCalcMean() {
    cout << "\n=== Testing Calculate Mean of Matrix ===" << endl;
    
    Matrix M = {
        {1.0, 2.0, 3.0},
        {4.0, 5.0, 6.0},
        {7.0, 8.0, 9.0}
    };
    Vector result = calcMean(M);
    Vector expected = {4.0, 5.0, 6.0}; // mean of each column
    
    Matrix tempM = M;
    cout << "Matrix: " << endl << tempM;
    Vector tempR = result;
    cout << "Mean: " << tempR;
    printTestResult("Calculate Mean", vectorsEqual(result, expected));
}

void testCalcStdDev() {
    cout << "\n=== Testing Calculate Standard Deviation of Matrix ===" << endl;
    
    Matrix M = {
        {2.0, 4.0, 6.0},
        {4.0, 6.0, 8.0},
        {6.0, 8.0, 10.0}
    };
    Vector result = calcStdDev(M);
    // Mean: {4.0, 6.0, 8.0}
    // Deviations: {-2, -2, -2}, {0, 0, 0}, {2, 2, 2}
    // Variance: (4+0+4)/(3-1) = 4, StdDev = 2.0 for each column
    Vector expected = {2.0, 2.0, 2.0};
    
    Matrix tempM = M;
    cout << "Matrix: " << endl << tempM;
    Vector tempR = result;
    cout << "Standard Deviation: " << tempR;
    printTestResult("Calculate Standard Deviation", vectorsEqual(result, expected));
}

void testEdgeCases() {
    cout << "\n=== Testing Edge Cases ===" << endl;
    
    // Test with single element
    Vector V1 = {5.0};
    Vector V2 = {3.0};
    Vector result1 = V1 + V2;
    Vector expected1 = {8.0};
    printTestResult("Single Element Vector Addition", vectorsEqual(result1, expected1));
    
    // Test with zeros
    Vector V3 = {0.0, 0.0, 0.0};
    Vector V4 = {1.0, 2.0, 3.0};
    Vector result2 = V3 + V4;
    printTestResult("Zero Vector Addition", vectorsEqual(result2, V4));
    
    // Test cumulative sum with zeros
    Vector V5 = {0.0, 0.0, 0.0};
    Vector result3 = cumulativeSum(V5);
    Vector expected3 = {0.0, 0.0, 0.0};
    printTestResult("Cumulative Sum of Zeros", vectorsEqual(result3, expected3));
}

int main() {
    cout << "========================================" << endl;
    cout << "    Matrix Operations Test Suite" << endl;
    cout << "========================================" << endl;
    
    testMatrixVectorMultiplication();
    testVectorAddition();
    testScalarVectorAddition();
    testScalarVectorMultiplication();
    testVectorElementwiseMultiplication();
    testVectorExp();
    testVectorDotProduct();
    testVectorSubtraction();
    testVectorDivision();
    testCumulativeSum();
    testCalcMean();
    testCalcStdDev();
    testEdgeCases();
    
    cout << "\n========================================" << endl;
    cout << "    All Tests Completed!" << endl;
    cout << "========================================" << endl;
    
    return 0;
}
