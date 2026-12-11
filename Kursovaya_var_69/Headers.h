#pragma once
// Функция Рассчета Q 
// Контрольный пример X = 103,20 ; Q = 74,40 совпадает
double calc_q(double x);
// Функция определения состояния
int check_state(double Q);
// Функция Чтения входящих иксов
double read_file(char* fn, int index);