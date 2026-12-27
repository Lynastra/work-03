#pragma once
#include <cmath>

const double PI = 3.14159265358979323846;

// Подынтегральная функция без нормировки (как в работе 2)
inline double g(double x, double y)
{
    return std::exp(std::sin(PI * x) * std::cos(PI * y)) + 1.0;
}

// Сумма по строке (фиксированный x) с трапециевидными весами по y:
// граничные узлы с весом 1/2, внутренние с весом 1
inline double trap_row(double x, double a2, double b2, double h2, long long M)
{
    double r = 0.5 * (g(x, a2) + g(x, b2));
    for (long long j = 1; j < M; j++)
        r += g(x, a2 + j * h2);
    return r;
}

double exact_value();

double trap2d_seq(double a1, double b1, double a2, double b2, long long N, long long M);
double trap2d_omp_outer(double a1, double b1, double a2, double b2, long long N, long long M);
double trap2d_omp_dynamic(double a1, double b1, double a2, double b2, long long N, long long M);