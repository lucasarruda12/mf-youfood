/* Top
 * Author: 
 * Creation date: 11/29/26
 */
MACHINE
    Youfood
    
SEES
    Context,
    Error
    
INCLUDES
    Kitchen, 
    Orders,
    Drivers
    
INVARIANT
    // Todos os estados só contém pedidos válidos    
    (ran(placed) \/ preparing \/ ready) <: 1 .. (current_ident - 1) &
    
    
    // As bags dos entregadores não têm drafts
    !(dd).(dd : DRIVER => ran(route(dd)) <: 1..(current_ident - 1)) &
    // As bags dos estregadores não têm nada da cozinha
!(dd).(dd : DRIVER => ran(route(dd)) /\ (ran(placed) \/ preparing \/ ready) = {})
    
OPERATIONS
    // JUNTANDO TUDO
    
    // Esse aqui ficou bem complicado e ainda nem é a versão complicada de verdade...
    ee <-- dispatch_step =
    IF ready = {} THEN
        ee := CounterIsEmpty
        
    // Se existe alguma coisa pronta e existe algum entregador com espaço
    ELSIF #(dd, oid).(
        dd : DRIVER &
        dd /= default_driv &
        oid : ready &
        driver_state(dd) = AVAILABLE &
        size(route(dd)) < ROUTE_SIZE &
        bag_load(dd) <= MAX_STORAGE - SIGMA(pr).(pr : PRODUCT | what(oid)(pr))
    ) THEN
    // Então coloque alguma coisa que esteja pronta na bag desse entregador
        ANY dd, oid WHERE
            dd : DRIVER &
            dd /= default_driv &
            oid : ready &
            driver_state(dd) = AVAILABLE &
            size(route(dd)) < ROUTE_SIZE &
            bag_load(dd) <= MAX_STORAGE - SIGMA(pr).(pr : PRODUCT | what(oid)(pr))
        THEN
            take_ready(oid) ||
            assign_order(dd, oid, where(oid), SIGMA(pr).(pr : PRODUCT | what(oid)(pr))) ||
            ee := OK
        END
    ELSE
        ee := NoAvailableDrivers
    END;
    
    ee <-- send_driver(dd) =
    PRE
        dd : DRIVER
    THEN
        IF dd = default_driv THEN
            ee := InvalidDriver
        ELSIF driver_state(dd) = BUSY THEN
            ee := DriverIsBusy
        ELSIF size(route(dd)) = 0 THEN
            ee := EmptyRoute
        ELSE
            start_delivery(dd) ||
            ee := OK
        END
    END;
    
    ee, busy, load, rsize <-- get_driver_info(dd) =
        PRE
            dd : DRIVER
        THEN
            IF dd = default_driv THEN
                ee := InvalidDriver
            ELSE
                ee := OK
            END || 
            IF driver_state(dd) = BUSY THEN
                busy := TRUE
            ELSE
                busy := FALSE 
            END ||
            load := bag_load(dd) ||
            rsize := size(route(dd))
        END;
        
    ee, oid <-- get_driver_route_element(dd, ii) =
        PRE
            dd : DRIVER &
            ii : NAT
        THEN
            IF dd = default_driv THEN
                ee := InvalidDriver ||
                oid := 0
            ELSIF ii /: dom(route(dd)) THEN
                ee := OutOfBounds ||
                oid := 0
            ELSE
                ee := OK ||
                oid := route(dd)(ii)
            END
        END;
        
    ee <-- driver_return(dd) =
        PRE
            dd : DRIVER
        THEN
            IF dd = default_driv THEN
                ee := InvalidDriver
            ELSIF driver_state(dd) /= BUSY THEN
                ee := DriverNotBusy
            ELSIF size(route(dd)) > 0 THEN
                ee := RouteNotEmpty
            ELSE
                ee := OK ||
                return(dd)
            END
        END;

ee, oid <-- driver_deliver_next(dd) =
    PRE
        dd : DRIVER
    THEN
        IF dd = default_driv THEN
            oid := 0 ||
            ee := InvalidDriver
        ELSIF driver_state(dd) = BUSY THEN
            oid := 0 ||
            ee := DriverNotBusy
        ELSE
            oid <-- deliver_next(dd) ||
            ee := OK
        END
    END;
            
    
    // DE ORDERS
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
        ELSE
            oid <-- finish_draft ||
            place(current_ident) ||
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
        ELSIF card(who) >= NUM_ORDERS THEN
            ee := MaxAmmountOfOrdersReached
        ELSE
            create_draft(aa, uu) ||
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
        ELSIF qtd = 0 THEN
            ee := InvalidProduct
        ELSIF qtd > MAXINT - what(current_ident)(pp) THEN
            ee := QuantityOverflow
        ELSIF SIGMA (pr).(pr : PRODUCT | what(current_ident)(pr)) > MAX_ITEMS - qtd THEN 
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

    
    // DE KITCHEN
    ee <-- kitchen_take_next_order =
        IF card(preparing) >= PREPARING_SIZE THEN
          ee := KitchenIsFull
        ELSIF card(placed) = 0 THEN
          ee := QueueIsEmpty
        ELSE
            take_next ||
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
                mark_ready(oid) ||
                ee := OK
            END
        END;
        
    ee, ss <-- get_kitchen_size =
        BEGIN
            ee := OK ||
            ss := card(preparing)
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

        
    // Não sei se isso é a forma mais bonita de resolver... mas funciona :P
    // Eu quero expor um método pra ui conseguir pegar cada elemento do array, mas a máquina abstrata não sabe que isso aqui é um array... então pra ela qualquer um serve.
    ee, oid <-- get_kitchen_element(ii) =
        PRE
        ii : NAT1
    THEN
        ANY res WHERE
            res : NAT &
            res : preparing \/ {0}
        THEN
            IF ii <= PREPARING_SIZE THEN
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
        ii : NAT1
    THEN
        ANY res WHERE
            res : NAT &
            res : ready \/ {0}
        THEN
            IF ii <= READY_SIZE THEN
                oid := res ||
                ee := OK
            ELSE
                oid := 0 ||
                ee := OutOfBounds
            END
        END
    END

END
