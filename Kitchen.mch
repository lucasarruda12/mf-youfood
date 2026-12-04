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
    placed : seq(NAT) &
    size(placed) <= PLACED_SIZE &
    
    preparing <: NAT1 &
    card(preparing) <= PREPARING_SIZE &

    ready <: NAT1 &
    card(ready) <= READY_SIZE &
    
    
    // Tudo que está na fila tem dono
    ran(placed) <: dom(who) &
    
    // O que está sendo criado agora não tem dono
    (has_draft = TRUE => current_ident /: ran(placed))
    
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
        ELSIF card(who) >= MAX_ORDERS THEN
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
        ELSIF card(who) >= MAX_ORDERS THEN
            ee := MaxAmmountOfOrdersReached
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
    END

END
