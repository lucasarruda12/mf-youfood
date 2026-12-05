/* Drivers
 * Author: 
 * Creation date: 12/5/26
 */
MACHINE
    Drivers
    
SEES
    Context

VARIABLES
    state,
    route
    
INVARIANT
    state : DRIVER --> DRIVER_STATE &
    route : DRIVER --> seq((ORDER * ADDRESS))
    
INITIALISATION
    state := {} ||
    route := {} 

OPERATIONS
    assign(oid, aa, dd) =
        PRE
            oid : ORDER &
            aa : ADDRESS &
            dd  : DRIVER
        THEN
            route(dd) := route(dd) <- (oid, aa)
        END
    

END
