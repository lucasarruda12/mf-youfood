/* Top
 * Author: 
 * Creation date: 11/29/26
 */
MACHINE
    Top
    
SEES
    Context,
    Error,
    Queue

OPERATIONS

ee <-- make_request(pps, aa, uu) =
    PRE
        pps : PRODUCTS &
        aa : ADDRESS &
        uu : USER
    THEN
        ee := NotImplemented
    END;
    
ee <-- ready_order(ii) =
    PRE
        ii : NAT
    THEN
        ee := NotImplemented
    END;

ee <-- assign_order(ii, dd) =
    PRE
        ii : NAT &
        dd : NAT
    THEN
        ee := NotImplemented
    END;

ee <-- send_driver(dd) =
    PRE
        dd : NAT
    THEN
        ee := NotImplemented
    END;

ee <-- deliver_order(ii, dd) =
    PRE
        ii : NAT &
        dd : NAT
    THEN
        ee := NotImplemented
    END;

ee <-- driver_return(dd) =
    PRE
        dd : NAT
    THEN
        ee := NotImplemented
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
           ii < size(contents)
        THEN
            ee <-- get_element(ii) ||
            ok := OK
        ELSE
            ee := 0 ||
            ok := OutOfBounds
        END
    END
END