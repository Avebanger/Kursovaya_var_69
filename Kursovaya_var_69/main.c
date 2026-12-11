#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include "Headers.h"

//диапозон X
#define X_MIN 20.0
#define X_MAX 180.0

//диапазон для рассчета кусочных функций Q
#define X_interval_1 60
#define X_interval_2 120

//база для рассчета погрешности
#define Q0 48.0
//Погрешность
#define lower_interval Q0 * 0.9 // 43.2 
#define upper_interval Q0 * 1.1 // 52.8 
//Имя файла с данными
#define FILE_NAME "data.txt"
//Количество чисел в файле с данными
#define FILE_LENGTH 70



int main()
{
	setlocale(LC_ALL,"RUS");

    printf("===============================================================\n");
    printf("|     Система мониторинга температуры теплообменника          |\n");      
    printf("===============================================================\n");
    printf("|  Введите значение X в градусах  (диапазон: %.0f...%.0f).       |\n", X_MIN, X_MAX);
    printf("| Программа рассчитает нормированный показатель Q и состояние.|\n");
    printf("===============================================================\n\n");
	double x = 0, Q;

    for (int i = 0; i < FILE_LENGTH; i++)
    {
        printf("%lf", read_file(FILE_NAME, i));
        x = read_file(FILE_NAME, i);
        Q = calc_q(x);

        printf("\n--- Результаты ---\n");
        printf(" X = %.2lf\n", x);
        printf(" Q(%.2lf) = %.2lf\n", x, Q);
        printf(" Допустимый диапазон Q: [%.2lf; %.2lf]\n", lower_interval, upper_interval);

        int status = check_state(Q);
        if (status == 1) {
            printf(" Состояние: Нормальное\n");
        }
        else
        {
            printf("Состояние: Критическое\n");
        }
    }
    return 0;
}

