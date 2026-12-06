#ifndef UI_VIEWS_H
#define UI_VIEWS_H

#include <ncurses.h>
#include <stdbool.h>
#include <stdint.h>
#include "ui_config.h"

typedef struct {
    WINDOW *queue;
    WINDOW *details;
    WINDOW *kitchen;
    WINDOW *counter;
    WINDOW *drivers;
} UiWindows;

int collect_kitchen_orders(int32_t out_ids[], int max_out);
int collect_counter_orders(int32_t out_ids[], int max_out);
int collect_drivers(DriverView out_drivers[], int max_out);

void ui_set_toast(AppState *state, UiColorPair color, const char *fmt, ...);
void ui_clear_toast(AppState *state);

void render_placed_queue(WINDOW *win, int selected_idx, bool is_active);
void render_kitchen(WINDOW *win, const int32_t ids[], int count, int selected_idx, bool is_active);
void render_counter(WINDOW *win, const int32_t ids[], int count, int selected_idx, bool is_active);
void render_details(WINDOW *win, int32_t order_id, const char *state_label);
void render_drivers(WINDOW *win, const DriverView drivers[], int count,
                    int selected_driver, int selected_order, bool is_active);
void render_footer(int h, int w);
void render_toast(int h, int w, const AppState *state);

void open_new_order_modal(AppState *state, const UiWindows *bg_wins);

#endif /* UI_VIEWS_H */