/* Kitchen
 * Author: 
 * Creation date: 12/4/26
 */
MACHINE
    Kitchen

SEES
    Context,
    Error

INCLUDES
    Orders
    
VARIABLES
    placed,
    preparing,
    ready
    
INVARIANT
    placed : seq(ORDER) &
    size(placed) <= PLACED_SIZE &
    
    preparing <: ORDER &
    card(preparing) <= PREPARING_SIZE &

    ready <: ORDER &
    card(ready) <= READY_SIZE &
    
    // O que está sendo criado agora não tem estado
    (has_draft = TRUE => current_ident /: (ran(placed) \/ preparing \/ ready)) &
    
    // Não tem interseção entre os estados
    ran(placed) /\ preparing = {} &
    ran(placed) /\ ready = {} &
    preparing /\ ready = {} &
    
    // Todos os estados só contém pedidos válidos
    ran(placed) <: dom(who) &
    preparing <: dom(who) &
    ready <: dom(who)
    
INITIALISATION
    placed := <> ||
    preparing := {} ||
    ready := {}
    
    
OPERATIONS
   
ee, oid <-- place_order =
    BEGIN
        IF has_draft = FALSE THEN
            oid := 0 ||
            ee := NoDraftInProgress
        ELSIF card({pr | pr : PRODUCT & what(current_ident)(pr) > 0}) = 0 THEN
            oid := 0 ||
            ee := EmptyOrder
        ELSIF size(placed) >= PLACED_SIZE THEN
            oid := 0 ||
            ee := QueueIsFull
        ELSIF card(who) >= NUM_ORDERS THEN
            oid := 0 ||
            ee := MaxAmmountOfOrdersReached
        ELSE
            oid <-- place ||
            placed := placed <- current_ident ||
            ee := OK
        END
    END;
    
ee <-- create_order(aa, uu) =
    PRE
        aa : ADDRESS &
        uu : USER
    THEN
        IF aa = default_addr THEN
            ee := InvalidAddress
        ELSIF uu = default_user THEN
            ee := InvalidUser
        ELSIF has_draft = TRUE THEN
            ee := DraftInProgress
        ELSIF size(placed) >= PLACED_SIZE THEN
            ee := QueueIsFull
        ELSE
            create(aa, uu) ||
            ee := OK
        END
    END;

ee <-- add_product_order(pp, qtd) =
    PRE
        pp : PRODUCT &
        qtd : NAT
    THEN
        IF has_draft = FALSE THEN
            ee := NoDraftInProgress
        ELSIF pp = default_prod THEN
            ee := InvalidProduct
        ELSIF qtd > MAXINT - what(current_ident)(pp) THEN
            ee := QuantityOverflow
        ELSIF qtd = 0 THEN
            ee := InvalidProduct
        ELSE
            add_product(pp, qtd) ||
            ee := OK
        END
    END;
    
ee <-- discard_order =
    BEGIN
        IF has_draft = TRUE THEN
            discard ||
            ee := OK
        ELSE
            ee := NoDraftInProgress
        END
    END;

ee, pps, aa, uu <-- get_order_info(ii) =
    PRE
        ii : NAT
    THEN
        IF ii : dom(what) THEN
            pps, aa, uu <-- get_info(ii) ||
            ee := OK
        ELSE
            aa  := default_addr ||
            uu  := default_user ||
            pps := 0 ||
            ee := InvalidOrderNumber
        END
    END;
    
ee, qtd <-- get_order_product_qtd(oid, pp) =
    PRE
        oid : NAT &
        pp : PRODUCT
    THEN
        IF oid : dom(what) THEN
            qtd <-- get_product_qtd(oid, pp) ||
            ee := OK
        ELSE
            qtd := 0 ||
            ee := InvalidOrderNumber
        END
    END;

ok, ss <-- get_placed_size =
    BEGIN
        ss := size(placed) ||
        ok := OK
    END;

ok, ee <-- get_placed_element(ii) =
    PRE
        ii : NAT
    THEN
        IF ii > 0 & ii <= size(placed) THEN
            ee := placed(ii) ||
            ok := OK
        ELSE
            ee := 0 ||
            ok := OutOfBounds
        END
    END;

take_next_order =
    PRE
        card(preparing) < PREPARING_SIZE &
        card(placed) > 0
    THEN
        placed := tail(placed) ||
        preparing := preparing \/ {first(placed)}
    END;

mark_order_ready(oid) =
    PRE
        oid : ORDER &
        oid : preparing &
        card(ready) < READY_SIZE
    THEN
        preparing := preparing - {oid} ||
        ready := ready \/ {oid}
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

ss <-- get_preparing_size =
    BEGIN
        ss := card(preparing)
    END;

pp <-- get_preparing_element(ii) =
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

ss <-- get_ready_size =
    BEGIN
        ss := card(ready)
    END;

pp <-- get_ready_element(ii) =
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
