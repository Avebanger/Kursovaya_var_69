#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>

//диапозон X
#define X_MIN 20.0
#define X_MAX 180.0

//диапазон для рассчета кусочных функций Q
#define X_interval_1 60
#define X_interval_2 120

//база для рассчета погрешности
#define Q0 48.0
//Погрешность
#define lower_interval 48.0 * 0.9 // 43.2 
#define upper_interval 48.0 * 1.1 // 52.8 \

double calc_q(double x) {
	if (x < X_interval_1)
	{
		return 3.0 * log(x - 60.0 + 2.0) + 10.0;
	}
	if ((x >= X_interval_1) && (x <= X_interval_2))
	{
		return 2 * (x - 90) + 48;
	}
	if (x > X_interval_2)
	{
		return 5 * sqrt(x - 120 + 1) + 58;
	}
}

int check_state(double Q)
{

	if (Q >= lower_interval && Q <= upper_interval)
	{
		return 1; // Нормальное состояние
	}
	else
	{
		return 0; // Критическое состояние
	}
}

double read_file(char* fn, int index)
{
	FILE* file;
	if ((file = fopen(fn, "r")) == NULL) {
		printf("ОШИБКА СКАНИРОВАНИЯ ФАЙЛА\n");
		return 0.0;
	}
	else
	{
		file = fopen(fn, "r");
	}

	char line[100];
	double arr[70];
	for (int i = 0;fgets(line, sizeof(line), file) != NULL;i++) {
		arr[i] = atof(line);
	}
	fclose(file);
	return arr[index];
}