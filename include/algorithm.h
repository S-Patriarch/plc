/* Copyright (C) 2025-2026, S-Patriarch
   This file is part of the PLC library.  */

/*
 *      Patriarch Library C:                            <algorithm.h>
 */

#ifndef __PLC_ALGORITHM_H
#define __PLC_ALGORITHM_H       1

#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <plc/plcdef.h>
#include <plc/string.h>

P_BEGIN_DECLS

/* Поиск первого установленного бита в слове.
   Функция начинает поиск с младшего бита.
   Возвращает индекс, начиная с 0.  */
static inline unsigned long
p_ffs(unsigned long word) P_NOEXCEPT
{
        int num = 0;

#if __BITS_PER_LONG == 64
        if ((word & 0xffffffff) == 0) {
                num += 32;
                word >>= 32;
        }
#endif
        if ((word & 0xffff) == 0) {
                num += 16;
                word >>= 16;
        }
        if ((word & 0xff) == 0) {
                num += 8;
                word >>= 8;
        }
        if ((word & 0xf) == 0) {
                num += 4;
                word >>= 4;
        }
        if ((word & 0x3) == 0) {
                num += 2;
                word >>= 2;
        }
        if ((word & 0x1) == 0)
                num += 1;

        return(num);
}

/* Поиск старшего установленного бита в слове.  */
static inline unsigned long
p_fls(unsigned long x) P_NOEXCEPT
{
        return((sizeof(x) * 8) - 1 - __builtin_clzl(x));
}

/* Преобразование 2-ного числа в 10-ное.  */
extern int p_bintodec (long long bin_number) P_NOEXCEPT;

/* Преобразование 10-ного числа в 2-ное.  */
extern long long p_dectobin (int dec_number) P_NOEXCEPT;

/* Преобразование 8-ного числа в 10-ное.  */
extern int p_octtodec (int oct_number) P_NOEXCEPT;

/* Преобразование 10-ного числа в 8-ное.  */
extern int p_dectooct (int dec_number) P_NOEXCEPT;

/* Преобразование 2-ного числа в 8-ное.  */
extern int p_bintooct (long long bin_number) P_NOEXCEPT;

/* Преобразование 8-ного числа в 2-ное.  */
extern long long p_octtobin (int oct_number) P_NOEXCEPT;

/* Функции p_bintohex и p_hextobin возвращают результирующую
   строку, память которой в последствии необходимо освободить.
   Пример:
        res = p_bintohex(input);
        ...
        free(res);  */
/* Преобразование 2-ного числа в 16-ное.  */
extern char *p_bintohex (char bin_number[]) P_NOEXCEPT;
/* Преобразование 16-ного числа в 2-ное.  */
extern char *p_hextobin (char hex_number[]) P_NOEXCEPT;

/* Бинарное возведение в степень.  */
extern int p_powi (int base, int exponentnt) P_NOEXCEPT;

/* Генерация случайного числа.  */
extern int p_random_int (int min, int max) P_NOEXCEPT;

/* Инициализация состояния генератора случайных чисел.
   Вызывается перед первым использованием.  */
extern void p_xorshift32_init (uint32_t seed) P_NOEXCEPT;

/* Генерация следующего случайного числа.
   Данный алгоритм был предложен в 2003 году Джордж Марсалья.  */
extern uint32_t p_xorshift32 (void) P_NOEXCEPT;

/* Упаковка 8 значений bool в 1 байт.  */
extern uint8_t p_pack_bools (bool b1, bool b2, bool b3, bool b4,
                             bool b5, bool b6, bool b7, bool b8) P_NOEXCEPT;

/* Распаковка 1 байта на 8 значений типа bool.  */
extern void p_unpack_bools (uint8_t p,                            
                            bool *b1, bool *b2, bool *b3, bool *b4,
                            bool *b5, bool *b6, bool *b7, bool *b8) P_NOEXCEPT;

/* Упаковка 8 значений unsigned char в 1 байт.  */
extern void p_pack_chars (unsigned char *p,
                          unsigned char c1, unsigned char c2, 
                          unsigned char c3, unsigned char c4, 
                          unsigned char c5, unsigned char c6, 
                          unsigned char c7, unsigned char c8) P_NOEXCEPT;

/* Распаковка 1 байта на 8 значений типа unsigned char.  */
extern void p_unpack_chars (unsigned char p,
                            unsigned char *c1, unsigned char *c2, 
                            unsigned char *c3, unsigned char *c4, 
                            unsigned char *c5, unsigned char *c6, 
                            unsigned char *c7, unsigned char *c8) P_NOEXCEPT;

/* Умножение с защитой от переполнения.
   Работает всегда, но медленно (O(log b))  */
extern unsigned long long int p_mod_mul (unsigned long long int a,
                                         unsigned long long int b,
                                         unsigned long long int mod) P_NOEXCEPT;

/* Быстрое возведение в степень по модулю.  */
extern unsigned long long int p_mod_pow (unsigned long long int base,
                                         unsigned long long int exp,
                                         unsigned long long int mod) P_NOEXCEPT;

/* Определяет, является ли число 'a' доказательством составности n.
   Тест Миллера-Рабина.
   Если ни одно из последовательных возведений в квадрат не дало n-1,
   значит 'a' - свидетель того, что n является составным числом.
   Возвращает 0 если a не свидетель (n, возможно, простое), 
              1 если a - свидетель составности n.  */
extern unsigned char p_witness (unsigned long long int a,
                                unsigned long long int n) P_NOEXCEPT;

/* Находит позицию младшего установленного бита.
   Нахождение производится с помощью одного умножения и одного обращения к
   таблице.  Константа 0x077CB531 выбрана не случайно.  Это последовательность
   де Брейна.  Если умножить ее на изолированный бит, старшие биты образуют
   уникальный паттерн для каждой возможной позиции бита.  Одно умножение
   заменяет целый цикл.  */
extern int p_lowest_setbit (uint32_t v) P_NOEXCEPT;

/* Суммирование чисел с плавающей точкой.
   Уильям Кэхэн предложил эту идею в 1965 году.  Он также разработал стандарт
   IEEE 754 для предоставления чисел с плавающей точкой.  Алгоритм суммирования
   Кэхэна сохраняет информацию об утерянных битах и добавляет ее обратно в
   следующие вычисления.  Данный алгоритм особенно полезен при суммировании
   большого количества чисел или чисел с сильно различающимися порядками, так
   как он компенсирует ошибки округления.
   Аргументы:
        float nums[] = { 0.1f, 0.2f, 0.3f, 0.4f, 0.5f };
        int count = sizeof(nums) / sizeof(nums[0]);  */
extern float p_kahansum (float *nums, int count) P_NOEXCEPT;

/* Округление вверх до ближайшей степени двойки.
   Округление производится с помощью нескольких побитовых операций.
   Классический битовый трюк, который десятилетиями используется в
   аллокаторах, хеш-таблицах и при управлении памятью.  */
extern unsigned p_next_pow2 (unsigned v) P_NOEXCEPT;

/* Получает следующее целое число с точно таким же количеством
   установленных битов.  
   Данный битовый трюк Госпера (Gosper's hack) был впервые описанн 
   в 1970-х годах.  Этот алгоритм позволяет эффективно перебирать
   комбинации с помощью побитовых операций вместо рекурсии.  */
extern unsigned p_next_same_bits (unsigned x) P_NOEXCEPT;

/* Подсчитывает количество установленных битов.
   Автор алгоритма Брайан Керниган.  */
extern int p_count_set_bits (uint64_t n) P_NOEXCEPT;

/* Определяет, является ли число степенью двойки.
   Возвращает 1 - да, 0 - нет.  */
extern unsigned char p_is_pow2 (unsigned int n) P_NOEXCEPT;

/* Определяет, является ли число четным.
   Четное число - это целое число, которое делится на 2 без остатка.
   Возвращает 1 - да, 0 - нет.  */
extern unsigned char p_is_even (unsigned int n) P_NOEXCEPT;

/* Находит наибольший общий делитель.
   Бинарный алгоритм Евклида (НОД). 
   Вместо затратных операций деления он использует побитовые сдвиги,
   вычитание и простые сравнения.  */
extern unsigned long p_gcd (unsigned long a, unsigned long b) P_NOEXCEPT;

/* Обмен местами двух целых чисел.
   Без использования третьей временной переменной и без риска 
   арифметического переполнения.  */
extern void p_swap_int (int *a, int *b) P_NOEXCEPT;

/* Суммирует два целых числа.
   Алгоритм не использует оператор +.
   XOR вычисляет сумму без учета переносов, AND определяет биты переноса, 
   а сдвиг в лево перемещает их на нужные позиции.  Операция повторяется 
   до тех пор, пока переносы не исчезнут.  */
extern int p_add_int (int a, int b) P_NOEXCEPT;

/* Алгоритм окружности Минского.
   Этот знаменитый алгоритм придуман Марвином Минским в 1960-х годах.
   Он предназначен для сверхбыстрого рисования окружности (или очень
   круглых эллипсов) на экране без использования сложных
   тригонометрических функций вроде синусов и косинусов.  */
extern void p_minsky (int *x, int *y) P_NOEXCEPT;

/* Случайное перемешивание массива.
   Эта функция реализует алгоритм Фишера-Йется - классический и наиболее
   эффективный способ случайного перемешивания массива (перетасовки).
   Он берет массив a из n целых чисел и случайным образом меняет порядок
   элементов местами.  Это аналог тасования колоды карт.  */
extern void p_shuffle (int *a, int n) P_NOEXCEPT;

/* Нечеткий поиск подстроки.
   Алгоритм Bitap для нечеткого поиска строк обычно подразумевает
   двумерную матрицу Левенштейна, выделение памяти в куче, постоянные
   ошибки предсказания ветвлений и так далее.  При обработке каждого
   символа все 64 состояния обновляются параллельно с помощью одних
   лишь побитовых операций.  Ни одного условного перехода. 
   text - строка, в которой ищем;
   pattern - искомая подстрока;
   k - максимальное количество допустимых ошибок (расхождений).
   Возвращает (целое число) - индекс первого символа в строке text, с
   которого начинается найденное вхождение, удовлетворяющее заданным
   условиям (с учетом допустимого количества ошибок k),
   -1 если вхождение не найдено, либо если входные параметры некорректны
   (например, длина паттерна равна 0, превышает 64 символа или допустимое
   число ошибок k > 64).  */
extern ptrdiff_t p_bitap_fuzzy (char const *text, char const *pattern,
                                size_t k) P_NOEXCEPT;

/* Вычисляет обратный квадратный корень.  */
extern float p_rsqrt (float number) P_NOEXCEPT;

/* Вычисляет целочисленный квадратный корень.
   Алгоритм Гая Стиля вычисляет целочисленный квадратный корень без
   операций с плавающей точкой.  */
extern unsigned long p_sqrt_int (unsigned long x) P_NOEXCEPT;

P_END_DECLS

#endif /* algorithm.h  */
