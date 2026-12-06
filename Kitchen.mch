/* Kitchen
 * Author: 
 * Creation date: 12/4/26
 */
MACHINE
    Kitchen

SEES
    Context,
    Error
    
VARIABLES
    preparing,
    placed,
    ready
    
INVARIANT
    placed : iseq(ORDER) &
    size(placed) <= PLACED_SIZE &
    
    preparing <: ORDER &
    card(preparing) <= PREPARING_SIZE &

    ready <: ORDER &
    card(ready) <= READY_SIZE &
    
    // Não tem interseção entre os estados
    ran(placed) /\ preparing = {} &
    ran(placed) /\ ready = {} &
    preparing /\ ready = {}
    
INITIALISATION
    placed := <> ||
    preparing := {} ||
    ready := {}
    
    
OPERATIONS
place(oid) = 
    PRE
        oid : ORDER &
        card(placed) < PLACED_SIZE &
        oid /: ran(placed) &
        oid /: preparing &
        oid /: ready
    THEN
        placed := placed <- oid
    END;
    
take_next =
    PRE
        card(preparing) < PREPARING_SIZE &
        card(placed) > 0
    THEN
        placed := tail(placed) ||
        preparing := preparing \/ {first(placed)}
    END;

mark_ready(oid) =
    PRE
        oid : ORDER &
        oid : preparing &
        card(ready) < READY_SIZE
    THEN
        preparing := preparing - {oid} ||
        ready := ready \/ {oid}
    END;
    
take_ready(oid) =
    PRE
        oid : ORDER &
        oid : ready
    THEN
        ready := ready - {oid}
    END;
    
bb <-- is_queue_empty =
    IF size(placed) = 0 THEN
        bb := TRUE
    ELSE
        bb := FALSE
    END;
    
bb <-- is_queue_full =
    IF size(placed) = PLACED_SIZE THEN
        bb := TRUE
    ELSE
        bb := FALSE
    END;

bb <-- is_kitchen_empty =
    IF card(preparing) = 0 THEN
        bb := TRUE
    ELSE
        bb := FALSE
    END;

bb <-- is_kitchen_full =
    IF card(preparing) = PREPARING_SIZE THEN
        bb := TRUE
    ELSE
        bb := FALSE
    END;

bb <-- is_order_in_kitchen(oid) =
    PRE
        oid : ORDER
    THEN
        IF oid : preparing THEN
            bb := TRUE
        ELSE
            bb := FALSE
        END
    END;
    
bb <-- is_counter_empty =
    IF card(ready) = 0 THEN
        bb := TRUE
    ELSE
        bb := FALSE
    END;

bb <-- is_counter_full =
    IF card(ready) = READY_SIZE THEN
        bb := TRUE
    ELSE
        bb := FALSE
    END;

bb <-- is_order_in_counter(oid) =
    PRE
        oid : ORDER
    THEN
        IF oid : ready THEN
            bb := TRUE
        ELSE
            bb := FALSE
        END
    END;

ss <-- placed_size =
    BEGIN
        ss := size(placed)
    END;
    
ss <-- placed_element(ii) =
    PRE
        ii : NAT1 &
        ii <= size(placed)
    THEN
        ss := placed(ii)
    END;

ss <-- preparing_size =
    BEGIN
        ss := card(preparing)
    END;

pp <-- preparing_element(ii) =
    PRE
        ii : NAT &
        ii < PREPARING_SIZE
    THEN
        ANY res WHERE
            res : NAT &
            res : preparing \/ {0}
        THEN
            pp := res
        END
    END;

ss <-- ready_size =
    BEGIN
        ss := card(ready)
    END;

pp <-- ready_element(ii) =
    PRE
        ii : NAT &
        ii < READY_SIZE
    THEN
        ANY res WHERE
            res : NAT &
            res : ready \/ {0}
        THEN
            pp := res
        END
    END

END
