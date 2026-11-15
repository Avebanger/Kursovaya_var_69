#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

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
#define upper_interval 48.0 * 1.1 // 52.8 

// Функция Рассчета Q 
// Контрольный пример X = 103,20 ; Q = 74,40 совпадает
double calc_q(double x);
// Функция определения состояния
int check_state(double Q);
// Функция Чтения входящих иксов
double read_file();


int main()
{
	setlocale(LC_ALL,"RUS");

    printf("===============================================================\n");
    printf("|     Система мониторинга температуры теплообменника          |\n");      
    printf("===============================================================\n");
    printf("|  Введите значение X в градусах  (диапазон: %.0f...%.0f).       |\n", X_MIN, X_MAX);
    printf("| Программа рассчитает нормированный показатель Q и состояние.|\n");
    printf("===============================================================\n\n");
	double x, Q;

    x = read_file();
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
        printf("Состояние: Критическое");
    }
    return 0;
}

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

double read_file()
{
    double x;
    printf(" Введите температуру теплообменника X: ");
    scanf("%lf",&x);
	return x;
}
