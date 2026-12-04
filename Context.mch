/* Context
 * Author: lucas.arruda.125
 * Creation date: 23/11/2026
 */
MACHINE
    Context    

SETS
    USER;
    ADDRESS;
    ORDER_STATE = {PLACED, PREPARING, READY, MOVING, DELIVERED};
    DRIVER_STATE = {AVAILABLE, BUSY};
    PRODUCT = {default_prod, burger, pizza, hotdog, salad, fries, soda}

ABSTRACT_CONSTANTS    
    prod_to_idx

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
    PLACED_SIZE,
    PREPARING_SIZE,
    READY_SIZE
    

PROPERTIES
    MAX_ORDERS : NAT1 &
    MAX_ORDERS < MAXINT &
    NUM_PRODUCTS : NAT1 &
    NUM_PRODUCTS = card(PRODUCT) &
    (MAX_ORDERS + 1) * NUM_PRODUCTS <= MAXINT &
    
    PLACED_SIZE : NAT1 &
    PLACED_SIZE <= MAX_ORDERS &
    PREPARING_SIZE : NAT1 &
    PREPARING_SIZE <= MAX_ORDERS &
    READY_SIZE : NAT1 &
    READY_SIZE <= MAX_ORDERS &

    MAX_STORAGE : NAT1 &
    MAX_ITEMS : NAT1 &
    DRIVERS : NAT1 &
    ROUTE_SIZE : NAT1 &
    MAX_DISTANCE : NAT &
    default_addr : ADDRESS &
    default_user : USER &
    
    prod_to_idx : PRODUCT >->> 0..6 &
    prod_to_idx = {
        default_prod |-> 0,
        burger       |-> 1,
        pizza        |-> 2,
        hotdog       |-> 3,
        salad        |-> 4,
        fries        |-> 5,
        soda         |-> 6
    }

OPERATIONS
    ii <-- get_prod_idx(pp) =
        PRE
            pp : PRODUCT
        THEN
            ii := prod_to_idx(pp)
        END

END