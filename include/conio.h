/* Copyright (C) 2025-2026, S-Patriarch
   This file is part of the PLC library.  */

/*
 *      Patriarch Library C:                            <conio.h>
 */

#ifndef __PLC_CONIO_H
#define __PLC_CONIO_H   1

#include <stddef.h>
#include <termios.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <plc/plcdef.h>

P_BEGIN_DECLS

/*
 * Format text.
 */
#define P_CR     "\033[0m"   /* RESET       - сбросить все атрибуты  */
#define P_CBR    "\033[1m"   /* BRIGHT      - повышенная яркость  */
#define P_CD     "\033[2m"   /* DIM         - затемнение  */
#define P_CI     "\033[3m"   /* ITALIC      - курсив  */
#define P_CU     "\033[4m"   /* UNDERSCORE  - нижнее подчеркивание  */
#define P_CBL    "\033[5m"   /* BLINK       - мигание  */
#define P_CRV    "\033[7m"   /* REVERSE     - инверсия  */
#define P_CH     "\033[8m"   /* HIDDEN      - скрыть текст  */
#define P_CCO    "\033[9m"   /* CROSSED_OUT - зачеркнутый  */

/*
 * Foreground colors.
 */
#define P_CFDEF  "\033[39m"  /* F_DEFAULT - цвет переднего плана по умолчанию  */
#define P_CFBLA  "\033[30m"  /* F_BLACK  */
#define P_CFR    "\033[31m"  /* F_RED  */
#define P_CFG    "\033[32m"  /* F_GREEN  */
#define P_CFY    "\033[33m"  /* F_YELLOW  */
#define P_CFBLU  "\033[34m"  /* F_BLUE  */
#define P_CFM    "\033[35m"  /* F_MAGENTA  */
#define P_CFC    "\033[36m"  /* F_CYAN  */
#define P_CFLG   "\033[37m"  /* F_LIGHT_GRAY  */
#define P_CFDG   "\033[90m"  /* F_DARK_GRAY  */
#define P_CFLR   "\033[91m"  /* F_LIGHT_RED  */
#define P_CFLGR  "\033[92m"  /* F_LIGHT_GREEN  */
#define P_CFLY   "\033[93m"  /* F_LIGHT_YELLOW  */
#define P_CFLBLU "\033[94m"  /* F_LIGHT_BLUE  */
#define P_CFLM   "\033[95m"  /* F_LIGHT_MAGENTA  */
#define P_CFLC   "\033[96m"  /* F_LIGHT_CYAN  */
#define P_CFW    "\033[97m"  /* F_WHITE  */

/*
 * Background colors.
 */
#define P_CBDEF  "\033[49m"  /* B_DEFAULT - цвет фона по умолчанию  */
#define P_CBBLA  "\033[40m"  /* B_BLACK  */
#define P_CBR    "\033[41m"  /* B_RED  */
#define P_CBG    "\033[42m"  /* B_GREEN  */
#define P_CBY    "\033[43m"  /* B_YELLOW  */
#define P_CBBLU  "\033[44m"  /* B_BLUE  */
#define P_CBM    "\033[45m"  /* B_MAGENTA  */
#define P_CBC    "\033[46m"  /* B_CYAN  */
#define P_CBLG   "\033[47m"  /* B_LIGHT_GRAY  */
#define P_CBDG   "\033[100m" /* B_DARK_GRAY  */
#define P_CBLR   "\033[101m" /* B_LIGHT_RED  */
#define P_CBLGR  "\033[102m" /* B_LIGHT_GREEN  */
#define P_CBLY   "\033[103m" /* B_LIGHT_YELLOW  */
#define P_CBLBLU "\033[104m" /* B_LIGHT_BLUE  */
#define P_CBLM   "\033[105m" /* B_LIGHT_MAGENTA  */
#define P_CBLC   "\033[106m" /* B_LIGHT_CYAN  */
#define P_CBW    "\033[107m" /* B_WHITE  */

#define P_MAXPASSLEN    256

extern void p_conio_init (void) P_NOEXCEPT;                        /* инициализация структур и ...  */
extern void p_setrow (size_t row) P_NOEXCEPT;                      /* установка координаты y  */
extern void p_setcol (size_t col) P_NOEXCEPT;                      /* установка координаты x  */
extern size_t p_getrow (void) P_NOEXCEPT;                          /* получение координаты y  */
extern size_t p_getcol (void) P_NOEXCEPT;                          /* получение координаты x  */
extern size_t p_getwsrow (void) P_NOEXCEPT;                        /* получение количества строк экрана  */
extern size_t p_getwscol (void) P_NOEXCEPT;                        /* получение количества столбцов экрана  */
extern void p_getsizeterm (size_t *rows, size_t *cols) P_NOEXCEPT; /* получение размер терминала  */
extern void p_gotoyx (size_t row, size_t col) P_NOEXCEPT;          /* установка позиции курсора  */
extern int p_getchar (char *c) P_NOEXCEPT;                         /* получение символа с stdin без нажатия enter  */
extern int p_gethiddens (char *s, size_t size) P_NOEXCEPT;         /* скрытое считывание неформатированных данных из потока  */
extern char *p_getpass (void) P_NOEXCEPT;                          /* ввод пароля  */
extern void p_setattr (const char *attr) P_NOEXCEPT;               /* установка атрибутов  */
extern void p_resattr (void) P_NOEXCEPT;                           /* сброс всех атрибутов  */
extern void p_screen_save (void) P_NOEXCEPT;                       /* вход в альтернативный экран  */
extern void p_screen_restore (void) P_NOEXCEPT;                    /* выход из альтернативного экрана  */
extern void p_clrscr (void)P_NOEXCEPT;                             /* очистка экрана и установка курсора в позицию 1, 1  */
extern void p_clrarea (size_t start_row, size_t start_col,
                       size_t height, size_t width) P_NOEXCEPT;    /* очистка область экрана  */
extern void p_posarea (size_t start_row, size_t start_col,
                       size_t offset_row, size_t offset_col)
   P_NOEXCEPT;                                                     /* позиционирование курсора внутри области экрана  */

/*
 * Функции управления положением курсора.
 */
extern void p_cursor_move (size_t row, size_t col) P_NOEXCEPT; /* установка позиции курсора  */
extern void p_cursor_down (size_t count) P_NOEXCEPT;           /* перемещение курсора вниз  */
extern void p_cursor_up (size_t count) P_NOEXCEPT;             /* перемещение курсора вверх  */
extern void p_cursor_forward (size_t count) P_NOEXCEPT;        /* перемещение курсора вперед  */
extern void p_cursor_backward (size_t count) P_NOEXCEPT;       /* перемещение курсора назад  */
extern void p_cursor_save (void) P_NOEXCEPT;                   /* сохранение текущей позиции курсора  */
extern void p_cursor_unsave (void) P_NOEXCEPT;                 /* восстановление позиции курсора  */
extern void p_cursor_save_and_attr (void) P_NOEXCEPT;          /* сохранение текущей позиции курсора вместе с атрибутами  */
extern void p_cursor_unsave_and_attr (void) P_NOEXCEPT;        /* восстановление позиции курсора вместе с атрибутами  */
extern void p_cursor_hidden (void) P_NOEXCEPT;                 /* скрытие курсора  */
extern void p_cursor_visible (void) P_NOEXCEPT;                /* показ курсора  */

/*
 * Функции управления скроллингом экрана.
 */
extern void p_scroll_screen_all (void) P_NOEXCEPT;                 /* разрешает прокрутку всего экрана целиком  */
extern void p_scroll_screen (size_t begin, size_t end) P_NOEXCEPT; /* разрешает прокрутку от начальной до конечной строки  */
extern void p_scroll_down (void) P_NOEXCEPT;                       /* прокрутка экрана на одну строку вниз  */
extern void p_scroll_up (void) P_NOEXCEPT;                         /* прокрутка экрана на одну строку вверх  */

/*
 * Функции управления табуляцией.
 */
extern void p_tab_set (void) P_NOEXCEPT;       /* установка табуляции в текущей позиции  */
extern void p_tab_clear (void) P_NOEXCEPT;     /* очищение табуляции в текущей позиции  */
extern void p_tab_clear_all (void) P_NOEXCEPT; /* очищение всех установленных позиций табуляции  */

/*
 * Функции стирания текста.
 */
extern void p_erase_end_of_line (void) P_NOEXCEPT;   /* стирание текста от текущей позиции курсора до конца текущей строки  */
extern void p_erase_begin_of_line (void) P_NOEXCEPT; /* стирание текста от текущей позиции курсора до начала текущей позиции  */
extern void p_erase_line (void) P_NOEXCEPT;          /* стирание всей текущей строки  */
extern void p_erase_down (void) P_NOEXCEPT;          /* стирание экрана от текущей строки вниз до нижней границе экрана  */
extern void p_erase_up (void) P_NOEXCEPT;            /* стирание экрана от текущей строки вверх до верхней границе экрана  */
extern void p_erase_screen (void) P_NOEXCEPT;        /* стирание экрана с заполнением его цветом фона  */

/*
 * Функции установки режима терминала.
 */
extern void p_device_reset (void) P_NOEXCEPT;      /* сброс всех настроек терминала в значения по умолчанию  */
extern void p_line_wrap_enable (void) P_NOEXCEPT;  /* разрешает переход на следующую строку  */
extern void p_line_wrap_disable (void) P_NOEXCEPT; /* запрещает переход на следующую строку  */

P_END_DECLS

#endif /* conio.h  */
