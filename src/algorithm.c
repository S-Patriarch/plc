/* Copyright (C) 2025-2026, S-Patriarch
   This file is part of the PLC library.  */

/*
 *      Patriarch Library C:                            algorithm.c
 */

#include <plc/algorithm.h>

int 
p_bintodec(long long bin_number) P_NOEXCEPT
{
        int dec_number =0;
        int remainder;
        int i = 0;

        while (bin_number != 0) {
                remainder = bin_number % 10;
                bin_number /= 10;
                dec_number += remainder * p_powi(2, i);
                ++i;
        }

        return (dec_number);
}

long long 
p_dectobin(int dec_number) P_NOEXCEPT
{
        long long bin_number = 0;
        int remainder;
        int i = 1;

        while (dec_number != 0) {
                remainder = dec_number % 2;
                dec_number /= 2;
                bin_number += remainder * i;
                i *= 10;
        }

        return (bin_number);
}
 
int 
p_octtodec(int oct_number) P_NOEXCEPT
{
        int dec_number = 0;
        int remainder;
        int i = 0;

        while (oct_number != 0) {
                remainder = oct_number % 10;
                oct_number /= 10;
                dec_number += remainder * p_powi(8, i);
                ++i;
        }

        return (dec_number);
}

int 
p_dectooct(int dec_number) P_NOEXCEPT
{
        int oct_number = 0;
        int remainder;
        int i = 1;

        while (dec_number != 0) {
                remainder = dec_number % 8;
                dec_number /= 8;
                oct_number += remainder * i;
                i *= 10;
        }

        return (oct_number);
}

int 
p_bintooct(long long bin_number) P_NOEXCEPT
{
        int oct_number = 0;
        int dec_number = 0;
        int i = 0;

        while (bin_number != 0) {
                dec_number += (bin_number % 10) * p_powi(2, i);
                ++i;
                bin_number /= 10;
        }

        i = 1;
        while (dec_number != 0) {
                oct_number += (dec_number % 8) * i;
                dec_number /= 8;
                i *= 10;
        }

        return (oct_number);
}

long long 
p_octtobin(int oct_number) P_NOEXCEPT
{
        long long bin_number = 0;
        int dec_number = 0;
        int i = 0;

        while (oct_number != 0) {
                dec_number += (oct_number % 10) * p_powi(8, i);
                ++i;
                oct_number /= 10;
        }

        i = 1;
        while (dec_number != 0) {
                bin_number += (dec_number % 2) * i;
                dec_number /= 2;
                i *= 10;
        }

        return (bin_number);
}

char *
p_bintohex(char bin_number[]) P_NOEXCEPT 
{
        int     i, j;
        int     length = strlen(bin_number);
        int     padding = (4 - (length % 4)) % 4;
        char    padded_bin[129];
        char    hex_adecimal[33] = "";

        memset(padded_bin, '0', padding);
        strcpy(padded_bin + padding, bin_number);

        char   *bin_hex_digits[] = {
                "0000", "0001", "0010", "0011", "0100", "0101",
                "0110", "0111", "1000", "1001", "1010", "1011",
                "1100", "1101", "1110", "1111"
        };
        for (i = 0; i < length + padding; i += 4) {
                char group[5];
                strncpy(group, padded_bin + i, 4);
                group[4] = '\0';
                for (j = 0; j < 16; j++) {
                        if (strcmp(group, j[bin_hex_digits]) == 0) {
                                char hex_digit[2];
                                sprintf(hex_digit, "%X", j);
                                strcat(hex_adecimal, hex_digit);
                                break;
                        }
                }
        }

        return (strdup(hex_adecimal));
}

char *
p_hextobin(char hex_number[]) P_NOEXCEPT 
{
        unsigned int    hexnum;
        int             i = 0;
        char            binary[33] = "";

        sscanf(hex_number, "%x", &hexnum);
        while (hexnum) {
                i++[binary] = '0' + hexnum % 2;
                hexnum /= 2;
        }
        i[binary] = '\0';
        p_strrev(binary);

        return (strdup(binary));
}

int
p_powi(int base, int exponent) P_NOEXCEPT 
{
        int res = 1;

        while (exponent > 0) {
                if ((exponent % 2) == 1)
                        res *= base;
                base *= base;
                exponent /= 2;
        }

        return (res);
}

int 
p_random_int(int min, int max) P_NOEXCEPT
{
        srand(time(NULL));
        return (min + rand() % (max - min + 1));
}

static uint32_t state;

void
p_xorshift32_init(uint32_t seed) P_NOEXCEPT 
{
        state = seed;
}

uint32_t
p_xorshift32(void) P_NOEXCEPT 
{
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;

        return(state);
}

/* Функция упаковывает 8 значений типа bool впеременную размером 
   1 байт.
   Это значительно может сэкономить потребление памяти, поскольку
   в логическом типе данных bool есть лишь два возможных значения
   (true и false), которые могут быть представлены одним битом,
   но по факту занимают целый байт памяти.
   А это, в свою очередь, из-за того, что переменные используют
   уникальные адреса памяти, а они выделяются только в байтах
   переменная bool занимает 1 бит, а другие 7 бит - тратятся 
   впустую.  */
uint8_t 
p_pack_bools(bool b1, bool b2, bool b3, bool b4,
             bool b5, bool b6, bool b7, bool b8) P_NOEXCEPT
{
        uint8_t p = 0;

        p |= b1 << 7;
        p |= b2 << 6;
        p |= b3 << 5;
        p |= b4 << 4;
        p |= b5 << 3;
        p |= b6 << 2;
        p |= b7 << 1;
        p |= b8;

        return (p);
}

void 
p_unpack_bools(uint8_t p,
               bool *b1, bool *b2, bool *b3, bool *b4,
               bool *b5, bool *b6, bool *b7, bool *b8) P_NOEXCEPT
{
        *b1 = (p >> 7) & 1;
        *b2 = (p >> 6) & 1;
        *b3 = (p >> 5) & 1;
        *b4 = (p >> 4) & 1;
        *b5 = (p >> 3) & 1;
        *b6 = (p >> 2) & 1;
        *b7 = (p >> 1) & 1;
        *b8 = p & 1;
}

void 
p_pack_chars(unsigned char *p,
             unsigned char c1, unsigned char c2, 
             unsigned char c3, unsigned char c4, 
             unsigned char c5, unsigned char c6, 
             unsigned char c7, unsigned char c8) P_NOEXCEPT 
{
        *p |= c1 << 7;
        *p |= c2 << 6;
        *p |= c3 << 5;
        *p |= c4 << 4;
        *p |= c5 << 3;
        *p |= c6 << 2;
        *p |= c7 << 1;
        *p |= c8;
}

void 
p_unpack_chars(unsigned char p,
               unsigned char *c1, unsigned char *c2, 
               unsigned char *c3, unsigned char *c4, 
               unsigned char *c5, unsigned char *c6, 
               unsigned char *c7, unsigned char *c8) P_NOEXCEPT 
{
        *c1 = (p >> 7) & 1;
        *c2 = (p >> 6) & 1;
        *c3 = (p >> 5) & 1;
        *c4 = (p >> 4) & 1;
        *c5 = (p >> 3) & 1;
        *c6 = (p >> 2) & 1;
        *c7 = (p >> 1) & 1;
        *c8 = p & 1;
}

unsigned long long int 
p_mod_mul(unsigned long long int a,
          unsigned long long int b,
          unsigned long long int mod) P_NOEXCEPT 
{
        unsigned long long int  res = 0;

        a %= mod;
        while (b > 0) {
                if (b & 1)
                        res = (res + a) % mod;
                a = (a * 2) % mod;
                b >>= 1;
        }

        return(res);
}

unsigned long long int 
p_mod_pow(unsigned long long int base,
          unsigned long long int exp,
          unsigned long long int mod) P_NOEXCEPT 
{
        unsigned long long int  res = 1 % mod;

        while (exp > 0) {
                if (exp & 1)
                        res = p_mod_mul(res, base, mod);
                base = p_mod_mul(base, base, mod);
                exp >>= 1;
        }

        return(res);
}

unsigned char 
p_witness(unsigned long long int a, unsigned long long int n) P_NOEXCEPT 
{
        unsigned long long int  d = n - 1;
        unsigned long long int  x = 0;
        int                     s = 0;

        while ((d & 1) == 0) {     /* пока d четно  */
                d >>= 1;           /* делим на 2  */
                s++;               /* считаем степень двойки  */
        }
        x = p_mod_pow(a, d, n);    /* a^d mod n  */
        if (x == 1 || x == n - 1)
                return(0);         /* a не свидетель (n, возможно, простое)  */

        while (--s) {              /* возводим в квадрат s-1 раз  */
                x = p_mod_mul(x, x, n);
                if (x == n - 1)
                        return(0); /* достигли -1 - a не свидетель  */
        }

        return(1);                 /* a - свидетель составности n  */
}

static const int table[32] = {  0,  1, 28, 2, 29, 14, 24,  3, 30, 22, 20, 15, 
                               25, 17,  4, 8, 31, 27, 13, 23, 21, 19, 16,  7, 
                               26, 12, 18, 6, 11,  5, 10,  9 };

int 
p_lowest_setbit(uint32_t v) P_NOEXCEPT 
{
        return(table[((v & -v) * 0x077CB531U) >> 27]);
}

float
p_kahansum(float *nums, int count) P_NOEXCEPT
{
        float   sum = 0.0f;
        float   c = 0.0f;
        float   t, y;
        int     i;

        for (i = 0; i < count; ++i) {
                y = nums[i] - c;
                t = sum + y;
                c = (t - sum) - y;
                sum = t;
        }

        return(sum);
}

unsigned 
p_next_pow2(unsigned v) P_NOEXCEPT
{
        v--;
        v |= v >> 1;
        v |= v >> 2;
        v |= v >> 3;
        v |= v >> 8;
        v |= v >> 16;

        return(v + 1);
}

unsigned 
p_next_same_bits(unsigned x) P_NOEXCEPT
{
        unsigned c = x & -x;
        unsigned r = x + c;
        
        return((((r ^ x) >> 2) / c) | r);
}

int 
p_count_set_bits(uint64_t n) P_NOEXCEPT
{
        int count = 0;

        while (n) {
                n &= (n - 1);
                count++;
        }

        return(count);
}

unsigned char
p_is_pow2(unsigned int n) P_NOEXCEPT
{
        return((n != 0) && ((n & (n - 1)) == 0));
}

unsigned char
p_is_even(unsigned int n) P_NOEXCEPT
{
        return((n & 1) == 0);
}

unsigned long 
p_gcd(unsigned long a, unsigned long b) P_NOEXCEPT
{
        /* Если хотя бы одно число равно 0, возвращаем сумму
           (или второе число). */
        if (!a || !b)
                return(a | b);

        /* Убираем общие множители 2
           (сдвигаем вправо, пока число четное).  */
        b >>= p_ffs(b);
        for (;;) {
                /* Убираем множители 2 из a.  */
                a >>= p_ffs(a);

                /* Если a == b, возвращаем a с учетом общего множителя 2.  */
                if (a == b)
                        return(a << p_ffs(a | b));

                /* Убеждаемся, что a > b.  */
                if (a < b) {
                        unsigned long tmp = a;
                        a = b;
                        b = tmp;
                }

                /* Вычитаем меньшее из большего.  */
                a -= b;
        }
}

void 
p_swap_int(int *a, int *b) P_NOEXCEPT
{
        if (a != b) {
                *a ^= *b;
                *b ^= *a;
                *a ^= *b;
        }
}

int
p_add_int(int a, int b) P_NOEXCEPT
{
        int carry = 0;

        while (b) {
                carry = a & b;
                a = a ^ b;
                b = carry << 1;
        }

        return(a);
}

void 
p_minsky(int *x, int *y) P_NOEXCEPT
{
        *x -= *y >> 4; /* константа 1/16 (эпсилон)  */
        *y += *x >> 4;
}

void 
p_shuffle(int *a, int n) P_NOEXCEPT
{
        int i, j, t;

        for (i = n - 1; i > 0; i--) {
                j = rand() % (i + 1);
                t = a[i];
                a[i] = a[j];
                a[j] = t;
        }
}

ptrdiff_t 
p_bitap_fuzzy(char const *text, char const *pattern, size_t k) P_NOEXCEPT
{
        size_t m = strlen(pattern);
        if (m == 0 || m > 64 || k > 64)
                return(-1);

        uint64_t mask[256] = {0};
        for (size_t j = 0; j < m; j++)
                mask[(unsigned char)pattern[j]] |= (uint64_t)1 << j;

        uint64_t R[65];
        for (size_t d = 0; d <= k; d++)
                R[d] = d >= 64 ? ~(uint64_t)0 : (((uint64_t)1 << d) - 1);

        uint64_t match_bit = (uint64_t)1 << (m - 1);

        for (size_t i = 0; text[i] != '\0'; i++) {
                uint64_t M = mask[(unsigned char)text[i]];
                uint64_t prev = R[0];
                R[0] = ((R[0] << 1) | 1) & M;

                for (size_t d = 1; d <= k; d++) {
                        uint64_t cur = R[d];
                        R[d] = (((cur << 1) | 1) & M)
                             | (prev << 1)
                             | prev
                             | ((R[d - 1] << 1) | 1);
                        prev = cur;
                }

                if (R[k] & match_bit)
                        return((ptrdiff_t)i);
        }

        return(-1);
}

float 
p_rsqrt(float number) P_NOEXCEPT
{
        long i = 0;;
        float x2 = 0.0F, y = 0.0F;
        float const threehalfs = 1.5F;

        x2 = number * 0.5F;
        y  = number;
        i  = *(long *)&y;                       /* грязный хак на уровне битов  */
        i  = 0x5F3759DF - (i >> 1);             /* какого черта?  */
        y  = *(float *)&i;
        y  = y * (threehalfs - (x2 * y * y));   /* 1-я итерация  */
        y  = y * (threehalfs - (x2 * y * y));   /* 2-я итерация  */

        return(y);
}

unsigned long 
p_sqrt_int(unsigned long x) P_NOEXCEPT
{
        unsigned long b, m, y = 0;

        if (x <= 1)
                return(x);

        m = 1UL << (p_fls(x) & ~1UL);
        while (m != 0) {
                b = y + m;
                y >>= 1;

                if (x >= b) {
                        x -= b;
                        y += m;
                }
                m >>= 2;
        }

        return(y);
}

