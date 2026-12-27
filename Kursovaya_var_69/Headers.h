#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

// диапазон X
#define X_MIN 20.0
#define X_MAX 180.0

// диапазон для расчёта кусочных функций Q
#define X_interval_1 60
#define X_interval_2 120

// база для расчёта погрешности
#define Q0 48.0

// погрешность по умолчанию
#define lower_interval (Q0 * 0.9) // 43.2
#define upper_interval (Q0 * 1.1) // 52.8

// имя файла с данными
#define FILE_NAME "data.txt"

// функция расчёта Q
double calc_q(double x);

// функция определения состояния с передачей интервалов для контроля
int check_state(double Q, double lcl, double ucl);

// потоковое чтение следующего значения из открытого (1 раз) файла
int read_next(FILE* file, double* x);
