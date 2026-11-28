#ifndef MATH_OPS_H
#define MATH_OPS_H

#include <string>

struct CalcResult {
    bool ok = false;
    double value = 0.0;
    long long intValue = 0;
    bool isInteger = false;
    std::string textValue;
    std::string error;
};

CalcResult calcArithmetic(double a, double b, char op);
CalcResult calcPower(double base, double exponent);
CalcResult calcRoot(double radicand, int index);
CalcResult calcLog(double argument, double base);
CalcResult calcArithmeticSeries(double firstTerm, double commonDiff, int terms);
CalcResult calcGeometricSeries(double firstTerm, double ratio, int terms);
CalcResult calcGeometricSequence(double firstTerm, double ratio, int terms);
CalcResult calcFactorial(int n);
CalcResult calcPermutation(int n, int r);
CalcResult calcCombination(int n, int r);

std::string formatCalcResult(const CalcResult& res);

#endif // MATH_OPS_H