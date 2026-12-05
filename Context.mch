/* Context
 * Author: lucas.arruda.125
 * Creation date: 23/11/2026
 */
MACHINE
    Context    

SETS
    ORDER_STATE = {PLACED, PREPARING, READY, MOVING, DELIVERED};
    DRIVER_STATE = {AVAILABLE, BUSY}

CONSTANTS
    MAX_STORAGE,
    MAX_ITEMS,
    ROUTE_SIZE,
    MAX_DISTANCE,
    PLACED_SIZE,
    PREPARING_SIZE,
    READY_SIZE,
    
    NUM_ADDRESSES,
    NUM_USERS,
    NUM_ORDERS,
    NUM_DRIVERS,
    NUM_PRODUCTS,
    
    ORDER,
    ADDRESS,
    USER,
    PRODUCT,
    DRIVER,
    
    default_addr,
    default_user,
    default_prod,
    default_driv,
    default_order
    

PROPERTIES    
    NUM_ORDERS : NAT1 &
    NUM_PRODUCTS : NAT1 &
    NUM_ADDRESSES : NAT1 &
    NUM_USERS : NAT1 &
    NUM_DRIVERS : NAT1 &
    
    PLACED_SIZE : NAT1 &
    PLACED_SIZE <= NUM_ORDERS &
    PREPARING_SIZE : NAT1 &
    PREPARING_SIZE <= NUM_ORDERS &
    READY_SIZE : NAT1 &
    READY_SIZE <= NUM_ORDERS &

    MAX_STORAGE : NAT1 &
    MAX_ITEMS : NAT1 &
    NUM_DRIVERS : NAT1 &
    NUM_PRODUCTS : NAT1 &
    ROUTE_SIZE : NAT1 &
    MAX_DISTANCE : NAT &
        
    ORDER = 0..NUM_ORDERS &
    ADDRESS = 0..NUM_ADDRESSES &
    USER = 0..NUM_USERS &
    PRODUCT = 0..NUM_PRODUCTS &
    DRIVER = 0..NUM_DRIVERS &
    
    default_addr = 0 &
    default_user = 0 &
    default_prod = 0 &
    default_driv = 0 &
    default_order = 0

END