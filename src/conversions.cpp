#include "conversions.h"

#include <cmath>
#include <iomanip>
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

CalcResult makeResult(double v) {
    if (std::isnan(v) || std::isinf(v)) {
        return makeError("Conversion result is out of range.");
    }
    CalcResult res;
    res.ok = true;
    res.value = v;
    res.textValue = formatDouble(v);
    return res;
}

CalcResult checkNonNegative(double val, const std::string& label) {
    if (std::isnan(val) || std::isinf(val)) {
        return makeError("Invalid numeric input.");
    }
    if (val < 0.0) {
        return makeError(label + " cannot be negative.");
    }
    CalcResult okRes;
    okRes.ok = true;
    return okRes;
}

} // namespace

CalcResult celsiusToFahrenheit(double c) {
    if (std::isnan(c) || std::isinf(c)) {
        return makeError("Invalid temperature input.");
    }
    return makeResult((c * 9.0 / 5.0) + 32.0);
}

CalcResult fahrenheitToCelsius(double f) {
    if (std::isnan(f) || std::isinf(f)) {
        return makeError("Invalid temperature input.");
    }
    return makeResult((f - 32.0) * 5.0 / 9.0);
}

CalcResult metersToFeet(double m) {
    CalcResult chk = checkNonNegative(m, "Length");
    if (!chk.ok) return chk;
    return makeResult(m / 0.3048);
}

CalcResult feetToMeters(double ft) {
    CalcResult chk = checkNonNegative(ft, "Length");
    if (!chk.ok) return chk;
    return makeResult(ft * 0.3048);
}

CalcResult milesToKilometers(double mi) {
    CalcResult chk = checkNonNegative(mi, "Length");
    if (!chk.ok) return chk;
    return makeResult(mi * 1.609344);
}

CalcResult kilometersToMiles(double km) {
    CalcResult chk = checkNonNegative(km, "Length");
    if (!chk.ok) return chk;
    return makeResult(km / 1.609344);
}

CalcResult centimetersToInches(double cm) {
    CalcResult chk = checkNonNegative(cm, "Length");
    if (!chk.ok) return chk;
    return makeResult(cm / 2.54);
}

CalcResult inchesToCentimeters(double inch) {
    CalcResult chk = checkNonNegative(inch, "Length");
    if (!chk.ok) return chk;
    return makeResult(inch * 2.54);
}

CalcResult cubicMetersToLiters(double m3) {
    CalcResult chk = checkNonNegative(m3, "Volume");
    if (!chk.ok) return chk;
    return makeResult(m3 * 1000.0);
}

CalcResult litersToCubicMeters(double liters) {
    CalcResult chk = checkNonNegative(liters, "Volume");
    if (!chk.ok) return chk;
    return makeResult(liters / 1000.0);
}