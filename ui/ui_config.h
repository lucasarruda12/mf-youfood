#ifndef UI_CONFIG_H
#define UI_CONFIG_H

#include <stddef.h>
#include <stdint.h>
#include "Context.h"
#include "Error.h"

/* --- Limits --- */

#define MAX_SLOTS       64
#define MAX_DRIVERS     10
#define MAX_MOCK_ITEMS  5
#define FOOTER_MSG_SIZE 96
#define TOAST_MSG_SIZE  96

/* --- Window Titles --- */

#define TITLE_PLACED     "PLACED QUEUE (FIFO)"
#define TITLE_PREPARING  "PREPARING ORDERS"
#define TITLE_READY      "READY ORDERS"
#define TITLE_DETAILS    "ORDER DETAILS"
#define TITLE_DRIVERS    "DELIVERY DRIVERS & BAGS"
#define TITLE_NEW_STAGE1      "NEW ORDER (1/2: Client & Address)"
#define TITLE_NEW_STAGE2      "NEW ORDER (2/2: Add Products)"
#define TITLE_TOAST_ERR  "ERROR"
#define TITLE_TOAST_WARN "NOTICE"
#define TITLE_TOAST_INFO "INFO"

/* --- Legends & Status Copy --- */
#define LEGEND_MAIN           "[Tab] Pane | [Arrows] Sel | [n] New | [t] Take Next | [r] Ready | [q] Quit"
#define LEGEND_MODAL_STAGE1   "[Up/Down] Nav [Left/Right] Val [Enter] Act [Esc] Cancel"
#define LEGEND_MODAL_STAGE2   "[Up/Down] Nav [Left/Right] Val [Enter] Act [Esc] Discard"
#define MSG_DRAFT_CREATED     "Draft created! Add products below."

#define MSG_EMPTY_QUEUE       "(empty)"
#define MSG_EMPTY_PREP        "(none preparing)"
#define MSG_EMPTY_READY       "(none ready)"
#define MSG_EMPTY_ITEMS       "(none)"
#define MSG_NO_SELECTION      "No order selected."
#define MSG_DRAFT_DISCARDED   "Draft discarded."
#define MSG_DETAILS_NOT_FOUND "Order #%d details not found."
#define MSG_FOCUS_PREP_FIRST  "Focus PREPARING pane to mark ready!"
#define MSG_OP_FAILED         "Operation failed!"
#define MSG_UNKNOWN_CLIENT    "Unknown Client"
#define MSG_UNKNOWN_ADDR      "Unknown Address"
#define MSG_UNKNOWN_PROD      "Unknown Product"

#define FMT_ORDER_SENT        "Order #%d sent to kitchen!"
#define FMT_PREPARING_ORDER   "Preparing #%d!"
#define FMT_ORDER_READY       "Order #%d READY!"
#define FMT_ADDED_PRODUCT     "Added %dx %s to draft!"

/* --- Order State & Details Labels --- */

#define STATE_NONE            "NONE"
#define STATE_PLACED          "PLACED"
#define STATE_PREPARING       "PREPARING"
#define STATE_READY           "READY"

#define LBL_DETAILS_ID        "Order ID: #%d (%d item types)"
#define LBL_DETAILS_STATE     "State:    %.*s"
#define LBL_DETAILS_CLIENT    "Client:   %.*s"
#define LBL_DETAILS_ADDRESS   "Address:  %.*s"
#define LBL_DETAILS_CONTENTS  "Contents:"

/* Modal Labels & Buttons */

#define LBL_MODAL_USER        "User:     < %-30s >"
#define LBL_MODAL_ADDR        "Address:  < %-30s >"
#define LBL_MODAL_CLIENT_RO   "Client:   %.*s"
#define LBL_MODAL_ADDR_RO     "Address:  %.*s"
#define LBL_MODAL_PROD        "Product:  < %-30s >"
#define LBL_MODAL_QTY         "Quantity: < %-30d >"
#define LBL_MODAL_ITEMS       "Items: %.*s"
#define BTN_CREATE_DRAFT      "[ Create Draft -> ]"
#define BTN_ADD_PRODUCT       "[ + Add Product ]"
#define BTN_CONFIRM_ORDER     "[ Confirm & Send to Queue ]"
#define BTN_DISCARD_ORDER     "[ Discard Draft ]"

/* --- Driver Labels (Temporary Mock) --- */

#define DRV_STATUS_IDLE       "IDLE (At Store)"
#define DRV_STATUS_DELIVERING "DELIVERING"
#define DRV_STATUS_RETURNING  "RETURNING"
#define DRV_STATUS_UNKNOWN    "UNKNOWN"
#define LBL_DRIVER_HEADER     "[Driver %d] %s"
#define LBL_BAG_EMPTY         "Bag: [Empty]"
#define LBL_BAG_CONTENTS      "Bag Contents (%d):"
#define LBL_BAG_ENTRY         "* Order #%d -> %s (%s)"

/* --- Shared UI Types --- */

typedef enum {
    UI_COLOR_CYAN   = 1,
    UI_COLOR_GREEN  = 2,
    UI_COLOR_RED    = 3,
    UI_COLOR_YELLOW = 4
} UiColorPair;

typedef enum {
    PANE_PLACED    = 0,
    PANE_PREPARING = 1,
    PANE_READY     = 2,
    PANE_COUNT     = 3
} ActivePane;

typedef struct {
    ActivePane active_pane;
    int sel_placed;
    int sel_kitchen;
    int sel_counter;
    char toast_msg[TOAST_MSG_SIZE];
    UiColorPair toast_color;
} AppState;

/* --- Compile-Time Error Lookup Table --- */

static inline const char *error_to_str(Error__ERROR err) {
    static const char *const ERROR_MESSAGES[] = {
        [Error__OK]                        = "OK",
        [Error__InvalidAddress]            = "Invalid address!",
        [Error__InvalidUser]               = "Invalid user!",
        [Error__DraftInProgress]           = "A draft is already in progress!",
        [Error__NoDraftInProgress]         = "No draft in progress!",
        [Error__MaxAmmountOfOrdersReached] = "Max amount of orders reached!",
        [Error__InvalidProduct]            = "Select a valid product!",
        [Error__EmptyOrder]                = "Add at least one product first!",
        [Error__QuantityOverflow]          = "Quantity overflow!",
        [Error__QueueIsFull]               = "Placed queue is full!",
        [Error__QueueIsEmpty]              = "Placed queue is empty!",
        [Error__KitchenIsFull]             = "Kitchen preparing slots are full!",
        [Error__CounterIsFull]             = "Ready counter is full!",
        [Error__InvalidOrderNumber]        = "Order is not in preparing list!",
        [Error__OutOfBounds]               = "Value out of bounds!",
    };
    const size_t count = sizeof(ERROR_MESSAGES) / sizeof(ERROR_MESSAGES[0]);

    if ((size_t)err < count && ERROR_MESSAGES[err] != NULL) {
        return ERROR_MESSAGES[err];
    }
    return MSG_OP_FAILED;
}

/* --- Domain Option Tables --- */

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
#define NUM_USERS ((int)(sizeof(USER_OPTIONS) / sizeof(USER_OPTIONS[0])))

static const AddressOption ADDR_OPTIONS[] = {
    { Context__default_addr, "Default Addr (Invalid)" },
    { 1, "742 Evergreen Terrace" },
    { 2, "123 Maple Street" },
};
#define NUM_ADDRS ((int)(sizeof(ADDR_OPTIONS) / sizeof(ADDR_OPTIONS[0])))

static const ProductOption PRODUCT_OPTIONS[] = {
    { Context__default_prod, "Select Product..." },
    { Context__burger,       "Burger" },
    { Context__pizza,        "Pizza" },
    { Context__hotdog,       "Hot Dog" },
    { Context__salad,        "Salad" },
    { Context__fries,        "Fries" },
    { Context__soda,         "Coca-Cola" },
};
#define NUM_PRODUCTS ((int)(sizeof(PRODUCT_OPTIONS) / sizeof(PRODUCT_OPTIONS[0])))

static inline const char *get_user_label(Context__USER uu) {
    for (int i = 0; i < NUM_USERS; i++) {
        if (USER_OPTIONS[i].val == uu) return USER_OPTIONS[i].label;
    }
    return MSG_UNKNOWN_CLIENT;
}

static inline const char *get_addr_label(Context__ADDRESS aa) {
    for (int i = 0; i < NUM_ADDRS; i++) {
        if (ADDR_OPTIONS[i].val == aa) return ADDR_OPTIONS[i].label;
    }
    return MSG_UNKNOWN_ADDR;
}

static inline const char *get_product_label(Context__PRODUCT pp) {
    for (int i = 0; i < NUM_PRODUCTS; i++) {
        if (PRODUCT_OPTIONS[i].val == pp) return PRODUCT_OPTIONS[i].label;
    }
    return MSG_UNKNOWN_PROD;
}

/* --- Temporary Mock Driver Types --- */

typedef struct {
    int id;
    char client[50];
    char address[100];
    char items[MAX_MOCK_ITEMS][50];
    int item_count;
    int minutes_elapsed;
} MockOrder;

typedef enum {
    DRIVER_IDLE,
    DRIVER_DELIVERING,
    DRIVER_RETURNING
} DriverStatus;

typedef struct {
    int id;
    char name[30];
    DriverStatus status;
    MockOrder bag[3];
    int bag_count;
} Driver;

#endif /* UI_CONFIG_H */
