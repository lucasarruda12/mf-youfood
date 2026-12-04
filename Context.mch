/* Context
 * Author: lucas.arruda.125
 * Creation date: 23/11/2026
 */
MACHINE
    Context    

SETS
    PRODUCTS;
    USER;
    ADDRESS;
    ORDER_STATE = {PLACED, PREPARING, READY, MOVING, DELIVERED};
    DRIVER_STATE = {AVAILABLE, BUSY};
    PRODUCT = {default_prod, burger, pizza, hotdog, salad, fries, soda}

CONSTANTS
    MAX_ORDERS,
    MAX_STORAGE,
    MAX_ITEMS,
    DRIVERS,
    ROUTE_SIZE,
    MAX_DISTANCE,
    default_addr,
    default_user,
    NUM_PRODUCTS,
    prod_to_idx,
    PLACED_SIZE,
    PREPARING_SIZE,
    READY_SIZE
    

PROPERTIES
    MAX_ORDERS : NAT1 &
    MAX_STORAGE : NAT1 &
    MAX_ITEMS : NAT1 &
    DRIVERS : NAT1 &
    ROUTE_SIZE : NAT1 &
    MAX_DISTANCE : NAT &
    default_addr : ADDRESS &
    default_user : USER &
    NUM_PRODUCTS : NAT &
    NUM_PRODUCTS = card(PRODUCTS) &
    prod_to_idx : PRODUCT --> NAT &
    PLACED_SIZE : NAT1 &
    PREPARING_SIZE : NAT1 &
    READY_SIZE : NAT1

END