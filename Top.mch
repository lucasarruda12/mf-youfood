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
    
ee, ii <-- make_request(aa, uu) =
    PRE
        aa : ADDRESS &
        uu : USER
    THEN
        IF aa = default_addr or uu = default_user THEN
            ii := 0 ||
            ee := InvalidOrderNumber
        ELSIF card(order_state) < MAX_ORDERS THEN
            ii <-- create_order(aa, uu) ||
            ee := OK
        ELSE
            ii := 0 ||
            ee := QueueIsFull
        END
    END;

ee <-- add_order_product(oid, pp, qtd) =
    PRE
        oid : NAT &
        pp : PRODUCT &
        qtd : NAT
    THEN
        IF oid /: dom(order_state) THEN
            ee := InvalidOrderNumber
        ELSIF pp = default_prod or qtd = 0 or order_state(oid) /= PLACED THEN
            ee := OutOfBounds
        ELSE
            add_product(oid, pp, qtd) ||
            ee := OK
        END
    END;

ee <-- confirm_order(oid) =
    PRE
        oid : NAT
    THEN
        IF oid /: dom(order_state) THEN
            ee := InvalidOrderNumber
        ELSIF order_state(oid) /= PLACED or
              card({pr | pr : PRODUCT & what(oid)(pr) > 0}) = 0 THEN
            ee := OutOfBounds
        ELSIF size(contents) >= MAX_ORDERS THEN
            ee := QueueIsFull
        ELSE
            mark_order_preparing(oid) ||
            ee := OK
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
            aa  := default_addr ||
            uu  := default_user ||
            pps := 0 ||
            ss  := READY ||
            ee := InvalidOrderNumber
        END
    END;

ee, qtd <-- get_order_product_qtd(oid, pp) =
    PRE
        oid : NAT &
        pp : PRODUCT
    THEN
        IF oid : dom(order_state) THEN
            qtd <-- get_product_qtd(oid, pp) ||
            ee := OK
        ELSE
            qtd := 0 ||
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