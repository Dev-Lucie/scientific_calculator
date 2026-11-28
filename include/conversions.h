#ifndef CONVERSIONS_H
#define CONVERSIONS_H

#include "math_ops.h"

// Temperature
CalcResult celsiusToFahrenheit(double c);
CalcResult fahrenheitToCelsius(double f);

// Length
CalcResult metersToFeet(double m);
CalcResult feetToMeters(double ft);
CalcResult milesToKilometers(double mi);
CalcResult kilometersToMiles(double km);
CalcResult centimetersToInches(double cm);
CalcResult inchesToCentimeters(double inch);

// Volume
CalcResult cubicMetersToLiters(double m3);
CalcResult litersToCubicMeters(double liters);

#endif // CONVERSIONS_H