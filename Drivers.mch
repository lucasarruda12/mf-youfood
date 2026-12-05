/* Drivers
 * Author: 
 * Creation date: 12/5/26
 */
MACHINE
    Drivers
    
SEES
    Orders,
    Context

VARIABLES
    driver_state,
    driver_route
    
INVARIANT
    driver_state : DRIVER --> DRIVER_STATE &
    driver_route : DRIVER --> iseq(ORDERS)
    
INITIALISATION

OPERATIONS
    

END
