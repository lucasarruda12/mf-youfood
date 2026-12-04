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
        END

END