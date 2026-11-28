#include "math_ops.h"

#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>

namespace {

std::string formatDouble(double v) {
    std::ostringstream oss;
    oss << std::setprecision(10) << v;
    return oss.str();
}

CalcResult makeError(const std::string& msg) {
    CalcResult res;
    res.ok = false;
    res.error = msg;
    return res;
}

CalcResult makeDoubleResult(double v) {
    CalcResult res;
    res.ok = true;
    res.value = v;
    res.textValue = formatDouble(v);
    return res;
}

CalcResult makeIntResult(long long v) {
    CalcResult res;
    res.ok = true;
    res.intValue = v;
    res.value = static_cast<double>(v);
    res.isInteger = true;
    res.textValue = std::to_string(v);
    return res;
}

bool mulOverflowLL(long long a, long long b, long long& out) {
    if (a == 0 || b == 0) {
        out = 0;
        return false;
    }
    if (a > 0 && b > 0 && a > std::numeric_limits<long long>::max() / b) return true;
    if (a > 0 && b < 0 && b < std::numeric_limits<long long>::min() / a) return true;
    if (a < 0 && b > 0 && a < std::numeric_limits<long long>::min() / b) return true;
    if (a < 0 && b < 0 && a < std::numeric_limits<long long>::max() / b) return true;
    out = a * b;
    return false;
}

} // namespace

CalcResult calcArithmetic(double a, double b, char op) {
    switch (op) {
        case '+':
            return makeDoubleResult(a + b);
        case '-':
            return makeDoubleResult(a - b);
        case '*':
            return makeDoubleResult(a * b);
        case '/':
            if (b == 0.0) {
                return makeError("Division by zero is undefined.");
            }
            return makeDoubleResult(a / b);
        default:
            return makeError("Invalid arithmetic operator.");
    }
}

CalcResult calcPower(double base, double exponent) {
    double out = std::pow(base, exponent);
    if (std::isnan(out) || std::isinf(out)) {
        return makeError("Result is undefined or out of range.");
    }
    return makeDoubleResult(out);
}

CalcResult calcRoot(double radicand, int index) {
    if (index == 0) {
        return makeError("Root index must be non-zero.");
    }

    double exp = 1.0 / static_cast<double>(index);
    if (radicand < 0.0) {
        if (index == 2) {
            double mag = std::sqrt(-radicand);
            CalcResult res;
            res.ok = true;
            res.textValue = formatDouble(mag) + "i";
            return res;
        }
        if (index % 2 != 0) {
            double mag = std::pow(-radicand, std::fabs(exp));
            if (exp < 0.0) {
                if (mag == 0.0) return makeError("Division by zero in negative root.");
                mag = 1.0 / mag;
            }
            return makeDoubleResult(-mag);
        }
        return makeError("Even root of a negative number is not real.");
    }

    double out = std::pow(radicand, exp);
    if (std::isnan(out) || std::isinf(out)) {
        return makeError("Result is undefined or out of range.");
    }
    return makeDoubleResult(out);
}

CalcResult calcLog(double argument, double base) {
    if (argument <= 0.0) {
        return makeError("Logarithm argument must be greater than 0.");
    }
    if (base <= 0.0 || base == 1.0) {
        return makeError("Logarithm base must be greater than 0 and not equal to 1.");
    }
    double out = std::log(argument) / std::log(base);
    if (std::isnan(out) || std::isinf(out)) {
        return makeError("Logarithm result is undefined.");
    }
    return makeDoubleResult(out);
}

CalcResult calcArithmeticSeries(double firstTerm, double commonDiff, int terms) {
    if (terms <= 0) {
        return makeError("Number of terms must be greater than 0.");
    }
    double sum = (static_cast<double>(terms) / 2.0) *
                 (2.0 * firstTerm + (static_cast<double>(terms) - 1.0) * commonDiff);
    if (std::isnan(sum) || std::isinf(sum)) {
        return makeError("Series sum overflowed.");
    }
    return makeDoubleResult(sum);
}

CalcResult calcGeometricSeries(double firstTerm, double ratio, int terms) {
    if (terms <= 0) {
        return makeError("Number of terms must be greater than 0.");
    }
    double sum = 0.0;
    if (ratio == 1.0) {
        sum = firstTerm * static_cast<double>(terms);
    } else {
        sum = firstTerm * (1.0 - std::pow(ratio, terms)) / (1.0 - ratio);
    }
    if (std::isnan(sum) || std::isinf(sum)) {
        return makeError("Series sum overflowed.");
    }
    return makeDoubleResult(sum);
}

CalcResult calcGeometricSequence(double firstTerm, double ratio, int terms) {
    if (terms <= 0) {
        return makeError("Number of terms must be greater than 0.");
    }
    if (std::isnan(firstTerm) || std::isinf(firstTerm) || std::isnan(ratio) || std::isinf(ratio)) {
        return makeError("Invalid sequence parameters.");
    }

    std::ostringstream oss;
    double current = firstTerm;
    for (int i = 0; i < terms; ++i) {
        if (std::isnan(current) || std::isinf(current)) {
            return makeError("Geometric sequence term overflowed.");
        }
        if (i > 0) {
            oss << ", ";
        }
        oss << formatDouble(current);
        current *= ratio;
    }

    CalcResult res;
    res.ok = true;
    res.value = (firstTerm * std::pow(ratio, terms - 1));
    res.textValue = oss.str();
    return res;
}

CalcResult calcFactorial(int n) {
    if (n < 0) {
        return makeError("Factorial is not defined for negative integers.");
    }
    long long acc = 1;
    for (int i = 2; i <= n; ++i) {
        long long next = 0;
        if (mulOverflowLL(acc, i, next)) {
            return makeError("Factorial overflowed long long range.");
        }
        acc = next;
    }
    return makeIntResult(acc);
}

CalcResult calcPermutation(int n, int r) {
    if (n < 0 || r < 0 || r > n) {
        return makeError("Invalid inputs: require 0 <= r <= n.");
    }
    long long acc = 1;
    for (int k = 0; k < r; ++k) {
        long long next = 0;
        if (mulOverflowLL(acc, n - k, next)) {
            return makeError("Permutation overflowed long long range.");
        }
        acc = next;
    }
    return makeIntResult(acc);
}

CalcResult calcCombination(int n, int r) {
    if (n < 0 || r < 0 || r > n) {
        return makeError("Invalid inputs: require 0 <= r <= n.");
    }
    int kMax = (r < n - r) ? r : (n - r);
    long long acc = 1;
    for (int i = 1; i <= kMax; ++i) {
        long long numFactor = n - kMax + i;
        long long x = acc;
        long long y = i;
        while (y != 0) {
            long long t = x % y;
            x = y;
            y = t;
        }
        long long g = x;
        acc /= g;
        long long denom = i / g;

        long long prod = 0;
        if (mulOverflowLL(acc, numFactor, prod)) {
            return makeError("Combination overflowed long long range.");
        }
        acc = prod / denom;
    }
    return makeIntResult(acc);
}

std::string formatCalcResult(const CalcResult& res) {
    if (!res.ok) {
        return "Error: " + res.error;
    }
    return res.textValue;
}