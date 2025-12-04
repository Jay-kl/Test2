#include "Matrix.h"
#include <cmath>
namespace fre {
    Vector operator*(const Matrix& C, const Vector& V)
    {
        int d = (int)C.size();
        Vector W(d);
        for (int j = 0; j < d; j++)
        {
            W[j] = 0.0;
            for (int l = 0; l < d; l++) W[j] = W[j] + C[j][l] * V[l];
        }
        return W;
    }

    Vector operator+(const Vector& V, const Vector& W)
    {
        int d = (int)V.size();
        Vector U(d);
        for (int j = 0; j < d; j++) U[j] = V[j] + W[j];
        return U;
    }

    Vector operator+(const double& a, const Vector& V)
    {
        int d = (int)V.size();
        Vector U(d);
        for (int j = 0; j < d; j++) U[j] = a + V[j];
        return U;
    }

    Vector operator*(const double& a, const Vector& V)
    {
        int d = (int)V.size();
        Vector U(d);
        for (int j = 0; j < d; j++) U[j] = a * V[j];
        return U;
    }

    Vector operator*(const Vector& V, const Vector& W)
    {
        int d = (int)V.size();
        Vector U(d);
        for (int j = 0; j < d; j++) U[j] = V[j] * W[j];
        return U;
    }

    Vector exp(const Vector& V)
    {
        int d = (int)V.size();
        Vector U(d);
        for (int j = 0; j < d; j++) U[j] = std::exp(V[j]);
        return U;
    }

    double operator^(const Vector& V, const Vector& W)
    {
        double sum = 0.0;
        int d = (int)V.size();
        for (int j = 0; j < d; j++) sum = sum + V[j] * W[j];
        return sum;
    }

    // overload cout for vector, cout every element in the vector
    std::ostream& operator<<(std::ostream& out, Vector& V)
    {
        for (Vector::iterator itr = V.begin(); itr != V.end(); itr++)
            out << *itr << "   ";
        out << std::endl;
        return out;
    }

    std::ostream& operator<<(std::ostream& out, Matrix& W)
    {
        for (Matrix::iterator itr = W.begin(); itr != W.end(); itr++)
            out << *itr;    // Use ostream & operator<<(ostream & out, Vector & V)
        out << std::endl;
        return out;
    }

    Vector operator-(const Vector& V, const Vector& W)
    {
        int d = (int)V.size();
        Vector out(d);
        for (int i = 0; i < d; ++i)
            out[i] = V[i] - W[i];
        return out;
    }

    Vector operator/(const Vector& V, double& a)
    {
        int d = (int)V.size();
        Vector out(d);
        for (int i = 0; i < d; ++i)
            out[i] = V[i] / a;
        return out;
    }

    Vector cumulativeSum(const Vector& V)
    {
        int d = (int)V.size();
        Vector out(d);
        out[0] = V[0];
        for (int i = 1; i < d; ++i)
            out[i] = out[i - 1] + V[i];
        return out;
    }

    Vector calcMean(const Matrix& C)
    {
        int m = (int)C.size();    // number of rows
        int n = (int)C[0].size(); // number of columns
        Vector sum = C[0];

        for (int i = 1; i < m; ++i)
        {
            sum = sum + C[i];
        }

        double divisor = static_cast<double>(m);
        return  sum / divisor;
    }

    Vector calcStdDev(const Matrix& C)
    {
        int m = (int)C.size();    // number of rows
        int n = (int)C[0].size(); // number of columns
        Vector mean = calcMean(C);
        Vector stdDev(n, 0.0);

        // for each row, calc: (row - mean)^2
        // then sum them up into stdDev
        for (int i = 0; i < m; ++i)
        {
            Vector diff = C[i] - mean;
            for (int j = 0; j < n; ++j)
            {
                stdDev[j] += diff[j] * diff[j];
            }
        }

        for (int j = 0; j < n; ++j)
        {
            // divide (rows - 1): unbiased estimator
            stdDev[j] = std::sqrt(stdDev[j] / static_cast<double>(m - 1)); // operator/(Vector, double)
        }
        return stdDev;
    }
}