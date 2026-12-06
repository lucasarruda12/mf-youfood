#ifndef UI_CONFIG_H
#define UI_CONFIG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "Context.h"
#include "Error.h"

/* --- Limits --- */

#define MAX_SLOTS       64
#define MAX_DRIVERS     16
#define FOOTER_MSG_SIZE 96
#define TOAST_MSG_SIZE  96

/* --- Window Titles --- */

#define TITLE_PLACED     "PLACED QUEUE (FIFO)"
#define TITLE_PREPARING  "PREPARING ORDERS"
#define TITLE_READY      "READY ORDERS"
#define TITLE_DETAILS    "ORDER DETAILS"
#define TITLE_DRIVERS    "DELIVERY DRIVERS & BAGS"
#define TITLE_NEW_STAGE1 "NEW ORDER (1/2: Client & Address)"
#define TITLE_NEW_STAGE2 "NEW ORDER (2/2: Add Products)"
#define TITLE_TOAST_ERR  "ERROR"
#define TITLE_TOAST_WARN "NOTICE"
#define TITLE_TOAST_INFO "INFO"

/* --- Legends & Status Copy --- */

#define LEGEND_MAIN             "[Tab] Pane | [n] New [t] Take [r] Ready | [a] Assign [s] Send [d] Deliver [b] Return | [q] Quit"
#define LEGEND_MODAL_STAGE1     "[Up/Down] Nav [Left/Right] Val [Enter] Act [Esc] Cancel"
#define LEGEND_MODAL_STAGE2     "[Up/Down] Nav [Left/Right] Val [Enter] Act [Esc] Discard"
#define MSG_DRAFT_CREATED       "Draft created! Add products below."

#define MSG_EMPTY_QUEUE         "(empty)"
#define MSG_EMPTY_PREP          "(none preparing)"
#define MSG_EMPTY_READY         "(none ready)"
#define MSG_EMPTY_DRIVERS       "(no drivers configured)"
#define MSG_EMPTY_ITEMS         "(none)"
#define MSG_NO_SELECTION        "No order selected."
#define MSG_NO_DRIVER_SELECTED  "No driver selected."
#define MSG_DRAFT_DISCARDED     "Draft discarded."
#define MSG_DETAILS_NOT_FOUND   "Order #%d details not found."
#define MSG_FOCUS_PREP_FIRST    "Focus PREPARING pane to mark ready!"
#define MSG_FOCUS_DRIVERS_FIRST "Focus DRIVERS pane for driver actions!"
#define MSG_DISPATCH_OK         "Assigned ready order to driver!"
#define MSG_OP_FAILED           "Operation failed!"
#define MSG_UNKNOWN_CLIENT      "Unknown Client"
#define MSG_UNKNOWN_ADDR        "Unknown Address"
#define MSG_UNKNOWN_PROD        "Unknown Product"

#define FMT_ORDER_SENT          "Order #%d sent to kitchen!"
#define FMT_PREPARING_ORDER     "Preparing #%d!"
#define FMT_ORDER_READY         "Order #%d READY!"
#define FMT_ADDED_PRODUCT       "Added %dx %s to draft!"
#define FMT_DRIVER_SENT         "Driver #%d dispatched for delivery!"
#define FMT_ORDER_DELIVERED     "Driver #%d delivered Order #%d!"
#define FMT_DRIVER_RETURNED     "Driver #%d returned to store!"

/* --- Order State & Details Labels --- */

#define STATE_NONE            "NONE"
#define STATE_PLACED          "PLACED"
#define STATE_PREPARING       "PREPARING"
#define STATE_READY           "READY"
#define STATE_ASSIGNED        "ASSIGNED (AT STORE)"
#define STATE_DELIVERING      "OUT FOR DELIVERY"

#define LBL_DETAILS_ID        "Order ID: #%d (%d item types)"
#define LBL_DETAILS_STATE     "State:    %.*s"
#define LBL_DETAILS_CLIENT    "Client:   %.*s"
#define LBL_DETAILS_ADDRESS   "Address:  %.*s"
#define LBL_DETAILS_CONTENTS  "Contents:"

/* --- Modal Labels & Buttons --- */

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

/* --- Driver Labels --- */

#define DRV_STATUS_AVAILABLE  "AVAILABLE (At Store)"
#define DRV_STATUS_BUSY       "BUSY (Delivering)"
#define LBL_DRIVER_NAMED      "[Driver %d] %s"
#define LBL_DRIVER_UNNAMED    "[Driver %d]"
#define LBL_BAG_EMPTY         "Bag: [Empty] (%d/%d load)"
#define LBL_BAG_SUMMARY       "Bag: %d/%d load | Route: %d/%d stops"
#define LBL_BAG_ENTRY         "%d. Order #%d -> %s (%s)"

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
    PANE_DRIVERS   = 3,
    PANE_COUNT     = 4
} ActivePane;

typedef struct {
    ActivePane active_pane;
    int sel_placed;
    int sel_kitchen;
    int sel_counter;
    int sel_driver;
    int sel_driver_order;
    char toast_msg[TOAST_MSG_SIZE];
    UiColorPair toast_color;
} AppState;

typedef struct {
    Context__DRIVER id;
    bool is_busy;
    int32_t bag_load;
    int32_t route_ids[MAX_SLOTS];
    int route_count;
} DriverView;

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
        [Error__CounterIsEmpty]            = "No ready orders on counter!",
        [Error__InvalidOrderNumber]        = "Order is not in preparing list!",
        [Error__OutOfBounds]               = "Value out of bounds!",
        [Error__NoAvailableDrivers]        = "No available driver with capacity!",
        [Error__DriverIsBusy]              = "Driver is already delivering!",
        [Error__DriverNotBusy]             = "Driver is not out for delivery!",
        [Error__EmptyRoute]                = "Driver route is empty!",
        [Error__RouteNotEmpty]             = "Deliver all orders before returning!",
        [Error__InvalidDriver]             = "Invalid driver!",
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

typedef struct {
    Context__DRIVER val;
    const char *label;
} DriverOption;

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
    { 0, "Select Product..." },
    { 1, "Burger" },
    { 2, "Pizza" },
    { 3, "Hot Dog" },
    { 4, "Salad" },
    { 5, "Fries" },
    { 6, "Coca-Cola" },
};
#define NUM_PRODUCTS ((int)(sizeof(PRODUCT_OPTIONS) / sizeof(PRODUCT_OPTIONS[0])))

static const DriverOption DRIVER_OPTIONS[] = {
    { 1, "Marcus Vance" },
    { 2, "Elena Rostova" },
    { 3, "Samir Patel" },
};
#define NUM_DRIVER_LABELS ((int)(sizeof(DRIVER_OPTIONS) / sizeof(DRIVER_OPTIONS[0])))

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

static inline const char *get_driver_label(Context__DRIVER dd) {
    for (int i = 0; i < NUM_DRIVER_LABELS; i++) {
        if (DRIVER_OPTIONS[i].val == dd) return DRIVER_OPTIONS[i].label;
    }
    return NULL;
}

#endif /* UI_CONFIG_H */