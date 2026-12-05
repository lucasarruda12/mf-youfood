#include <ncurses.h>
#include <stdint.h>
#include "Context.h"
#include "Error.h"
#include "Top.h"
#include "ui_config.h"
#include "ui_views.h"

static void destroy_windows(UiWindows *wins) {
    if (wins->queue)   { delwin(wins->queue);   wins->queue   = NULL; }
    if (wins->details) { delwin(wins->details); wins->details = NULL; }
    if (wins->kitchen) { delwin(wins->kitchen); wins->kitchen = NULL; }
    if (wins->counter) { delwin(wins->counter); wins->counter = NULL; }
    if (wins->drivers) { delwin(wins->drivers); wins->drivers = NULL; }
}

static void rebuild_windows(UiWindows *wins, int h, int w) {
    destroy_windows(wins);
    clear();
    refresh();

    int queue_h     = h / 6;
    if (queue_h < 3) queue_h = 3;

    int left_w      = (w * 2) / 5;
    int right_w     = w - left_w;
    int body_h      = h - queue_h - 1;
    if (body_h < 3) body_h = 3;

    int details_h   = (body_h * 2) / 5;
    if (details_h < 3 && body_h >= 9) details_h = 3;

    int remaining_h = body_h - details_h;
    int kitchen_h   = remaining_h / 2;
    int counter_h   = remaining_h - kitchen_h;

    wins->queue   = newwin(queue_h, w, 0, 0);
    wins->kitchen = newwin(kitchen_h, left_w, queue_h, 0);
    wins->counter = newwin(counter_h, left_w, queue_h + kitchen_h, 0);
    wins->details = newwin(details_h, left_w, queue_h + kitchen_h + counter_h, 0);
    wins->drivers = newwin(body_h, right_w, queue_h, left_w);
}

static void clamp_selection(int *sel, int size) {
    if (size <= 0) {
        *sel = 0;
    } else if (*sel >= size) {
        *sel = size - 1;
    }
}

int main(void) {
    Driver drivers[MAX_DRIVERS];
    int d_count = 0;
    init_sample_drivers(drivers, &d_count);

    Context__INITIALISATION();
    Error__INITIALISATION();
    Top__INITIALISATION();

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    if (has_colors()) {
        start_color();
        init_pair(UI_COLOR_CYAN,   COLOR_CYAN,   COLOR_BLACK);
        init_pair(UI_COLOR_GREEN,  COLOR_GREEN,  COLOR_BLACK);
        init_pair(UI_COLOR_RED,    COLOR_RED,    COLOR_BLACK);
        init_pair(UI_COLOR_YELLOW, COLOR_YELLOW, COLOR_BLACK);
    }

    AppState state = {
        .active_pane = PANE_PLACED,
        .sel_placed  = 0,
        .sel_kitchen = 0,
        .sel_counter = 0,
        .toast_msg   = "",
        .toast_color = UI_COLOR_GREEN
    };

    UiWindows wins = {0};
    int prev_h = 0, prev_w = 0;

    while (1) {
        int h, w;
        getmaxyx(stdscr, h, w);

        if (h != prev_h || w != prev_w) {
            rebuild_windows(&wins, h, w);
            prev_h = h;
            prev_w = w;
        }

        Error__ERROR q_err = Error__OK;
        int32_t placed_sz = 0;
        Top__get_placed_size(&q_err, &placed_sz);
        if (q_err != Error__OK) placed_sz = 0;

        int32_t kitchen_ids[MAX_SLOTS];
        int32_t counter_ids[MAX_SLOTS];
        int prep_sz    = collect_kitchen_orders(kitchen_ids, MAX_SLOTS);
        int counter_sz = collect_counter_orders(counter_ids, MAX_SLOTS);

        clamp_selection(&state.sel_placed, (int)placed_sz);
        clamp_selection(&state.sel_kitchen, prep_sz);
        clamp_selection(&state.sel_counter, counter_sz);

        int32_t inspected_oid = 0;
        const char *inspected_state = STATE_NONE;
        Error__ERROR tmp_err = Error__OK;

        if (state.active_pane == PANE_PLACED && placed_sz > 0) {
            Top__get_placed_element(state.sel_placed + 1, &tmp_err, &inspected_oid);
            inspected_state = STATE_PLACED;
        } else if (state.active_pane == PANE_PREPARING && prep_sz > 0) {
            inspected_oid = kitchen_ids[state.sel_kitchen];
            inspected_state = STATE_PREPARING;
        } else if (state.active_pane == PANE_READY && counter_sz > 0) {
            inspected_oid = counter_ids[state.sel_counter];
            inspected_state = STATE_READY;
        }

        render_footer(h, w);
        render_placed_queue(wins.queue, state.sel_placed, state.active_pane == PANE_PLACED);
        render_kitchen(wins.kitchen, kitchen_ids, prep_sz, state.sel_kitchen, state.active_pane == PANE_PREPARING);
        render_counter(wins.counter, counter_ids, counter_sz, state.sel_counter, state.active_pane == PANE_READY);
        render_details(wins.details, inspected_oid, inspected_state);
        render_drivers(wins.drivers, drivers, d_count);
        render_toast(h, w, &state);
        doupdate();

        int ch = getch();
        ui_clear_toast(&state);

        if (ch == 'q' || ch == 'Q') {
            break;
        } else if (ch == '\t') {
            state.active_pane = (ActivePane)((state.active_pane + 1) % PANE_COUNT);
        } else if (ch == 'n' || ch == 'N') {
            open_new_order_modal(&state, &wins);
            prev_h = 0;
            prev_w = 0;
        } else if (ch == 't' || ch == 'T') {
            int32_t next_oid = 0;
            if (placed_sz > 0) {
                Top__get_placed_element(1, &tmp_err, &next_oid);
            }
            Error__ERROR err = Error__OK;
            Top__kitchen_take_next_order(&err);
            if (err == Error__OK) {
                ui_set_toast(&state, UI_COLOR_GREEN, FMT_PREPARING_ORDER, (int)next_oid);
                state.active_pane = PANE_PREPARING;
            } else {
                ui_set_toast(&state, UI_COLOR_RED, "%s", error_to_str(err));
            }
        } else if (ch == 'r' || ch == 'R') {
            if (state.active_pane != PANE_PREPARING) {
                ui_set_toast(&state, UI_COLOR_YELLOW, "%s", MSG_FOCUS_PREP_FIRST);
            } else {
                int32_t target_oid = (prep_sz > 0) ? kitchen_ids[state.sel_kitchen] : 0;
                Error__ERROR err = Error__OK;
                Top__kitchen_ready_order(target_oid, &err);
                if (err == Error__OK) {
                    ui_set_toast(&state, UI_COLOR_GREEN, FMT_ORDER_READY, (int)target_oid);
                } else {
                    ui_set_toast(&state, UI_COLOR_RED, "%s", error_to_str(err));
                }
            }
        } else if (ch == KEY_LEFT || ch == KEY_UP) {
            if (state.active_pane == PANE_PLACED && placed_sz > 0) {
                state.sel_placed = (state.sel_placed - 1 + (int)placed_sz) % (int)placed_sz;
            } else if (state.active_pane == PANE_PREPARING && prep_sz > 0) {
                state.sel_kitchen = (state.sel_kitchen - 1 + prep_sz) % prep_sz;
            } else if (state.active_pane == PANE_READY && counter_sz > 0) {
                state.sel_counter = (state.sel_counter - 1 + counter_sz) % counter_sz;
            }
        } else if (ch == KEY_RIGHT || ch == KEY_DOWN) {
            if (state.active_pane == PANE_PLACED && placed_sz > 0) {
                state.sel_placed = (state.sel_placed + 1) % (int)placed_sz;
            } else if (state.active_pane == PANE_PREPARING && prep_sz > 0) {
                state.sel_kitchen = (state.sel_kitchen + 1) % prep_sz;
            } else if (state.active_pane == PANE_READY && counter_sz > 0) {
                state.sel_counter = (state.sel_counter + 1) % counter_sz;
            }
        }
    }

    destroy_windows(&wins);
    endwin();
    return 0;
}