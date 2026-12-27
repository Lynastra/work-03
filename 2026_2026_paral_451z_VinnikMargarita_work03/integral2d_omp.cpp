#include <omp.h>
#include "integral2d.h"

// Параллелим цикл по строкам, расписание static (по умолчанию)
double trap2d_omp_outer(double a1, double b1, double a2, double b2, long long N, long long M)
{
    double h1 = (b1 - a1) / N;
    double h2 = (b2 - a2) / M;
    double sum = 0.0;
    long long i;

#pragma omp parallel for reduction(+: sum)
    for (i = 0; i <= N; i++)
    {
        double x = a1 + i * h1;                              // объявлено внутри, значит private
        double w = (i == 0 || i == N) ? 0.5 : 1.0;
        sum += w * trap_row(x, a2, b2, h2, M);
    }
    return sum * h1 * h2 / ((b1 - a1) * (b2 - a2));
}

// То же, но с динамическим распределением строк блоками по 8
double trap2d_omp_dynamic(double a1, double b1, double a2, double b2, long long N, long long M)
{
    double h1 = (b1 - a1) / N;
    double h2 = (b2 - a2) / M;
    double sum = 0.0;
    long long i;

#pragma omp parallel for reduction(+: sum) schedule(dynamic, 8)
    for (i = 0; i <= N; i++)
    {
        double x = a1 + i * h1;
        double w = (i == 0 || i == N) ? 0.5 : 1.0;
        sum += w * trap_row(x, a2, b2, h2, M);
    }
    return sum * h1 * h2 / ((b1 - a1) * (b2 - a2));
}