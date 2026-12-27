#define _CRT_SECURE_NO_WARNINGS
#include "Headers.h"
#include <math.h>

double calc_q(double x)
{
    if (x < X_interval_1) {
        return 3.0 * log(x - 60.0 + 2.0) + 10.0;
    }
    if ((x >= X_interval_1) && (x <= X_interval_2)) {
        return 2 * (x - 90) + 48;
    }
    return 5 * sqrt(x - 120 + 1) + 58;
}

int check_state(double Q, double lcl, double ucl)
{
    if (Q >= lcl && Q <= ucl) {
        return 1; // нормальное состояние
    }
    return 0; // критическое состояние
}

int read_next(FILE* file, double* x)
{
    if (file == NULL || x == NULL) {
        return 0;
    }
    return fscanf(file, "%lf", x) == 1;
}
