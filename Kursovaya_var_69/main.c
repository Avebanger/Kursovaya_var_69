#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include "Headers.h"

int main()
{
    setlocale(LC_ALL, "RUS");
    int step_mode = 0; // 0 — автоматический режим, 1 — пошаговый режим

    printf("===============================================================\n");
    printf("|     Система мониторинга температуры теплообменника          |\n");
    printf("===============================================================\n");
    printf("| Диапазон входного параметра X: [%.0f; %.0f]                    |\n", X_MIN, X_MAX);
    printf("| Допустимый диапазон Q: [%.2f; %.2f] (Q0 = %.1f +- 10%%)    |\n", lower_interval, upper_interval, Q0);
    printf("===============================================================\n\n");

    // выбор режима считывания
    printf("Выберите режим считывания данных из файла '%s':\n", FILE_NAME);
    printf("  1 — Постепенное (пошаговое) считывание\n");
    printf("  2 — Одновременное (автоматическое) считывание всех данных\n");
    printf("Ваш выбор: ");

    int menu_choice; // 1 - ручной вывод, 2 - автоматический

    if (scanf("%d", &menu_choice) != 1 && menu_choice != 2) {
        printf("Некорректный ввод. Запущен автоматический режим.\n");
        menu_choice = 2;
    }
    step_mode = (menu_choice == 1) ? 1 : 0;

    FILE* file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("КРИТИЧЕСКАЯ ОШИБКА: не удалось открыть файл '%s'.\n", FILE_NAME);
        return 1;
    }

    double x = 0.0;
    int count = 0;
    int stopped_by_user = 0;

    // начало цикла потокового считывания
    while (read_next(file, &x)) 
    {
        // если режим шаганий = 1 то каждый раз происходит запрос для action (1 | 2) если 0 то конец проги, а 2 - автоматом проходит и заканчивает прогу
        if (step_mode == 1) 
        {
            char action = '1';
            printf("\n[Управление] 1 — считать следующее | 2 — продолжить автоматически | 0 — закончить: ");
            scanf(" %c", &action);
            if (action == '0') {
                stopped_by_user = 1;
                break;
            }
            else if (action == '2') {
                step_mode = 0;
                printf("Переход в автоматический режим до конца файла...\n");
            }
            else {
                printf("Неизвестная команда '%c', выполняется чтение следующего элемента.\n", action);
            }
        }


        count++;
        printf("\n--- Запись #%d ---\n", count);
        printf(" X = %.2lf\n", x);

        if (x < X_MIN || x > X_MAX) {
            printf(" Статус: ОШИБКА — значение X выходит за допустимый диапазон [%.2f; %.2f].\n",
                X_MIN, X_MAX);
            continue;
        }

        double Q = calc_q(x);
        if (!isfinite(Q)) {
            // это здесь на всякий случай если данные в файле станут ниже 58.5
            printf(" Статус: ОШИБКА ВЫЧИСЛЕНИЯ — значение Q не определено (x <= 58.0).\n");
            continue;
        }

        int status = check_state(Q, lower_interval, upper_interval);

        printf(" Q(%.2f) = %.2f\n", x, Q);
        if (status == 1) {
            printf(" Состояние: Нормальное\n");
        }
        else {
            printf(" Состояние: Критическое\n");
        }
    } // цикл потокового чтения кончился

    // вывод завершения работы проги
    if (stopped_by_user) {
        printf("\nЧтение остановлено пользователем. Обработано записей: %d.\n", count);
    }
    else if (!feof(file)) {
        printf("\nВНИМАНИЕ: чтение остановлено из-за некорректного формата данных в файле.\n");
    }
    else if (count == 0) {
        printf("\nФайл '%s' пуст — данных для обработки не найдено.\n", FILE_NAME);
    }
    else {
        printf("\nОбработка завершена (EOF). Всего обработано записей: %d.\n", count);
    }

    fclose(file);
    return 0;
}
