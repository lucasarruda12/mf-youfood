/* Top
 * Author: 
 * Creation date: 11/29/26
 */
 
MACHINE
    Top
    
SEES
    Context,
    Error
    
INCLUDES
    Orders

OPERATIONS

ee, ii <-- make_request(pps, aa, uu) =
    PRE
        pps : NAT &
        aa : ADDRESS &
        uu : USER
    THEN
        IF card(order_state) < MAX_ORDERS
        THEN
            ii <-- create_order(pps, aa, uu) ||
            ee := OK
        ELSE
            ii := 0 ||
            ee := QueueIsFull
        END
    END;

ee, pps, aa, uu, ss <-- get_order_info(ii) =
    PRE
        ii : NAT
    THEN
        IF ii : dom(order_state) THEN
            pps, aa, uu, ss <-- get_info(ii) ||
            ee := OK
        ELSE
            aa  := default_addr||
            uu  := default_user ||
            pps := 0 ||
            ss  := READY ||
            ee := InvalidOrderNumber
        END
     END;
            
        
    
ok, ss <-- get_queue_size =
    BEGIN
        ss <-- get_size ||
        ok := OK
    END;

ok, ee <-- get_queue_element(ii) =
    PRE
        ii : NAT
    THEN
        IF ii > 0 &
           ii <= size(contents)
        THEN
            ee <-- get_element(ii) ||
            ok := OK
        ELSE
            ee := 0 ||
            ok := OutOfBounds
        END
    END
END