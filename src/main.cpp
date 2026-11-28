#include "conversions.h"
#include "history.h"
#include "math_ops.h"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

constexpr const char* kHistoryFile = "data/history.csv";
constexpr double kEuler = 2.71828182845904523536;
constexpr size_t kRuleWidth = 50;

struct LastDisplay {
    bool hasEntry = false;
    std::string mode = "Ready";
    std::string expression;
    std::string result = "0";
};

void enableAnsiIfWindows() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, mode);
        }
    }
#endif
}

void clearScreen() {
    std::cout << "\033[2J\033[3J\033[H" << std::flush;
}

void clearBadInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void pauseBeforeNextScreen() {
    std::cout << "\nPress Enter to continue...";
    clearBadInput();
    std::cin.get();
}

std::string truncateLine(const std::string& text, size_t maxLen) {
    if (text.size() <= maxLen) {
        return text;
    }
    if (maxLen >= 3) {
        return text.substr(0, maxLen - 3) + "...";
    }
    return text.substr(0, maxLen);
}

void printRule() {
    std::cout << std::string(kRuleWidth, '=') << "\n";
}

void printLatestDisplay(const LastDisplay& last) {
    if (!last.hasEntry) {
        std::cout << "[Ready] 0\n";
    } else {
        std::string topLine = "[" + last.mode + "] " + last.expression;
        std::string ansLine = "= " + last.result;
        std::cout << truncateLine(topLine, kRuleWidth) << "\n"
                  << truncateLine(ansLine, kRuleWidth) << "\n";
    }
}

void printTwoColumns(const std::vector<std::pair<std::string, std::string>>& rows, size_t colWidth = 25) {
    for (const auto& [left, right] : rows) {
        std::cout << std::left << std::setw(static_cast<int>(colWidth)) << left
                  << std::left << std::setw(static_cast<int>(colWidth)) << right << "\n";
    }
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
            // Retry on invalid input
        }
        std::cout << "Enter a valid number or 'e'.\n";
    }
}

void recordResult(const std::string& mode,
                  const std::string& expr,
                  const CalcResult& res,
                  std::vector<HistoryEntry>& history,
                  LastDisplay& lastDisplay) {
    std::string formatted = formatCalcResult(res);
    std::cout << "\nResult: " << formatted << "\n";

    HistoryEntry entry{mode, expr, formatted};
    history.push_back(entry);
    lastDisplay = LastDisplay{true, mode, expr, formatted};

    if (!appendHistoryToCsv(kHistoryFile, entry)) {
        std::cout << "[Warning] Could not append entry to " << kHistoryFile << "\n";
    }
}

void handleConversionsMenu(std::vector<HistoryEntry>& history, LastDisplay& lastDisplay) {
    const std::vector<std::pair<std::string, std::string>> conversionRows = {
        {"[1] C -> F",         "[2] F -> C"},
        {"[3] m -> ft",        "[4] ft -> m"},
        {"[5] mi -> km",       "[6] km -> mi"},
        {"[7] cm -> in",       "[8] in -> cm"},
        {"[9] m^3 -> L",       "[0] L -> m^3"}
    };

    bool inConversions = true;
    while (inConversions) {
        clearScreen();
        printRule();
        printLatestDisplay(lastDisplay);
        printRule();
        printTwoColumns(conversionRows);
        std::cout << "\n[B] Back to Main Menu\n";
        printRule();
        std::cout << "Made by De Leon & Lobo | SE11 \n\nSelection: ";

        char subChoice = '\0';
        if (!(std::cin >> subChoice)) {
            clearBadInput();
            continue;
        }
        subChoice = static_cast<char>(std::toupper(static_cast<unsigned char>(subChoice)));
        clearScreen();

        double val = 0.0;
        std::ostringstream expr;

        switch (subChoice) {
            case '1':
                readDouble("Enter Celsius: ", val);
                expr << val << " C -> F";
                recordResult("Temperature", expr.str(), celsiusToFahrenheit(val), history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            case '2':
                readDouble("Enter Fahrenheit: ", val);
                expr << val << " F -> C";
                recordResult("Temperature", expr.str(), fahrenheitToCelsius(val), history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            case '3':
                readDouble("Enter Meters: ", val);
                expr << val << " m -> ft";
                recordResult("Length", expr.str(), metersToFeet(val), history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            case '4':
                readDouble("Enter Feet: ", val);
                expr << val << " ft -> m";
                recordResult("Length", expr.str(), feetToMeters(val), history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            case '5':
                readDouble("Enter Miles: ", val);
                expr << val << " mi -> km";
                recordResult("Length", expr.str(), milesToKilometers(val), history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            case '6':
                readDouble("Enter Kilometers: ", val);
                expr << val << " km -> mi";
                recordResult("Length", expr.str(), kilometersToMiles(val), history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            case '7':
                readDouble("Enter Centimeters: ", val);
                expr << val << " cm -> in";
                recordResult("Length", expr.str(), centimetersToInches(val), history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            case '8':
                readDouble("Enter Inches: ", val);
                expr << val << " in -> cm";
                recordResult("Length", expr.str(), inchesToCentimeters(val), history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            case '9':
                readDouble("Enter Cubic Meters (m^3): ", val);
                expr << val << " m^3 -> L";
                recordResult("Volume", expr.str(), cubicMetersToLiters(val), history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            case '0':
                readDouble("Enter Liters (L): ", val);
                expr << val << " L -> m^3";
                recordResult("Volume", expr.str(), litersToCubicMeters(val), history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            case 'B':
                inConversions = false;
                break;
            default:
                std::cout << "Unrecognized conversion option.\n";
                pauseBeforeNextScreen();
                break;
        }
    }
}

} // namespace

int main() {
    enableAnsiIfWindows();

    std::vector<HistoryEntry> history;
    if (!loadHistoryFromCsv(kHistoryFile, history)) {
        std::cout << "[Warning] Could not read existing history from " << kHistoryFile << "\n";
    }

    LastDisplay lastDisplay;
    if (!history.empty()) {
        const HistoryEntry& latest = history.back();
        lastDisplay = LastDisplay{true, latest.mode, latest.expression, latest.result};
    }

    const std::vector<std::pair<std::string, std::string>> mainRows = {
        {"[A] Arithmetic",       "[B] Exponent"},
        {"[C] Radical",          "[D] Logarithm"},
        {"[E] Arithmetic Ser.",  "[F] Geometric Ser."},
        {"[G] Geo. Finite Seq.", "[H] Factorial"},
        {"[I] Permutations (nPr)","[J] Combinations (nCr)"},
        {"[K] Unit Conversions", "[L] View CSV History"}
    };

    bool running = true;
    while (running) {
        clearScreen();
        printRule();
        printLatestDisplay(lastDisplay);
        printRule();
        printTwoColumns(mainRows);
        std::cout << "\n[M] Exit\n";
        printRule();
        std::cout << "Made by De Leon & Lobo | SE11 \n\nSelection: ";

        char choice = '\0';
        if (!(std::cin >> choice)) {
            clearBadInput();
            continue;
        }
        choice = static_cast<char>(std::toupper(static_cast<unsigned char>(choice)));
        clearScreen();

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
                recordResult("Arithmetic", expr.str(), res, history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            }
            case 'B': {
                double base = 0.0, expVal = 0.0;
                readDouble("Enter base: ", base);
                readDouble("Enter exponent: ", expVal);

                CalcResult res = calcPower(base, expVal);
                std::ostringstream expr;
                expr << base << "^" << expVal;
                recordResult("Exponent", expr.str(), res, history, lastDisplay);
                pauseBeforeNextScreen();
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
                recordResult("Radical", expr.str(), res, history, lastDisplay);
                pauseBeforeNextScreen();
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
                recordResult("Logarithm", expr.str(), res, history, lastDisplay);
                pauseBeforeNextScreen();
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
                recordResult("Arithmetic Series", expr.str(), res, history, lastDisplay);
                pauseBeforeNextScreen();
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
                recordResult("Geometric Series", expr.str(), res, history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            }
            case 'G': {
                double a = 0.0, r = 0.0;
                int n = 0;
                readDouble("Enter first term (a): ", a);
                readDouble("Enter common ratio (r): ", r);
                readInt("Enter number of terms (n): ", n);

                CalcResult res = calcGeometricSequence(a, r, n);
                std::ostringstream expr;
                expr << "GeoSeq(a=" << a << ", r=" << r << ", n=" << n << ")";
                recordResult("Geometric Sequence", expr.str(), res, history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            }
            case 'H': {
                int n = 0;
                readInt("Enter n: ", n);

                CalcResult res = calcFactorial(n);
                std::ostringstream expr;
                expr << n << "!";
                recordResult("Factorial", expr.str(), res, history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            }
            case 'I': {
                int n = 0, r = 0;
                readInt("Enter n: ", n);
                readInt("Enter r: ", r);

                CalcResult res = calcPermutation(n, r);
                std::ostringstream expr;
                expr << n << "P" << r;
                recordResult("Permutation", expr.str(), res, history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            }
            case 'J': {
                int n = 0, r = 0;
                readInt("Enter n: ", n);
                readInt("Enter r: ", r);

                CalcResult res = calcCombination(n, r);
                std::ostringstream expr;
                expr << n << "C" << r;
                recordResult("Combination", expr.str(), res, history, lastDisplay);
                pauseBeforeNextScreen();
                break;
            }
            case 'K': {
                handleConversionsMenu(history, lastDisplay);
                break;
            }
            case 'L': {
                printHistory(history);
                pauseBeforeNextScreen();
                break;
            }
            case 'M': {
                std::cout << "Thank you!\n";
                running = false;
                break;
            }
            default: {
                std::cout << "Unrecognized choice.\n";
                pauseBeforeNextScreen();
                break;
            }
        }
    }

    return 0;
}