#include <ncurses.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Context.h"
#include "Error.h"
#include "Top.h"

/* Display labels mapped 1-to-1 with Context enums */
static const char *PRODUCT_LABELS[] = {"Product 0", "Product 1"};
static const char *ADRESS_LABELS[]  = {"Address 0", "Address 1", "Address 2"};
static const char *USER_LABELS[]    = {"User 0", "User 1", "User 2"};

#define MAX_HISTORY 14
typedef struct {
    char call[96];
    Error__ERROR result;
} CallLog;

static CallLog history[MAX_HISTORY];
static int history_count = 0;

static const char *error_to_str(Error__ERROR ee) {
    switch (ee) {
        case Error__Ok:             return "Ok";
        case Error__Error:          return "Error";
        case Error__NotImplemented: return "NotImplemented";
        default:                    return "UnknownError";
    }
}

static void record_call(const char *call_desc, Error__ERROR ee) {
    if (history_count == MAX_HISTORY) {
        memmove(&history[0], &history[1], sizeof(CallLog) * (MAX_HISTORY - 1));
        history_count--;
    }
    snprintf(history[history_count].call, sizeof(history[0].call), "%s", call_desc);
    history[history_count].result = ee;
    history_count++;
}

static int prompt_int(const char *prompt) {
    echo();
    curs_set(1);
    mvprintw(LINES - 2, 2, "%-76s", " ");
    attron(A_BOLD);
    mvprintw(LINES - 2, 2, "%s", prompt);
    attroff(A_BOLD);
    refresh();

    char buf[32];
    getnstr(buf, sizeof(buf) - 1);
    noecho();
    curs_set(0);
    return atoi(buf);
}

static void draw_ui(void) {
    erase();

    /* Header */
    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(0, 0, " YOUFOOD :: Top Machine Interface (B-Generated C Binding) ");
    for (int x = getcurx(stdscr); x < COLS; x++) addch(' ');
    attroff(COLOR_PAIR(1) | A_BOLD);

    /* Context Sets Reference Panel */
    attron(A_BOLD);
    mvprintw(2, 2, "[ SEES Context ]");
    attroff(A_BOLD);
    mvprintw(3, 4, "PRODUCTS : 0=%s, 1=%s", PRODUCT_LABELS[0], PRODUCT_LABELS[1]);
    mvprintw(4, 4, "ADRESS   : 0=%s, 1=%s, 2=%s", ADRESS_LABELS[0], ADRESS_LABELS[1], ADRESS_LABELS[2]);
    mvprintw(5, 4, "USER     : 0=%s, 1=%s, 2=%s", USER_LABELS[0], USER_LABELS[1], USER_LABELS[2]);

    /* Operation Execution Trace */
    attron(A_BOLD);
    mvprintw(7, 2, "[ OPERATION CALL LOG (Top --> Error) ]");
    attroff(A_BOLD);
    mvprintw(8, 4, "#  | INVOCATION                                           | RETURN (ee)");
    mvprintw(9, 4, "---+------------------------------------------------------+----------------");

    for (int i = 0; i < history_count && (10 + i) < LINES - 5; i++) {
        Error__ERROR res = history[i].result;
        int color = (res == Error__Ok) ? 2 : (res == Error__NotImplemented ? 4 : 3);

        mvprintw(10 + i, 4, "%-2d | %-52s | ", i + 1, history[i].call);
        attron(COLOR_PAIR(color) | A_BOLD);
        printw("%s", error_to_str(res));
        attroff(COLOR_PAIR(color) | A_BOLD);
    }

    /* Last Result Highlight */
    if (history_count > 0) {
        CallLog *last = &history[history_count - 1];
        int color = (last->result == Error__Ok) ? 2 : (last->result == Error__NotImplemented ? 4 : 3);
        attron(COLOR_PAIR(color) | A_BOLD);
        mvprintw(LINES - 5, 2, "LAST RESULT: %s  ==>  ee = %s", last->call, error_to_str(last->result));
        attroff(COLOR_PAIR(color) | A_BOLD);
    }

    /* Footer Menu */
    mvhline(LINES - 4, 0, ACS_HLINE, COLS);
    mvprintw(LINES - 3, 2, "[1] make_request  [2] ready_order  [3] assign_order  [4] send_driver  [5] deliver_order  [6] driver_return  [q] Quit");
    refresh();
}

int main(void) {
    /* Initialize B Module Hierarchy */
    Top__INITIALISATION();

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_WHITE, COLOR_BLUE);
        init_pair(2, COLOR_GREEN, COLOR_BLACK);  /* Error__Ok */
        init_pair(3, COLOR_RED, COLOR_BLACK);    /* Error__Error */
        init_pair(4, COLOR_YELLOW, COLOR_BLACK); /* Error__NotImplemented */
    }

    while (1) {
        draw_ui();
        int ch = getch();
        if (ch == 'q' || ch == 'Q') break;

        Error__ERROR ee = Error__NotImplemented;
        char desc[96];

        switch (ch) {
            case '1': {
                int p = prompt_int("pps (PRODUCTS 0..1): ");
                int a = prompt_int("aa  (ADRESS   0..2): ");
                int u = prompt_int("uu  (USER     0..2): ");
                Top__make_request((Context__PRODUCTS)p, (Context__ADRESS)a, (Context__USER)u, &ee);
                snprintf(desc, sizeof(desc), "make_request(pps=%d, aa=%d, uu=%d)", p, a, u);
                record_call(desc, ee);
                break;
            }
            case '2': {
                int ii = prompt_int("ii (Order NAT): ");
                Top__ready_order((int32_t)ii, &ee);
                snprintf(desc, sizeof(desc), "ready_order(ii=%d)", ii);
                record_call(desc, ee);
                break;
            }
            case '3': {
                int ii = prompt_int("ii (Order NAT): ");
                int dd = prompt_int("dd (Driver NAT): ");
                Top__assign_order((int32_t)ii, (int32_t)dd, &ee);
                snprintf(desc, sizeof(desc), "assign_order(ii=%d, dd=%d)", ii, dd);
                record_call(desc, ee);
                break;
            }
            case '4': {
                int dd = prompt_int("dd (Driver NAT): ");
                Top__send_driver((int32_t)dd, &ee);
                snprintf(desc, sizeof(desc), "send_driver(dd=%d)", dd);
                record_call(desc, ee);
                break;
            }
            case '5': {
                int ii = prompt_int("ii (Order NAT): ");
                int dd = prompt_int("dd (Driver NAT): ");
                Top__deliver_order((int32_t)ii, (int32_t)dd, &ee);
                snprintf(desc, sizeof(desc), "deliver_order(ii=%d, dd=%d)", ii, dd);
                record_call(desc, ee);
                break;
            }
            case '6': {
                int dd = prompt_int("dd (Driver NAT): ");
                Top__driver_return((int32_t)dd, &ee);
                snprintf(desc, sizeof(desc), "driver_return(dd=%d)", dd);
                record_call(desc, ee);
                break;
            }
        }
    }

    endwin();
    return 0;
}