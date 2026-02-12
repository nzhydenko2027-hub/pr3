#include "converter.h"

double Converter::convert(double value,
                          Mode mode,
                          const QString& from,
                          const QString& to)
{
    if (mode == Mode::Length)
        return convertLength(value, from, to);

    if (mode == Mode::Mass)
        return convertMass(value, from, to);

    return convertTemperature(value, from, to);
}

double Converter::convertLength(double value,
                                const QString& from,
                                const QString& to)
{
    double meters = value;

    if (from == "km") meters = value * 1000.0;
    else if (from == "in") meters = value * 0.0254;
    else if (from == "ft") meters = value * 0.3048;
    else if (from == "mi") meters = value * 1609.344;

    if (to == "km") return meters / 1000.0;
    if (to == "in") return meters / 0.0254;
    if (to == "ft") return meters / 0.3048;
    if (to == "mi") return meters / 1609.344;

    return meters; // m
}
double Converter::convertMass(double value,
                              const QString& from,
                              const QString& to)
{
    double kg = value;

    if (from == "lb") kg = value * 0.45359237;
    else if (from == "oz") kg = value * 0.0283495231;

    if (to == "lb") return kg / 0.45359237;
    if (to == "oz") return kg / 0.0283495231;

    return kg; // kg
}

double Converter::convertTemperature(double value,
                                     const QString& from,
                                     const QString& to)
{
    double K = value;

    if (from == "C") K = value + 273.15;
    else if (from == "F")
        K = (value - 32) * 5.0/9.0 + 273.15;

    if (to == "C") return K - 273.15;
    if (to == "F") return (K - 273.15) * 9.0/5.0 + 32;

    return K; // Kelvin
}
