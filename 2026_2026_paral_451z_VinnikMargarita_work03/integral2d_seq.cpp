#include "integral2d.h"

// Точное значение по ряду (область [0,16]x[0,16] содержит целое число периодов)
double exact_value()
{
    double term = 1.0, s = 1.0;
    for (int k = 1; k < 20; k++)
    {
        term *= (2.0 * k - 1.0) / (8.0 * k * k * k);
        s += term;
    }
    return 1.0 + s;
}

double trap2d_seq(double a1, double b1, double a2, double b2, long long N, long long M)
{
    double h1 = (b1 - a1) / N;
    double h2 = (b2 - a2) / M;
    double sum = 0.0;

    for (long long i = 0; i <= N; i++)
    {
        double x = a1 + i * h1;
        double w = (i == 0 || i == N) ? 0.5 : 1.0;
        sum += w * trap_row(x, a2, b2, h2, M);
    }
    return sum * h1 * h2 / ((b1 - a1) * (b2 - a2));
}