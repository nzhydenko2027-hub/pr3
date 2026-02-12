#ifndef CONVERTER_H
#define CONVERTER_H

#include <QString>

class Converter
{
public:
    enum class Mode {
        Length,
        Mass,
        Temperature
    };

    static double convert(double value,
                          Mode mode,
                          const QString& from,
                          const QString& to);

private:
    static double convertLength(double value,
                                const QString& from,
                                const QString& to);

    static double convertMass(double value,
                              const QString& from,
                              const QString& to);

    static double convertTemperature(double value,
                                     const QString& from,
                                     const QString& to);
};

#endif // CONVERTER_H
