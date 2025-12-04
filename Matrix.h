#pragma once
#include <vector>
#include <iostream>
#include <cmath> // std::exp, std::sqrt

namespace fre {
	typedef std::vector<double> Vector;
	typedef std::vector<Vector> Matrix;
	// overload operators as independent functions
	Vector operator*(const Matrix& C, const Vector& V);
	Vector operator*(const double& a, const Vector& V);
	Vector operator*(const Vector& V, const Vector& W);
	Vector operator+(const double& a, const Vector& V);
	Vector operator+(const Vector& V, const Vector& W);  // referece to const for V and W, V + W -> U, V and W do not change
	Vector exp(const Vector& V);
	double operator^(const Vector& V, const Vector& W); // scalar operator
	std::ostream& operator<<(std::ostream& out, Vector& V);	// Overload cout for Vector
	std::ostream& operator<<(std::ostream& out, Matrix& W);	// Overload cout for Matrix

    // out[i] = a[i] - b[i] -> calculate AR_{it} = R_{it} - R_{mt}
    Vector operator-(const Vector& V, const Vector& W);

    // out[i] = v[i] / scalar -> calculate AAR_t = 1/M * sum^M_{i=1}(AR_{it})
    Vector operator/(const Vector& V, double& a);

    // CAAR_t = sum_{s=-N}^t AAR_s
    Vector cumulativeSum(const Vector& V); 

    // calculate mean vector of a matrix -> Avg_AAR Avg_CAAR
    Vector calcMean(const Matrix& C);

    // for t in [-N, N], std_t = sqrt(1/(M-1) * sum_i(CAAR_{it} - mean_t)^2)
    Vector calcStdDev(const Matrix& C);

}