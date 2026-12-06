MACHINE
    Drivers

SEES
    Context

VARIABLES
    driver_state,
    route,
    bag_load,
    last_addr

INVARIANT
    driver_state : DRIVER --> DRIVER_STATE &
    route        : DRIVER --> iseq(ORDER) &
    bag_load     : DRIVER --> 0..MAX_STORAGE &
    last_addr    : DRIVER --> ADDRESS &

    !(dd).(dd : DRIVER =>
        size(route(dd)) <= ROUTE_SIZE) &
    
    !(dd).(dd : DRIVER =>
        (driver_state(dd) = BUSY => size(route(dd)) > 0)) &

    !(d1, d2).(
        d1 : DRIVER &
        d2 : DRIVER &
        d1 /= d2 =>
            ran(route(d1)) /\ ran(route(d2)) = {}
    )

INITIALISATION
    driver_state := DRIVER * {AVAILABLE} ||
    route        := DRIVER * {<>} ||
    bag_load     := DRIVER * {0} ||
    last_addr    := DRIVER * {default_addr}

OPERATIONS

    assign_order(dd, oid, aa, qtd) =
        PRE
            dd  : DRIVER  &
            oid : ORDER   &
            aa  : ADDRESS &
            qtd : NAT1 &
            driver_state(dd) = AVAILABLE &
            size(route(dd)) < ROUTE_SIZE &
            bag_load(dd) <= MAX_STORAGE - qtd &
            !(d2).(d2 : DRIVER => oid /: ran(route(d2)))
        THEN
            route(dd)     := route(dd) <- oid ||
            bag_load(dd)  := bag_load(dd) + qtd ||
            last_addr(dd) := aa
        END;

    start_delivery(dd) =
        PRE
            dd : DRIVER &
            driver_state(dd) = AVAILABLE &
            size(route(dd)) > 0
        THEN
            driver_state(dd) := BUSY
        END;

    oid <-- deliver_next(dd) =
        PRE
            dd : DRIVER &
            driver_state(dd) = BUSY
        THEN
            oid := first(route(dd)) ||
            route(dd) := tail(route(dd)) ||
            IF size(route(dd)) = 1 THEN
                driver_state(dd) := AVAILABLE ||
                bag_load(dd)     := 0 ||
                last_addr(dd)    := default_addr
            END
        END;

    clear_route(dd) =
        PRE
            dd : DRIVER &
            driver_state(dd) = AVAILABLE
        THEN
            route(dd)     := <> ||
            bag_load(dd)  := 0 ||
            last_addr(dd) := default_addr
        END;

    bb <-- is_driver_available(dd) =
        PRE
            dd : DRIVER
        THEN
            IF driver_state(dd) = AVAILABLE THEN
                bb := TRUE
            ELSE
                bb := FALSE
            END
        END;
        
    bb <-- is_driver_busy(dd) =
        PRE
            dd : DRIVER
        THEN
            IF driver_state(dd) = BUSY THEN
                bb := TRUE
            ELSE
                bb := FALSE
            END
        END;
        
    oid <-- get_route_element(dd, ii) =
        PRE
            dd : DRIVER &
            ii : NAT &
            ii : dom(route(dd))
            
        THEN
            oid := route(dd)(ii)
        END;
            
        
    ss <-- get_route_size(dd) =
        PRE
            dd : DRIVER
        THEN
            ss := size(route(dd))
        END;
        
   ss <-- get_bag_load(dd) =
        PRE
            dd : DRIVER
        THEN
            ss := bag_load(dd)
        END;
        
    return(dd) =
        PRE
            dd : DRIVER &
            driver_state(dd) = BUSY &
            size(route(dd)) = 0
        THEN
            driver_state(dd) := AVAILABLE ||
            route(dd)     := <> ||
            bag_load(dd)  := 0 ||
            last_addr(dd) := default_addr
        END
            
END