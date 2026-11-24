#include "history.h"
#include "math_ops.h"

#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr const char* kHistoryFile = "data/history.csv";
constexpr double kEuler = 2.71828182845904523536;

void printDivider() {
    std::cout << "\n=====================================\n";
}

void clearBadInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool readDouble(const std::string& prompt, double& out) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> out) {
            return true;
        }
        std::cout << "Invalid number. Try again.\n";
        clearBadInput();
    }
}

bool readInt(const std::string& prompt, int& out) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> out) {
            return true;
        }
        std::cout << "Invalid integer. Try again.\n";
        clearBadInput();
    }
}

bool readBaseOrEuler(const std::string& prompt, double& outBase, std::string& outLabel) {
    while (true) {
        std::cout << prompt;
        std::string token;
        if (!(std::cin >> token)) {
            clearBadInput();
            continue;
        }
        if (token == "e" || token == "E") {
            outBase = kEuler;
            outLabel = "e";
            return true;
        }
        try {
            size_t idx = 0;
            double val = std::stod(token, &idx);
            if (idx == token.size() && !std::isnan(val) && !std::isinf(val)) {
                outBase = val;
                std::ostringstream oss;
                oss << val;
                outLabel = oss.str();
                return true;
            }
        } catch (...) {
            // Fall through to retry message
        }
        std::cout << "Enter a valid number or 'e'.\n";
    }
}

void recordResult(const std::string& mode,
                  const std::string& expr,
                  const CalcResult& res,
                  std::vector<HistoryEntry>& history) {
    std::string formatted = formatCalcResult(res);
    std::cout << "Result: " << formatted << "\n\n";

    HistoryEntry entry{mode, expr, formatted};
    history.push_back(entry);
    if (!appendHistoryToCsv(kHistoryFile, entry)) {
        std::cout << "[Warning] Could not append entry to " << kHistoryFile << "\n";
    }
}

} // namespace

int main() {
    std::vector<HistoryEntry> history;
    if (!loadHistoryFromCsv(kHistoryFile, history)) {
        std::cout << "[Warning] Could not read existing history from " << kHistoryFile << "\n";
    }

    bool running = true;
    while (running) {
        std::cout << "========= CALCULATOR =========\n"
                  << "[A] Arithmetic\n"
                  << "[B] Exponent\n"
                  << "[C] Radical\n"
                  << "[D] Logarithm\n"
                  << "[E] Arithmetic Series\n"
                  << "[F] Geometric Series\n"
                  << "[G] Factorial\n"
                  << "[H] Permutations (nPr)\n"
                  << "[I] Combinations (nCr)\n"
                  << "[J] View CSV History\n"
                  << "[K] Exit\n\n"
                  << "Selection: ";

        char choice = '\0';
        if (!(std::cin >> choice)) {
            clearBadInput();
            continue;
        }
        choice = static_cast<char>(std::toupper(static_cast<unsigned char>(choice)));
        printDivider();

        switch (choice) {
            case 'A': {
                double a = 0.0, b = 0.0;
                char op = '\0';
                readDouble("Enter first number: ", a);
                readDouble("Enter second number: ", b);
                std::cout << "Enter operator (+, -, *, /): ";
                std::cin >> op;

                CalcResult res = calcArithmetic(a, b, op);
                std::ostringstream expr;
                expr << a << " " << op << " " << b;
                recordResult("Arithmetic", expr.str(), res, history);
                break;
            }
            case 'B': {
                double base = 0.0, expVal = 0.0;
                readDouble("Enter base: ", base);
                readDouble("Enter exponent: ", expVal);

                CalcResult res = calcPower(base, expVal);
                std::ostringstream expr;
                expr << base << "^" << expVal;
                recordResult("Exponent", expr.str(), res, history);
                break;
            }
            case 'C': {
                double rad = 0.0;
                int idx = 0;
                std::cout << "Radicand is under the radical; index (non-zero) sets root degree.\n\n";
                readDouble("Enter radicand: ", rad);
                readInt("Enter index: ", idx);

                CalcResult res = calcRoot(rad, idx);
                std::ostringstream expr;
                expr << "root_" << idx << "(" << rad << ")";
                recordResult("Radical", expr.str(), res, history);
                break;
            }
            case 'D': {
                double arg = 0.0, base = 0.0;
                std::string baseLabel;
                readDouble("Enter argument: ", arg);
                readBaseOrEuler("Enter base (or 'e'): ", base, baseLabel);

                CalcResult res = calcLog(arg, base);
                std::ostringstream expr;
                expr << "log_" << baseLabel << "(" << arg << ")";
                recordResult("Logarithm", expr.str(), res, history);
                break;
            }
            case 'E': {
                double a = 0.0, d = 0.0;
                int n = 0;
                readDouble("Enter first term (a): ", a);
                readDouble("Enter common difference (d): ", d);
                readInt("Enter number of terms (n): ", n);

                CalcResult res = calcArithmeticSeries(a, d, n);
                std::ostringstream expr;
                expr << "AP(a=" << a << ", d=" << d << ", n=" << n << ")";
                recordResult("Arithmetic Series", expr.str(), res, history);
                break;
            }
            case 'F': {
                double a = 0.0, r = 0.0;
                int n = 0;
                readDouble("Enter first term (a): ", a);
                readDouble("Enter common ratio (r): ", r);
                readInt("Enter number of terms (n): ", n);

                CalcResult res = calcGeometricSeries(a, r, n);
                std::ostringstream expr;
                expr << "GP(a=" << a << ", r=" << r << ", n=" << n << ")";
                recordResult("Geometric Series", expr.str(), res, history);
                break;
            }
            case 'G': {
                int n = 0;
                readInt("Enter n: ", n);

                CalcResult res = calcFactorial(n);
                std::ostringstream expr;
                expr << n << "!";
                recordResult("Factorial", expr.str(), res, history);
                break;
            }
            case 'H': {
                int n = 0, r = 0;
                readInt("Enter n: ", n);
                readInt("Enter r: ", r);

                CalcResult res = calcPermutation(n, r);
                std::ostringstream expr;
                expr << n << "P" << r;
                recordResult("Permutation", expr.str(), res, history);
                break;
            }
            case 'I': {
                int n = 0, r = 0;
                readInt("Enter n: ", n);
                readInt("Enter r: ", r);

                CalcResult res = calcCombination(n, r);
                std::ostringstream expr;
                expr << n << "C" << r;
                recordResult("Combination", expr.str(), res, history);
                break;
            }
            case 'J': {
                printHistory(history);
                std::cout << "\n";
                break;
            }
            case 'K': {
                std::cout << "Thank you!\n";
                running = false;
                break;
            }
            default: {
                std::cout << "Unrecognized choice.\n\n";
                break;
            }
        }
    }

    return 0;
}