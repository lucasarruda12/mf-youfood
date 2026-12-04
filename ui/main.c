#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "Top.h"
#include "Error.h"
#include "Context.h"
#include "Queue_ctx.h"

#define MAX_ORDERS 20
#define MAX_DRIVERS 10
#define MAX_ITEMS 5

// Map your Context.h enum constants to readable labels for the TUI selector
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

// Replace/uncomment with the exact enum constants generated in ./lang/c/Context.h
static const UserOption USER_OPTIONS[] = {
    { Context__default_user, "Default User (Invalid)" },
    // { Context__alice,     "Alice" },
    // { Context__bob,       "Bob" },
};
static const int NUM_USERS = sizeof(USER_OPTIONS) / sizeof(USER_OPTIONS[0]);

static const AddressOption ADDR_OPTIONS[] = {
    { Context__default_addr, "Default Addr (Invalid)" },
    // { Context__addr_1,    "742 Evergreen Terrace" },
    // { Context__addr_2,    "123 Maple Street" },
};
static const int NUM_ADDRS = sizeof(ADDR_OPTIONS) / sizeof(ADDR_OPTIONS[0]);

static const ProductOption PRODUCT_OPTIONS[] = {
    { Context__default_prod, "Select Product..." },
    // { Context__burger,    "Smash Burger" },
    // { Context__pizza,     "Pepperoni Pizza" },
    // { Context__tacos,     "Chicken Tacos" },
    // { Context__salad,     "Caesar Salad" },
    // { Context__fries,     "Large Fries" },
    // { Context__soda,      "Coke" },
};
static const int NUM_PRODUCTS = sizeof(PRODUCT_OPTIONS) / sizeof(PRODUCT_OPTIONS[0]);

// --- Data Structures ---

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

// --- Sample Data Initialization (for Late & Drivers panes) ---

void init_sample_data(Order late[], int *l_count, Driver drivers[], int *d_count) {
    *l_count = 2;
    late[0] = (Order){98, "Evan Wright", "404 Not Found Blvd", {"2x Pad Thai", "1x Spring Rolls"}, 2, 48};
    late[1] = (Order){99, "Fiona Gallagher", "2119 N Wallace St", {"1x Family Lasagna"}, 1, 55};

    *d_count = 3;
    drivers[0] = (Driver){1, "Marcus Vance", DRIVER_DELIVERING, {
        {95, "George Miller", "12 Fury Road", {"1x BBQ Ribs"}, 1, 30},
        {96, "Hannah Abbott", "9 Privet Drive", {"2x Fish & Chips"}, 1, 28}
    }, 2};
    drivers[1] = (Driver){2, "Elena Rostova", DRIVER_IDLE, {}, 0};
    drivers[2] = (Driver){3, "Samir Patel", DRIVER_RETURNING, {}, 0};
}

const char *order_state_to_str(Context__ORDER_STATE st) {
    switch (st) {
        case Context__PLACED:    return "PLACED";
        case Context__PREPARING: return "PREPARING";
        case Context__READY:     return "READY";
        case Context__MOVING:    return "MOVING";
        case Context__DELIVERED: return "DELIVERED";
        default:                 return "UNKNOWN";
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

// --- UI Rendering Helpers ---

void draw_box_with_title(WINDOW *win, const char *title, int color_pair) {
    wattron(win, COLOR_PAIR(color_pair));
    box(win, 0, 0);
    mvwprintw(win, 0, 2, " %s ", title);
    wattroff(win, COLOR_PAIR(color_pair));
}

void render_queue(WINDOW *win, int selected_idx) {
    werase(win);
    draw_box_with_title(win, "ACTIVE ORDER QUEUE (Use Left/Right Arrows)", 1);

    int max_y, max_x;
    getmaxyx(win, max_y, max_x);
    int y = max_y / 2;
    int x = 3;

    Error__ERROR ok;
    int32_t q_size = 0;
    Top__get_queue_size(&ok, &q_size);
    if (ok != Error__OK) {
        wrefresh(win);
        return;
    }

    for (int32_t i = 1; i <= q_size; i++) {
        int32_t order_id = 0;
        Top__get_queue_element(i, &ok, &order_id);
        if (ok != Error__OK) continue;

        char label[32];
        snprintf(label, sizeof(label), " #%d ", order_id);
        if (x + (int)strlen(label) >= max_x - 2) break;

        if ((i - 1) == selected_idx) {
            wattron(win, A_REVERSE | A_BOLD | COLOR_PAIR(2));
            mvwprintw(win, y, x, "%s", label);
            wattroff(win, A_REVERSE | A_BOLD | COLOR_PAIR(2));
        } else {
            mvwprintw(win, y, x, "%s", label);
        }
        x += strlen(label) + 2;
    }
    wrefresh(win);
}

void render_details(WINDOW *win, int selected_idx) {
    werase(win);
    draw_box_with_title(win, "ORDER DETAILS", 2);

    int max_y, max_x;
    getmaxyx(win, max_y, max_x);

    Error__ERROR err;
    int32_t q_size = 0;
    Top__get_queue_size(&err, &q_size);

    if (err != Error__OK || q_size <= 0 || selected_idx < 0 || selected_idx >= q_size) {
        mvwprintw(win, 2, 2, "No order selected.");
        wrefresh(win);
        return;
    }

    int32_t order_id = 0;
    Top__get_queue_element(selected_idx + 1, &err, &order_id);
    if (err != Error__OK) {
        mvwprintw(win, 2, 2, "Unable to read queue element.");
        wrefresh(win);
        return;
    }

    int32_t distinct_products = 0;
    Context__USER uu = 0;
    Context__ADDRESS aa = 0;
    Context__ORDER_STATE st = Context__PLACED;

    Top__get_order_info(order_id, &err, &distinct_products, &aa, &uu, &st);
    if (err != Error__OK) {
        mvwprintw(win, 2, 2, "Order #%d details not found.", order_id);
        wrefresh(win);
        return;
    }

    wattron(win, A_BOLD);
    mvwprintw(win, 2, 2, "Order ID: #%d (%d item types)", order_id, distinct_products);
    wattroff(win, A_BOLD);

    mvwprintw(win, 3, 2, "State:    %s", order_state_to_str(st));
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

void render_late(WINDOW *win, Order late[], int count) {
    werase(win);
    draw_box_with_title(win, "LATE ORDERS (!)", 3);

    int max_y, max_x;
    getmaxyx(win, max_y, max_x);

    int row = 2;
    for (int i = 0; i < count; i++) {
        if (row + 2 >= max_y) break;

        wattron(win, COLOR_PAIR(3) | A_BOLD);
        mvwprintw(win, row, 2, "#%d - %s (%d mins elapsed)", late[i].id, late[i].client, late[i].minutes_elapsed);
        wattroff(win, COLOR_PAIR(3) | A_BOLD);

        mvwprintw(win, row + 1, 4, "Addr: %.*s", max_x - 12, late[i].address);
        row += 3;
    }
    wrefresh(win);
}

void render_drivers(WINDOW *win, Driver drivers[], int count) {
    werase(win);
    draw_box_with_title(win, "DELIVERY DRIVERS & BAGS", 4);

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

    // Fields: 0=User, 1=Addr, 2=Product, 3=Qty, 4=[Add Item], 5=[Confirm Order]
    int field = 0;
    int user_idx = (NUM_USERS > 1) ? 1 : 0;
    int addr_idx = (NUM_ADDRS > 1) ? 1 : 0;
    int prod_idx = (NUM_PRODUCTS > 1) ? 1 : 0;
    int32_t qty_val = 1;

    int32_t draft_oid = 0;
    char status_msg[64] = "";
    int status_color = 2;

    while (1) {
        werase(modal);
        char title[48];
        if (draft_oid > 0) {
            snprintf(title, sizeof(title), "NEW ORDER (Draft #%d)", draft_oid);
        } else {
            snprintf(title, sizeof(title), "NEW ORDER");
        }
        draw_box_with_title(modal, title, 2);

        // Field 0: User (locked once draft order is created)
        if (field == 0) wattron(modal, A_REVERSE | A_BOLD);
        mvwprintw(modal, 2, 3, "User:     < %-30s >", USER_OPTIONS[user_idx].label);
        if (field == 0) wattroff(modal, A_REVERSE | A_BOLD);

        // Field 1: Address (locked once draft order is created)
        if (field == 1) wattron(modal, A_REVERSE | A_BOLD);
        mvwprintw(modal, 4, 3, "Address:  < %-30s >", ADDR_OPTIONS[addr_idx].label);
        if (field == 1) wattroff(modal, A_REVERSE | A_BOLD);

        // Field 2: Product
        if (field == 2) wattron(modal, A_REVERSE | A_BOLD);
        mvwprintw(modal, 6, 3, "Product:  < %-30s >", PRODUCT_OPTIONS[prod_idx].label);
        if (field == 2) wattroff(modal, A_REVERSE | A_BOLD);

        // Field 3: Quantity
        if (field == 3) wattron(modal, A_REVERSE | A_BOLD);
        mvwprintw(modal, 8, 3, "Quantity: < %-30d >", qty_val);
        if (field == 3) wattroff(modal, A_REVERSE | A_BOLD);

        // Field 4: Add Item button
        if (field == 4) wattron(modal, A_REVERSE | A_BOLD | COLOR_PAIR(4));
        mvwprintw(modal, 10, 3, "[ + Add Product ]");
        if (field == 4) wattroff(modal, A_REVERSE | A_BOLD | COLOR_PAIR(4));

        // Field 5: Confirm Order button
        if (field == 5) wattron(modal, A_REVERSE | A_BOLD | COLOR_PAIR(2));
        mvwprintw(modal, 12, 3, "[ Confirm & Send to Queue ]");
        if (field == 5) wattroff(modal, A_REVERSE | A_BOLD | COLOR_PAIR(2));

        // Feedback line
        if (status_msg[0] != '\0') {
            wattron(modal, COLOR_PAIR(status_color) | A_BOLD);
            mvwprintw(modal, 14, 3, "%.*s", modal_w - 6, status_msg);
            wattroff(modal, COLOR_PAIR(status_color) | A_BOLD);
        }

        mvwprintw(modal, modal_h - 2, 3, "[Up/Down] Nav [Left/Right] Val [Enter] Act [Esc] Close");
        wrefresh(modal);

        int ch = wgetch(modal);
        if (ch == 27 || ch == 'q' || ch == 'Q') {
            break;
        } else if (ch == KEY_UP) {
            field = (field - 1 + 6) % 6;
        } else if (ch == KEY_DOWN || ch == '\t') {
            field = (field + 1) % 6;
        } else if (ch == KEY_LEFT) {
            if (field == 0 && draft_oid == 0 && NUM_USERS > 0) user_idx = (user_idx - 1 + NUM_USERS) % NUM_USERS;
            if (field == 1 && draft_oid == 0 && NUM_ADDRS > 0) addr_idx = (addr_idx - 1 + NUM_ADDRS) % NUM_ADDRS;
            if (field == 2 && NUM_PRODUCTS > 0) prod_idx = (prod_idx - 1 + NUM_PRODUCTS) % NUM_PRODUCTS;
            if (field == 3 && qty_val > 1) qty_val--;
        } else if (ch == KEY_RIGHT) {
            if (field == 0 && draft_oid == 0 && NUM_USERS > 0) user_idx = (user_idx + 1) % NUM_USERS;
            if (field == 1 && draft_oid == 0 && NUM_ADDRS > 0) addr_idx = (addr_idx + 1) % NUM_ADDRS;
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
                if (draft_oid == 0) {
                    Top__make_request(ADDR_OPTIONS[addr_idx].val, USER_OPTIONS[user_idx].val, &err, &draft_oid);
                    if (err != Error__OK) {
                        draft_oid = 0;
                        snprintf(status_msg, sizeof(status_msg), "Error creating order (check user/addr/full)!");
                        status_color = 3;
                        continue;
                    }
                }
                Top__add_order_product(draft_oid, PRODUCT_OPTIONS[prod_idx].val, qty_val, &err);
                if (err == Error__OK) {
                    snprintf(status_msg, sizeof(status_msg), "Added %dx %s to Order #%d!",
                             qty_val, PRODUCT_OPTIONS[prod_idx].label, draft_oid);
                    status_color = 2;
                    qty_val = 1;
                } else {
                    snprintf(status_msg, sizeof(status_msg), "Invalid product or quantity!");
                    status_color = 3;
                }
            } else if (field == 5) {
                if (draft_oid == 0) {
                    snprintf(status_msg, sizeof(status_msg), "Add at least one product first!");
                    status_color = 3;
                } else {
                    Error__ERROR err = Error__OK;
                    Top__confirm_order(draft_oid, &err);
                    if (err == Error__OK) {
                        snprintf(status_msg, sizeof(status_msg), "Order #%d sent to kitchen! Press Esc.", draft_oid);
                        status_color = 2;
                        draft_oid = 0;
                    } else {
                        snprintf(status_msg, sizeof(status_msg), "Cannot confirm (empty or queue full)!");
                        status_color = 3;
                    }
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
    Order late[MAX_ORDERS];
    Driver drivers[MAX_DRIVERS];
    int l_count = 0, d_count = 0;

    init_sample_data(late, &l_count, drivers, &d_count);

    Context__INITIALISATION();
    Error__INITIALISATION();
    Queue_ctx__INITIALISATION();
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

    int selected_idx = 0;
    int ch;

    WINDOW *win_queue = NULL;
    WINDOW *win_details = NULL;
    WINDOW *win_late = NULL;
    WINDOW *win_drivers = NULL;

    int prev_h = 0, prev_w = 0;

    while (1) {
        int h, w;
        getmaxyx(stdscr, h, w);

        if (h != prev_h || w != prev_w) {
            if (win_queue) delwin(win_queue);
            if (win_details) delwin(win_details);
            if (win_late) delwin(win_late);
            if (win_drivers) delwin(win_drivers);

            clear();
            refresh();

            int queue_h   = h / 6;
            int left_w    = (w * 2) / 5;
            int right_w   = w - left_w;
            int details_h = (h * 2) / 6;
            int late_h    = h - queue_h - details_h;
            int drivers_h = h - queue_h;

            win_queue   = newwin(queue_h, w, 0, 0);
            win_details = newwin(details_h, left_w, queue_h, 0);
            win_late    = newwin(late_h, left_w, queue_h + details_h, 0);
            win_drivers = newwin(drivers_h, right_w, queue_h, left_w);

            prev_h = h;
            prev_w = w;
        }

        Error__ERROR q_err;
        int32_t live_q_size = 0;
        Top__get_queue_size(&q_err, &live_q_size);

        if (q_err == Error__OK && live_q_size > 0) {
            if (selected_idx >= live_q_size) {
                selected_idx = live_q_size - 1;
            }
        } else {
            selected_idx = 0;
        }

        render_queue(win_queue, selected_idx);
        render_details(win_details, selected_idx);
        render_late(win_late, late, l_count);
        render_drivers(win_drivers, drivers, d_count);

        mvprintw(h - 1, 2, "Controls: [Left/Right] Select Order | [n] New Order | [q] Quit");
        refresh();

        ch = getch();
        if (ch == 'q' || ch == 'Q') {
            break;
        } else if (ch == 'n' || ch == 'N') {
            open_new_order_modal();
            prev_h = 0;
            prev_w = 0;
        } else if (ch == KEY_LEFT) {
            if (q_err == Error__OK && live_q_size > 0) {
                selected_idx = (selected_idx - 1 + live_q_size) % live_q_size;
            }
        } else if (ch == KEY_RIGHT) {
            if (q_err == Error__OK && live_q_size > 0) {
                selected_idx = (selected_idx + 1) % live_q_size;
            }
        }
    }

    delwin(win_queue);
    delwin(win_details);
    delwin(win_late);
    delwin(win_drivers);
    endwin();

    return 0;
}