#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "Top.h"
#include "Error.h"

#define MAX_ORDERS 20
#define MAX_DRIVERS 10
#define MAX_ITEMS 5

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

// --- Sample Data Initialization ---

void init_sample_data(Order queue[], int *q_count, Order late[], int *l_count, Driver drivers[], int *d_count) {
    // Active Queue Orders
    *q_count = 4;
    queue[0] = (Order){101, "Alice Smith", "742 Evergreen Terrace", {"2x Smash Burger", "1x Large Fries", "1x Coke"}, 3, 12};
    queue[1] = (Order){102, "Bob Johnson", "123 Maple Street, Apt 4B", {"1x Pepperoni Pizza", "1x Garlic Knots"}, 2, 18};
    queue[2] = (Order){103, "Charlie Brown", "88 Oak Avenue", {"3x Chicken Tacos", "1x Nachos", "2x Horchata"}, 3, 5};
    queue[3] = (Order){104, "Diana Prince", "1600 Pennsylvania Ave", {"1x Caesar Salad", "1x Sparkling Water"}, 2, 2};

    // Late Orders (Removed from active queue)
    *l_count = 2;
    late[0] = (Order){98, "Evan Wright", "404 Not Found Blvd", {"2x Pad Thai", "1x Spring Rolls"}, 2, 48};
    late[1] = (Order){99, "Fiona Gallagher", "2119 N Wallace St", {"1x Family Lasagna"}, 1, 55};

    // Delivery Drivers
    *d_count = 3;
    drivers[0] = (Driver){1, "Marcus Vance", DRIVER_DELIVERING, {
        {95, "George Miller", "12 Fury Road", {"1x BBQ Ribs"}, 1, 30},
        {96, "Hannah Abbott", "9 Privet Drive", {"2x Fish & Chips"}, 1, 28}
    }, 2};

    drivers[1] = (Driver){2, "Elena Rostova", DRIVER_IDLE, {}, 0};

    drivers[2] = (Driver){3, "Samir Patel", DRIVER_RETURNING, {}, 0};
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
    if (ok != Error__OK) { // Check exact enum constant name in Error.h (e.g. Error__Ok or Error__OK)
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


void render_details(WINDOW *win, Order *ord) {
    werase(win);
    draw_box_with_title(win, "ORDER DETAILS", 2);

    if (!ord) {
        mvwprintw(win, 2, 2, "No order selected.");
        wrefresh(win);
        return;
    }

    int max_y, max_x;
    getmaxyx(win, max_y, max_x);
    (void)max_y; // suppress unused warning

    wattron(win, A_BOLD);
    mvwprintw(win, 2, 2, "Order ID: #%d", ord->id);
    wattroff(win, A_BOLD);

    mvwprintw(win, 3, 2, "Client:   %.*s", max_x - 14, ord->client);
    mvwprintw(win, 4, 2, "Address:  %.*s", max_x - 14, ord->address);
    
    wattron(win, A_UNDERLINE);
    mvwprintw(win, 6, 2, "Contents:");
    wattroff(win, A_UNDERLINE);

    for (int i = 0; i < ord->item_count; i++) {
        mvwprintw(win, 7 + i, 4, "- %.*s", max_x - 8, ord->items[i]);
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
            row++; // Spacing between drivers
        }
    }
    wrefresh(win);
}

// --- Main Application Loop ---

int main() {
    Order queue[MAX_ORDERS];
    Order late[MAX_ORDERS];
    Driver drivers[MAX_DRIVERS];
    int q_count = 0, l_count = 0, d_count = 0;

    init_sample_data(queue, &q_count, late, &l_count, drivers, &d_count);
    Top__INITIALISATION();

    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_CYAN, COLOR_BLACK);    // Queue / Neutral
        init_pair(2, COLOR_GREEN, COLOR_BLACK);   // Active / Details
        init_pair(3, COLOR_RED, COLOR_BLACK);     // Late / Alert
        init_pair(4, COLOR_YELLOW, COLOR_BLACK);  // Drivers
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

        // Recreate windows if terminal is resized
        if (h != prev_h || w != prev_w) {
            if (win_queue) delwin(win_queue);
            if (win_details) delwin(win_details);
            if (win_late) delwin(win_late);
            if (win_drivers) delwin(win_drivers);

            clear();
            refresh();

            // Exact layout geometry calculations
            int queue_h   = h / 6;
            int left_w    = (w * 2) / 5;
            int right_w   = w - left_w;
            int details_h = (h * 2) / 6;
            int late_h    = h - queue_h - details_h; // Remaining ~3/6
            int drivers_h = h - queue_h;             // Remaining ~5/6

            win_queue   = newwin(queue_h, w, 0, 0);
            win_details = newwin(details_h, left_w, queue_h, 0);
            win_late    = newwin(late_h, left_w, queue_h + details_h, 0);
            win_drivers = newwin(drivers_h, right_w, queue_h, left_w);

            prev_h = h;
            prev_w = w;
        }

        // Render all panes
        render_queue(win_queue, selected_idx);
        render_details(win_details, q_count > 0 ? &queue[selected_idx] : NULL);
        render_late(win_late, late, l_count);
        render_drivers(win_drivers, drivers, d_count);

        // Footer instructions
        mvprintw(h - 1, 2, "Controls: [Left/Right] Select Order | [q] Quit");
        refresh();

        // Handle input
        ch = getch();
        if (ch == 'q' || ch == 'Q') {
            break;
        } else if (ch == KEY_LEFT) {
            if (q_count > 0) {
                selected_idx = (selected_idx - 1 + q_count) % q_count;
            }
        } else if (ch == KEY_RIGHT) {
            if (q_count > 0) {
                selected_idx = (selected_idx + 1) % q_count;
            }
        }
    }

    // Cleanup
    delwin(win_queue);
    delwin(win_details);
    delwin(win_late);
    delwin(win_drivers);
    endwin();

    return 0;
}
