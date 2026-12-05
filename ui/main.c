#include <ncurses.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "Top.h"
#include "Error.h"
#include "Context.h"

#define MAX_ORDERS 20
#define MAX_DRIVERS 10
#define MAX_ITEMS 5
#define MAX_SLOTS 64

typedef struct {
    Context__USER val;
    const char *label;
} UserOption;

typedef struct {
    Context__ADDRESS val;
    const char *label;
} AddressOption;

typedef struct {
    Context__PRODUCT val;
    const char *label;
} ProductOption;

static const UserOption USER_OPTIONS[] = {
    { Context__default_user, "Default User (Invalid)" },
    { 1, "Alice" },
    { 2, "Bob" },
};
static const int NUM_USERS = sizeof(USER_OPTIONS) / sizeof(USER_OPTIONS[0]);

static const AddressOption ADDR_OPTIONS[] = {
    { Context__default_addr, "Default Addr (Invalid)" },
    { 1, "742 Evergreen Terrace" },
    { 2, "123 Maple Street" },
};
static const int NUM_ADDRS = sizeof(ADDR_OPTIONS) / sizeof(ADDR_OPTIONS[0]);

static const ProductOption PRODUCT_OPTIONS[] = {
    { Context__default_prod, "Select Product..." },
    { Context__burger,    "Burger" },
    { Context__pizza,     "Pizza" },
    { Context__hotdog,    "Hot Dog" },
    { Context__salad,     "Salad" },
    { Context__fries,     "Fries" },
    { Context__soda,      "Coca-Cola" },
};
static const int NUM_PRODUCTS = sizeof(PRODUCT_OPTIONS) / sizeof(PRODUCT_OPTIONS[0]);

// --- Data Structures ---

typedef enum {
    PANE_PLACED = 0,
    PANE_PREPARING = 1,
    PANE_READY = 2
} ActivePane;

typedef struct {
    int id;
    char client[50];
    char address[100];
    char items[MAX_ITEMS][50];
    int item_count;
    int minutes_elapsed;
} Order;

typedef enum {
    DRIVER_IDLE,
    DRIVER_DELIVERING,
    DRIVER_RETURNING
} DriverStatus;

typedef struct {
    int id;
    char name[30];
    DriverStatus status;
    Order bag[3];
    int bag_count;
} Driver;

// --- Sample Data Initialization (for Drivers pane) ---

void init_sample_drivers(Driver drivers[], int *d_count) {
    *d_count = 3;
    drivers[0] = (Driver){1, "Marcus Vance", DRIVER_DELIVERING, {
        {95, "George Miller", "12 Fury Road", {"1x BBQ Ribs"}, 1, 30},
        {96, "Hannah Abbott", "9 Privet Drive", {"2x Fish & Chips"}, 1, 28}
    }, 2};
    drivers[1] = (Driver){2, "Elena Rostova", DRIVER_IDLE, {}, 0};
    drivers[2] = (Driver){3, "Samir Patel", DRIVER_RETURNING, {}, 0};
}

const char *error_to_str(Error__ERROR err) {
    switch (err) {
        case Error__OK:                        return "OK";
        case Error__InvalidAddress:            return "Invalid address!";
        case Error__InvalidUser:               return "Invalid user!";
        case Error__DraftInProgress:           return "A draft is already in progress!";
        case Error__NoDraftInProgress:         return "No draft in progress!";
        case Error__MaxAmmountOfOrdersReached: return "Max amount of orders reached!";
        case Error__InvalidProduct:            return "Select a valid product!";
        case Error__EmptyOrder:                return "Add at least one product first!";
        case Error__QuantityOverflow:          return "Quantity overflow!";
        case Error__QueueIsFull:               return "Placed queue is full!";
        case Error__QueueIsEmpty:              return "Placed queue is empty!";
        case Error__KitchenIsFull:             return "Kitchen preparing slots are full!";
        case Error__CounterIsFull:             return "Ready counter is full!";
        case Error__InvalidOrderNumber:        return "Order is not in preparing list!";
        case Error__OutOfBounds:               return "Value out of bounds!";
        default:                               return "Operation failed!";
    }
}

const char *get_user_label(Context__USER uu) {
    for (int i = 0; i < NUM_USERS; i++) {
        if (USER_OPTIONS[i].val == uu) return USER_OPTIONS[i].label;
    }
    return "Unknown Client";
}

const char *get_addr_label(Context__ADDRESS aa) {
    for (int i = 0; i < NUM_ADDRS; i++) {
        if (ADDR_OPTIONS[i].val == aa) return ADDR_OPTIONS[i].label;
    }
    return "Unknown Address";
}

// --- Sparse Slot Collectors ---

int collect_kitchen_orders(int32_t out_ids[], int max_out) {
    int count = 0;
    for (int32_t i = 1; i <= Context__PREPARING_SIZE && count < max_out; i++) {
        Error__ERROR ok;
        int32_t oid = 0;
        Top__get_kitchen_element(i, &ok, &oid);
        if (ok == Error__OK && oid > 0) {
            out_ids[count++] = oid;
        }
    }
    return count;
}

int collect_counter_orders(int32_t out_ids[], int max_out) {
    int count = 0;
    for (int32_t i = 1; i <= Context__READY_SIZE && count < max_out; i++) {
        Error__ERROR ok;
        int32_t oid = 0;
        Top__get_counter_element(i, &ok, &oid);
        if (ok == Error__OK && oid > 0) {
            out_ids[count++] = oid;
        }
    }
    return count;
}

// --- UI Rendering Helpers ---

void draw_box_with_title(WINDOW *win, const char *title, int color_pair, bool active) {
    if (active) {
        wattron(win, COLOR_PAIR(color_pair) | A_BOLD);
    } else {
        wattron(win, COLOR_PAIR(color_pair));
    }
    box(win, 0, 0);
    mvwprintw(win, 0, 2, " %s%s ", active ? "* " : "", title);
    if (active) {
        wattroff(win, COLOR_PAIR(color_pair) | A_BOLD);
    } else {
        wattroff(win, COLOR_PAIR(color_pair));
    }
}

void render_placed_queue(WINDOW *win, int selected_idx, bool is_active) {
    werase(win);
    draw_box_with_title(win, "PLACED QUEUE (FIFO)", 1, is_active);

    int max_y, max_x;
    getmaxyx(win, max_y, max_x);
    int y = max_y / 2;
    int x = 3;

    Error__ERROR ok;
    int32_t q_size = 0;
    Top__get_placed_size(&ok, &q_size);
    if (ok != Error__OK || q_size <= 0) {
        mvwprintw(win, y, x, "(empty)");
        wrefresh(win);
        return;
    }

    for (int32_t i = 1; i <= q_size; i++) {
        int32_t order_id = 0;
        Top__get_placed_element(i, &ok, &order_id);
        if (ok != Error__OK) continue;

        char label[32];
        snprintf(label, sizeof(label), " #%d ", order_id);
        if (x + (int)strlen(label) >= max_x - 2) break;

        if ((i - 1) == selected_idx) {
            int attr = is_active ? (A_REVERSE | A_BOLD | COLOR_PAIR(1)) : A_UNDERLINE;
            wattron(win, attr);
            mvwprintw(win, y, x, "%s", label);
            wattroff(win, attr);
        } else {
            mvwprintw(win, y, x, "%s", label);
        }
        x += (int)strlen(label) + 2;
    }
    wrefresh(win);
}

void render_kitchen(WINDOW *win, const int32_t ids[], int count, int selected_idx, bool is_active) {
    werase(win);
    draw_box_with_title(win, "PREPARING ORDERS", 4, is_active);

    int max_y, max_x;
    getmaxyx(win, max_y, max_x);

    if (count <= 0) {
        mvwprintw(win, 2, 2, "(none preparing)");
        wrefresh(win);
        return;
    }

    int name_w = max_x - 24;
    if (name_w < 1) name_w = 1;

    int row = 2;
    for (int i = 0; i < count; i++) {
        if (row >= max_y - 1) break;
        int32_t order_id = ids[i];

        Error__ERROR ok;
        int32_t prods = 0;
        Context__ADDRESS aa = Context__default_addr;
        Context__USER uu = Context__default_user;
        Top__get_order_info(order_id, &ok, &prods, &aa, &uu);

        bool sel = (i == selected_idx);
        if (sel) {
            wattron(win, is_active ? (A_REVERSE | A_BOLD | COLOR_PAIR(4)) : (A_BOLD | COLOR_PAIR(4)));
        }
        mvwprintw(win, row, 2, "%s #%d - %.*s (%d items) ",
                  sel ? ">" : " ",
                  order_id,
                  name_w,
                  get_user_label(uu),
                  prods);
        if (sel) {
            wattroff(win, is_active ? (A_REVERSE | A_BOLD | COLOR_PAIR(4)) : (A_BOLD | COLOR_PAIR(4)));
        }
        row++;
    }
    wrefresh(win);
}

void render_counter(WINDOW *win, const int32_t ids[], int count, int selected_idx, bool is_active) {
    werase(win);
    draw_box_with_title(win, "READY ORDERS", 2, is_active);

    int max_y, max_x;
    getmaxyx(win, max_y, max_x);

    if (count <= 0) {
        mvwprintw(win, 2, 2, "(none ready)");
        wrefresh(win);
        return;
    }

    int addr_w = max_x - 14;
    if (addr_w < 1) addr_w = 1;

    int row = 2;
    for (int i = 0; i < count; i++) {
        if (row >= max_y - 1) break;
        int32_t order_id = ids[i];

        Error__ERROR ok;
        int32_t prods = 0;
        Context__ADDRESS aa = Context__default_addr;
        Context__USER uu = Context__default_user;
        Top__get_order_info(order_id, &ok, &prods, &aa, &uu);

        bool sel = (i == selected_idx);
        if (sel) {
            wattron(win, is_active ? (A_REVERSE | A_BOLD | COLOR_PAIR(2)) : (A_BOLD | COLOR_PAIR(2)));
        }
        mvwprintw(win, row, 2, "%s #%d -> %.*s ",
                  sel ? ">" : " ",
                  order_id,
                  addr_w,
                  get_addr_label(aa));
        if (sel) {
            wattroff(win, is_active ? (A_REVERSE | A_BOLD | COLOR_PAIR(2)) : (A_BOLD | COLOR_PAIR(2)));
        }
        row++;
    }
    wrefresh(win);
}

void render_details(WINDOW *win, int32_t order_id, const char *state_label) {
    werase(win);
    draw_box_with_title(win, "ORDER DETAILS", 2, false);

    int max_y, max_x;
    getmaxyx(win, max_y, max_x);

    if (order_id <= 0) {
        mvwprintw(win, 2, 2, "No order selected.");
        wrefresh(win);
        return;
    }

    Error__ERROR err;
    int32_t distinct_products = 0;
    Context__USER uu = Context__default_user;
    Context__ADDRESS aa = Context__default_addr;

    Top__get_order_info(order_id, &err, &distinct_products, &aa, &uu);
    if (err != Error__OK) {
        mvwprintw(win, 2, 2, "Order #%d details not found.", order_id);
        wrefresh(win);
        return;
    }

    wattron(win, A_BOLD);
    mvwprintw(win, 2, 2, "Order ID: #%d (%d item types)", order_id, distinct_products);
    wattroff(win, A_BOLD);

    mvwprintw(win, 3, 2, "State:    %s", state_label);
    mvwprintw(win, 4, 2, "Client:   %.*s", max_x - 14, get_user_label(uu));
    mvwprintw(win, 5, 2, "Address:  %.*s", max_x - 14, get_addr_label(aa));

    wattron(win, A_UNDERLINE);
    mvwprintw(win, 7, 2, "Contents:");
    wattroff(win, A_UNDERLINE);

    int row = 8;
    for (int p = 1; p < NUM_PRODUCTS; p++) {
        if (row >= max_y - 1) break;
        int32_t qtd = 0;
        Top__get_order_product_qtd(order_id, PRODUCT_OPTIONS[p].val, &err, &qtd);
        if (err == Error__OK && qtd > 0) {
            mvwprintw(win, row, 4, "- %dx %.*s", qtd, max_x - 12, PRODUCT_OPTIONS[p].label);
            row++;
        }
    }

    wrefresh(win);
}

void render_drivers(WINDOW *win, Driver drivers[], int count) {
    werase(win);
    draw_box_with_title(win, "DELIVERY DRIVERS & BAGS", 4, false);

    int max_y, max_x;
    getmaxyx(win, max_y, max_x);
    int row = 2;

    for (int i = 0; i < count; i++) {
        if (row + 3 >= max_y) break;

        const char *status_str = "UNKNOWN";
        int status_color = 1;

        switch (drivers[i].status) {
            case DRIVER_IDLE:       status_str = "IDLE (At Store)"; status_color = 4; break;
            case DRIVER_DELIVERING: status_str = "DELIVERING";      status_color = 2; break;
            case DRIVER_RETURNING:  status_str = "RETURNING";       status_color = 1; break;
        }

        wattron(win, A_BOLD);
        mvwprintw(win, row, 2, "[Driver %d] %s", drivers[i].id, drivers[i].name);
        wattroff(win, A_BOLD);

        wattron(win, COLOR_PAIR(status_color));
        mvwprintw(win, row, max_x - (int)strlen(status_str) - 3, "%s", status_str);
        wattroff(win, COLOR_PAIR(status_color));

        row++;
        if (drivers[i].bag_count == 0) {
            mvwprintw(win, row, 4, "Bag: [Empty]");
            row += 2;
        } else {
            mvwprintw(win, row, 4, "Bag Contents (%d):", drivers[i].bag_count);
            row++;
            for (int b = 0; b < drivers[i].bag_count; b++) {
                if (row >= max_y - 1) break;
                mvwprintw(win, row, 6, "* Order #%d -> %s (%s)",
                          drivers[i].bag[b].id,
                          drivers[i].bag[b].client,
                          drivers[i].bag[b].address);
                row++;
            }
            row++;
        }
    }
    wrefresh(win);
}

void open_new_order_modal(void) {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int modal_h = 18;
    int modal_w = 58;
    if (modal_w > max_x - 4) modal_w = max_x - 4;
    if (modal_h > max_y - 2) modal_h = max_y - 2;

    int start_y = (max_y - modal_h) / 2;
    int start_x = (max_x - modal_w) / 2;

    WINDOW *modal = newwin(modal_h, modal_w, start_y, start_x);
    keypad(modal, TRUE);

    int field = 0;
    int user_idx = (NUM_USERS > 1) ? 1 : 0;
    int addr_idx = (NUM_ADDRS > 1) ? 1 : 0;
    int prod_idx = (NUM_PRODUCTS > 1) ? 1 : 0;
    int32_t qty_val = 1;

    bool has_draft = false;
    char status_msg[64] = "";
    int status_color = 2;

    while (1) {
        werase(modal);
        draw_box_with_title(modal, has_draft ? "NEW ORDER (Draft Active)" : "NEW ORDER", 2, true);

        if (field == 0) wattron(modal, A_REVERSE | A_BOLD);
        mvwprintw(modal, 2, 3, "User:     < %-30s >", USER_OPTIONS[user_idx].label);
        if (field == 0) wattroff(modal, A_REVERSE | A_BOLD);

        if (field == 1) wattron(modal, A_REVERSE | A_BOLD);
        mvwprintw(modal, 4, 3, "Address:  < %-30s >", ADDR_OPTIONS[addr_idx].label);
        if (field == 1) wattroff(modal, A_REVERSE | A_BOLD);

        if (field == 2) wattron(modal, A_REVERSE | A_BOLD);
        mvwprintw(modal, 6, 3, "Product:  < %-30s >", PRODUCT_OPTIONS[prod_idx].label);
        if (field == 2) wattroff(modal, A_REVERSE | A_BOLD);

        if (field == 3) wattron(modal, A_REVERSE | A_BOLD);
        mvwprintw(modal, 8, 3, "Quantity: < %-30d >", qty_val);
        if (field == 3) wattroff(modal, A_REVERSE | A_BOLD);

        if (field == 4) wattron(modal, A_REVERSE | A_BOLD | COLOR_PAIR(4));
        mvwprintw(modal, 10, 3, "[ + Add Product ]");
        if (field == 4) wattroff(modal, A_REVERSE | A_BOLD | COLOR_PAIR(4));

        if (field == 5) wattron(modal, A_REVERSE | A_BOLD | COLOR_PAIR(2));
        mvwprintw(modal, 12, 3, "[ Confirm & Send to Queue ]");
        if (field == 5) wattroff(modal, A_REVERSE | A_BOLD | COLOR_PAIR(2));

        if (status_msg[0] != '\0') {
            wattron(modal, COLOR_PAIR(status_color) | A_BOLD);
            mvwprintw(modal, 14, 3, "%.*s", modal_w - 6, status_msg);
            wattroff(modal, COLOR_PAIR(status_color) | A_BOLD);
        }

        mvwprintw(modal, modal_h - 2, 3, "[Up/Down] Nav [Left/Right] Val [Enter] Act [Esc] Cancel");
        wrefresh(modal);

        int ch = wgetch(modal);
        if (ch == 27 || ch == 'q' || ch == 'Q') {
            if (has_draft) {
                Error__ERROR err = Error__OK;
                Top__discard_order(&err);
            }
            break;
        } else if (ch == KEY_UP) {
            field = (field - 1 + 6) % 6;
        } else if (ch == KEY_DOWN || ch == '\t') {
            field = (field + 1) % 6;
        } else if (ch == KEY_LEFT) {
            if (field == 0 && !has_draft && NUM_USERS > 0) user_idx = (user_idx - 1 + NUM_USERS) % NUM_USERS;
            if (field == 1 && !has_draft && NUM_ADDRS > 0) addr_idx = (addr_idx - 1 + NUM_ADDRS) % NUM_ADDRS;
            if (field == 2 && NUM_PRODUCTS > 0) prod_idx = (prod_idx - 1 + NUM_PRODUCTS) % NUM_PRODUCTS;
            if (field == 3 && qty_val > 1) qty_val--;
        } else if (ch == KEY_RIGHT) {
            if (field == 0 && !has_draft && NUM_USERS > 0) user_idx = (user_idx + 1) % NUM_USERS;
            if (field == 1 && !has_draft && NUM_ADDRS > 0) addr_idx = (addr_idx + 1) % NUM_ADDRS;
            if (field == 2 && NUM_PRODUCTS > 0) prod_idx = (prod_idx + 1) % NUM_PRODUCTS;
            if (field == 3) qty_val++;
        } else if (ch >= '0' && ch <= '9' && field == 3) {
            int digit = ch - '0';
            if (qty_val < 1000) qty_val = qty_val * 10 + digit;
        } else if ((ch == KEY_BACKSPACE || ch == 127 || ch == 8) && field == 3) {
            qty_val /= 10;
            if (qty_val < 1) qty_val = 1;
        } else if (ch == '\n' || ch == KEY_ENTER) {
            if (field < 4) {
                field++;
            } else if (field == 4) {
                Error__ERROR err = Error__OK;
                if (!has_draft) {
                    Top__create_order(ADDR_OPTIONS[addr_idx].val, USER_OPTIONS[user_idx].val, &err);
                    if (err != Error__OK) {
                        snprintf(status_msg, sizeof(status_msg), "%s", error_to_str(err));
                        status_color = 3;
                        continue;
                    }
                    has_draft = true;
                }
                Top__add_product_order(PRODUCT_OPTIONS[prod_idx].val, qty_val, &err);
                if (err == Error__OK) {
                    snprintf(status_msg, sizeof(status_msg), "Added %dx %s to draft!",
                             qty_val, PRODUCT_OPTIONS[prod_idx].label);
                    status_color = 2;
                    qty_val = 1;
                } else {
                    snprintf(status_msg, sizeof(status_msg), "%s", error_to_str(err));
                    status_color = 3;
                }
            } else if (field == 5) {
                Error__ERROR err = Error__OK;
                int32_t placed_oid = 0;
                Top__place_order(&err, &placed_oid);
                if (err == Error__OK) {
                    snprintf(status_msg, sizeof(status_msg), "Order #%d sent to kitchen! Press Esc.", placed_oid);
                    status_color = 2;
                    has_draft = false;
                } else {
                    snprintf(status_msg, sizeof(status_msg), "%s", error_to_str(err));
                    status_color = 3;
                }
            }
        }
    }

    delwin(modal);
    touchwin(stdscr);
    refresh();
}

// --- Main Application Loop ---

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
        init_pair(1, COLOR_CYAN, COLOR_BLACK);
        init_pair(2, COLOR_GREEN, COLOR_BLACK);
        init_pair(3, COLOR_RED, COLOR_BLACK);
        init_pair(4, COLOR_YELLOW, COLOR_BLACK);
    }

    ActivePane active_pane = PANE_PLACED;
    int sel_placed = 0;
    int sel_kitchen = 0;
    int sel_counter = 0;

    char footer_msg[96] = "";
    int footer_color = 2;
    int ch;

    WINDOW *win_queue = NULL;
    WINDOW *win_details = NULL;
    WINDOW *win_kitchen = NULL;
    WINDOW *win_counter = NULL;
    WINDOW *win_drivers = NULL;

    int prev_h = 0, prev_w = 0;

    while (1) {
        int h, w;
        getmaxyx(stdscr, h, w);

        if (h != prev_h || w != prev_w) {
            if (win_queue) delwin(win_queue);
            if (win_details) delwin(win_details);
            if (win_kitchen) delwin(win_kitchen);
            if (win_counter) delwin(win_counter);
            if (win_drivers) delwin(win_drivers);

            clear();
            refresh();

            int queue_h     = h / 6;
            int left_w      = (w * 2) / 5;
            int right_w     = w - left_w;
            int body_h      = h - queue_h - 1;
            int details_h   = (body_h * 2) / 5;
            int remaining_h = body_h - details_h;
            int kitchen_h   = remaining_h / 2;
            int counter_h   = remaining_h - kitchen_h;

            win_queue   = newwin(queue_h, w, 0, 0);
            win_details = newwin(details_h, left_w, queue_h, 0);
            win_kitchen = newwin(kitchen_h, left_w, queue_h + details_h, 0);
            win_counter = newwin(counter_h, left_w, queue_h + details_h + kitchen_h, 0);
            win_drivers = newwin(body_h, right_w, queue_h, left_w);

            prev_h = h;
            prev_w = w;
        }

        Error__ERROR q_err;
        int32_t placed_sz = 0;
        Top__get_placed_size(&q_err, &placed_sz);

        int32_t kitchen_ids[MAX_SLOTS];
        int32_t counter_ids[MAX_SLOTS];
        int prep_sz = collect_kitchen_orders(kitchen_ids, MAX_SLOTS);
        int counter_sz = collect_counter_orders(counter_ids, MAX_SLOTS);

        if (q_err == Error__OK && placed_sz > 0) {
            if (sel_placed >= placed_sz) sel_placed = placed_sz - 1;
        } else {
            sel_placed = 0;
        }

        if (prep_sz > 0) {
            if (sel_kitchen >= prep_sz) sel_kitchen = prep_sz - 1;
        } else {
            sel_kitchen = 0;
        }

        if (counter_sz > 0) {
            if (sel_counter >= counter_sz) sel_counter = counter_sz - 1;
        } else {
            sel_counter = 0;
        }

        int32_t inspected_oid = 0;
        const char *inspected_state = "NONE";
        Error__ERROR tmp_err;

        if (active_pane == PANE_PLACED && placed_sz > 0) {
            Top__get_placed_element(sel_placed + 1, &tmp_err, &inspected_oid);
            inspected_state = "PLACED";
        } else if (active_pane == PANE_PREPARING && prep_sz > 0) {
            inspected_oid = kitchen_ids[sel_kitchen];
            inspected_state = "PREPARING";
        } else if (active_pane == PANE_READY && counter_sz > 0) {
            inspected_oid = counter_ids[sel_counter];
            inspected_state = "READY";
        }

        render_placed_queue(win_queue, sel_placed, active_pane == PANE_PLACED);
        render_details(win_details, inspected_oid, inspected_state);
        render_kitchen(win_kitchen, kitchen_ids, prep_sz, sel_kitchen, active_pane == PANE_PREPARING);
        render_counter(win_counter, counter_ids, counter_sz, sel_counter, active_pane == PANE_READY);
        render_drivers(win_drivers, drivers, d_count);

        move(h - 1, 0);
        clrtoeol();
        mvprintw(h - 1, 2, "[Tab] Pane | [Arrows] Sel | [n] New | [t] Take Next | [r] Ready | [q] Quit");
        if (footer_msg[0] != '\0') {
            attron(COLOR_PAIR(footer_color) | A_BOLD);
            mvprintw(h - 1, w - (int)strlen(footer_msg) - 2, "%s", footer_msg);
            attroff(COLOR_PAIR(footer_color) | A_BOLD);
        }
        refresh();

        ch = getch();
        footer_msg[0] = '\0';

        if (ch == 'q' || ch == 'Q') {
            break;
        } else if (ch == '\t') {
            active_pane = (ActivePane)((active_pane + 1) % 3);
        } else if (ch == 'n' || ch == 'N') {
            open_new_order_modal();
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
                snprintf(footer_msg, sizeof(footer_msg), "Preparing #%d!", next_oid);
                footer_color = 2;
                active_pane = PANE_PREPARING;
            } else {
                snprintf(footer_msg, sizeof(footer_msg), "%s", error_to_str(err));
                footer_color = 3;
            }
        } else if (ch == 'r' || ch == 'R') {
            int32_t target_oid = (prep_sz > 0) ? kitchen_ids[sel_kitchen] : 0;
            Error__ERROR err = Error__OK;
            Top__kitchen_ready_order(target_oid, &err);
            if (err == Error__OK) {
                snprintf(footer_msg, sizeof(footer_msg), "Order #%d READY!", target_oid);
                footer_color = 2;
            } else {
                snprintf(footer_msg, sizeof(footer_msg), "%s", error_to_str(err));
                footer_color = 3;
            }
        } else if (ch == KEY_LEFT || ch == KEY_UP) {
            if (active_pane == PANE_PLACED && placed_sz > 0) {
                sel_placed = (sel_placed - 1 + placed_sz) % placed_sz;
            } else if (active_pane == PANE_PREPARING && prep_sz > 0) {
                sel_kitchen = (sel_kitchen - 1 + prep_sz) % prep_sz;
            } else if (active_pane == PANE_READY && counter_sz > 0) {
                sel_counter = (sel_counter - 1 + counter_sz) % counter_sz;
            }
        } else if (ch == KEY_RIGHT || ch == KEY_DOWN) {
            if (active_pane == PANE_PLACED && placed_sz > 0) {
                sel_placed = (sel_placed + 1) % placed_sz;
            } else if (active_pane == PANE_PREPARING && prep_sz > 0) {
                sel_kitchen = (sel_kitchen + 1) % prep_sz;
            } else if (active_pane == PANE_READY && counter_sz > 0) {
                sel_counter = (sel_counter + 1) % counter_sz;
            }
        }
    }

    delwin(win_queue);
    delwin(win_details);
    delwin(win_kitchen);
    delwin(win_counter);
    delwin(win_drivers);
    endwin();

    return 0;
}
