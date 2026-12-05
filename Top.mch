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
    Kitchen

PROMOTES
    // De Kitchen
    create_order,
    place_order,
    add_product_order,
    discard_order,
    get_order_info,
    get_order_product_qtd,
    get_placed_size,
    get_placed_element
    
OPERATIONS
    ee <-- kitchen_take_next_order =
        IF card(preparing) >= PREPARING_SIZE THEN
          ee := KitchenIsFull
        ELSIF card(placed) = 0 THEN
          ee := QueueIsEmpty
        ELSE
            take_next_order ||
            ee := OK
        END;
    
    ee <-- kitchen_ready_order(oid) =
        PRE
            oid : NAT
        THEN
            IF card(ready) >= READY_SIZE THEN 
                ee := CounterIsFull
            ELSIF oid /: preparing THEN
                ee := InvalidOrderNumber
            ELSE
                mark_order_ready(oid) ||
                ee := OK
            END
        END;
        
    ee, ss <-- get_kitchen_size =
        BEGIN
            ee := OK ||
            ss := card(preparing)
        END;
        
    // Não sei se isso é a forma mais bonita de resolver... mas funciona :P
    // Eu quero expor um método pra ui conseguir pegar cada elemento do array, mas a máquina abstrata não sabe que isso aqui é um array... então pra ela qualquer um serve.
    ee, oid <-- get_kitchen_element(ii) =
        PRE
        ii : NAT
    THEN
        ANY res WHERE
            res : NAT &
            res : preparing \/ {0}
        THEN
            IF ii > 0 & ii <= PREPARING_SIZE THEN
                oid := res ||
                ee := OK
            ELSE
                oid := 0 ||
                ee := OutOfBounds
            END
        END
    END;
    
    ee, ss <-- get_counter_size =
        BEGIN
            ee := OK ||
            ss := card(ready)
        END;
        
        
   ee, oid <-- get_counter_element(ii) =
    PRE
        ii : NAT
    THEN
        ANY res WHERE
            res : NAT &
            res : ready \/ {0}
        THEN
            IF ii > 0 & ii <= READY_SIZE THEN
                oid := res ||
                ee := OK
            ELSE
                oid := 0 ||
                ee := OutOfBounds
            END
        END
    END

END