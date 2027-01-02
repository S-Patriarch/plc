/* Copyright (C) 2026, S-Patriarch
   This file is part of the PLC library.  */

/*
 *      Patriarch Library C:                            <crypto.h>
 */

#ifndef __PLC_CRYPTO_H
#define __PLC_CRYPTO_H  1

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>
#include <plc/plcdef.h>

P_BEGIN_DECLS

/* Функция хэширования строки.
   Авторство приписывается Дэниэлу Дж. Бернстайну.
   Для каждого символа в строке (или каждого байта многобайтного символа UTF-8)
   вычисленный ранее результат умножается на 33 и к произведению прибавляется
   текущий символ (или байт). 
   С высокой вероятностью произойдет переполнение переменной типа
   unsigned int, в которой хэш сохраняется, но это всего лишь еще один неявный
   детерминированный шаг алгоритма.  */
extern unsigned int p_strhash32 (const char *s) P_NOEXCEPT;
extern unsigned long long p_strhash64 (const char *s) P_NOEXCEPT;

/* Хэширование списка указателей  */
extern unsigned int p_ptr_list_hash (void **in) P_NOEXCEPT;

/* Функции p_crle и p_drle сжимают и востанавливают строки с помощью RLE
   (Run-Length Encoding).
   Пример входной строки: AAAABBBCCDAA
   Ожидаемый выход:       4A3B2C1D2A
   Возвращают 0 при успешном завершении, -1 при ошибке.  */
extern int p_crle (const char *s, char *out) P_NOEXCEPT;
extern int p_drle (const char *s, char *out) P_NOEXCEPT;

/* Функции p_crle_simple и p_drle_simple простого побайтового сжатия и 
   распаковки RLE.
   RLE для байтов (подходит для данных, где много повторяющихся байтов).
   Принимают указатели на входные данные и их размер, а также указатели на
   выходные буферы и ех размеры, которые изменяются.
   Возвращают размер сжатых и распакованных данных, при ошибке -1.  */
extern int p_crle_simple (const unsigned char *input, int input_size,
                          unsigned char *output, int output_max_size) 
        P_NOEXCEPT;
extern int p_drle_simple (const unsigned char *input, int input_size,
                          unsigned char *output, int output_max_size) 
        P_NOEXCEPT;

#define P_ESCAPE_BYTE   0xFF

/* Функции p_crle_escape и p_drle_escape побайтового сжатия и распаковки RLE 
   с Escape-символом.
   RLE для битов (более бинарный подход, с использованием специального 
   байт-маркера, чтобы отличить сжатые серии от одиночных "сырых" байт).
   Принимают указатели на входные данные и их размер, а также указатели на
   выходные буферы и ех размеры, которые изменяются.
   Формат кода:
        - Серия:        [0xFF][счетчик][байт]
        - Одиночный:    просто [байт] (если байт не 0xFF)
        - oxFF:         [0xFF][0x00] (специальное обозначение для самого 
                                      байта 0xFF)
   Возвращают размер сжатых и распакованных данных, при ошибке -1.  */
extern int p_crle_escape (const unsigned char *input, int input_size,
                          unsigned char *output, int output_max_size) 
        P_NOEXCEPT;
extern int p_drle_escape (const unsigned char *input, int input_size,
                          unsigned char *output, int output_max_size) 
        P_NOEXCEPT;

/* Подсчет количества единичных (установленных) битов в 64-битном числе
   (также известно как population count, popcount, или вес Хэмминга).
   Этот алгоритм (метод Wilkes-Wheeler-Gill) был опубликован в 1957 году.
   Он считает все 64 бита параллельно с помощью арифметики над битовыми масками,
   вместо того чтобы проходить по каждому биту в цикле. 
   Функция принимает 64-битное беззнаковое число и возвращает количество битов,
   равных 1. 
   Например:
        p_popcnt64(0b1011)              -> 3
        p_popcnt64(0)                   -> 0
        p_popcnt64(0xFFFFFFFFFFFFFFFF)  -> 64
   
   Пример использования:
   unsigned long long int value = 0x0F0F0F0F0F0F0F0F;
   int bs = p_popcnt64(value); // 32 (каждая маска 0xF дает 4 бита x 8 байт)  */
extern unsigned long long int p_popcnt64 (unsigned long long int x) P_NOEXCEPT;

/* Функции p_adler32 и p_adler64 вычисляют хеш.

   Adler-32 вычисляет 32-битный хеш как b*65536+a, где модуль - простое число
   65521.  Значение NMAX = 5552 гарантирует, что b не переполнит 32 бита между
   взятиями модуля.
   Adler-64 использует 64-битные накопители и модуль 4294967291 (наибольшее
   32-битное простое).  Результат упаковывается как (b<<32)|a в uint64_t.
   В отличии от нестандартных реализаций с модулем 2^32, здесь используется
   настоящее простое число для лучшего распределения.

   Описание реализации:
   - обработка данных блоками (chunking) для эффективности на длинных буферах;
   - корректное вычисление модуля для предотвращения переполнения.

   Возможное применение:
   - Adler-32 используется в zlib/gzip для быстрой проверки целостности сжатых
     данных;
   - сетевые протоколы : легковестная альтернатива CRC32;
   - дедупликация данных : быстрый предварительный хеш для поиска дубликатов;
   - хеш-таблицы : при невысоких требованиях к криптостойкости. 

   Adler - это контрольная сумма, а не криптографический хеш.  Для безопасности
   следует использовать SHA-256 или BLAKE2.  */

/* Константы для Adler-32  */
#define P_ADLER32_MOD   (65521)
#define P_ADLER32_NMAX  (5552)  /* максимальное количество байт, которое можно
                                   обработать без деления  */

/* Константы для Adler-64  */
#define P_ADLER64_MOD   (4294967291ULL)  /* наибольшее простое число < 2^32  */
#define P_ADLER64_NMAX  (2097151ULL)     /* (2^32 - 1) / P_ADLER64_MOD, 
                                            округленный для безопасности  */

extern uint32_t p_adler32 (const unsigned char *buf, size_t len) P_NOEXCEPT;
extern uint64_t p_adler64 (const unsigned char *buf, size_t len) P_NOEXCEPT;

/* Функции p_djb2_hash32 и p_djb2_hash64 вычисляют хеш по алгоритму
   Д. Дж. Бернштейна (djb2).
  
   Этот алгоритм широко известен как djb2, создан Дэниелом Джулиусом
   Бернштейном и часто применяется в хеш-таблицах благодаря своей простоте и
   хорошему распределению для строковых данных.

   Описание алгоритма:
   - начальное значение хеша: 5381;
   - для каждого байта: hash = hash * 33 + byte;
   - умножение на 33 оптимизировано через сдвиги: (hash << 5) + hash;
   - используется беззнаковая арифметика с естественным переполнением.  
 
   buf - указатель на буфер данных
   len - размер буфера в байтах
   возвращают 32-битное или 64-битное хеш-значение  */
extern uint32_t p_djb2_hash32 (const unsigned char *buf, size_t len) P_NOEXCEPT;
extern uint64_t p_djb2_hash64 (const unsigned char *buf, size_t len) P_NOEXCEPT;

/* Финальный этап хеша - лавинное перемешивание.
   Перемешивает оставшиеся биты, чтобы небольшие изменения распространялись
   повсюду.  Помогает равномерно распределять близкие значения хеша.  
   Изменение всего одного бита входных данных приводит к изменению почти каждого
   бита в выходном хеше.  */
extern unsigned int p_avalanche (unsigned int h) P_NOEXCEPT;

/* Хеш-функция Сальваторе Санфилиппо.
   Функция перемещает байты с помощью побитового XOR и циклических сдвигов,
   формируя 32-битный хеш.  */
extern uint32_t p_ahf1 (unsigned char *s, size_t len) P_NOEXCEPT;

/* Макросы для p_oaat.  */
#define P_HASHSIZE(n)   ((unsigned long)1 << (n))
#define P_HASHMASK(n)   (P_HASHSIZE(n) - 1)

/* Хеш-функция.
   key  - данные, которые нужно хешировать
   len  - длина этих данных
   bits - количество бит, которому должен быть равен итоговый хеш-код
   Возвращает хеш-код.
   Использование:
        // 2^17 = 131072 - максимальное значение хеш-кода
        unsigned long code = oaat((char *)key, sizeof(key), 17);  */
extern unsigned long p_oaat (char *key, unsigned long len, unsigned long bits)
        P_NOEXCEPT;

/* Контрольная сумма Флетчера.
   Использование:
        uint32_t expected = 0xABCD1234;
        uint32_t actual = p_flatcher32(data, len);
        if (actual == expected)
                printf("Данные корректны\n");
        else
                printf("Ошибка целостности\n");  */
extern uint32_t p_flatcher32 (uint16_t const *data, size_t len) P_NOEXCEPT;

P_END_DECLS

#endif /* crypto.h  */
