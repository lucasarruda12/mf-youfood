/* Orders
 * Author: jorgelino
 * Creation date: 26/11/2026
 */
MACHINE
    Orders

SEES
    Context,
    Queue_ctx
    
INCLUDES
    Queue

VARIABLES
    what,
    where,
    who,
    order_state,
    current_ident

INVARIANT
    what : NAT1 +-> (PRODUCT --> NAT) &
    where : NAT1 +-> ADDRESS &
    who : NAT1 +-> USER &
    order_state : NAT1 +-> ORDER_STATE &
    current_ident : NAT1 &

    dom(what) = dom(order_state) &
    dom(where) = dom(order_state) &
    dom(who) = dom(order_state) &
    card(order_state) <= MAX_ORDERS &
    !(oid).(oid : dom(order_state) => oid < current_ident) &
    
    // dummys não estão nos pedidos de verdade
    !(oid).(oid : dom(what) => what(oid)(default_prod) = 0) &
    !(oid).(oid : dom(where) => where(oid) /= default_addr) &
!(oid).(oid : dom(who) => who(oid) /= default_user) &
    
    // Nenhum pedido que está sendo preparado é vazio
    !(oid).(oid : dom(order_state) & order_state(oid) /= PLACED =>
    card({pp | pp : PRODUCT & what(oid)(pp) > 0}) > 0)

PROMOTES
    get_size, get_element

INITIALISATION
    what := {} ||
    where := {} ||
    who := {} ||
    order_state := {} ||
    current_ident := 1

OPERATIONS

oid <-- create_order(aa, uu) =
  PRE
    aa : ADDRESS &
    aa /= default_addr &
    uu : USER &
    uu /= default_user &
    card(order_state) < MAX_ORDERS
  THEN
    oid := current_ident ||
    what := what \/ {current_ident |-> (PRODUCT * {0})} ||
    where := where \/ {current_ident |-> aa} ||
    who := who \/ {current_ident |-> uu} ||
    order_state := order_state \/ {current_ident |-> PLACED} ||
    current_ident := current_ident + 1
  END;
  
add_product(oid, pp, qtd) =
    PRE
        pp : PRODUCT &
        pp /= default_prod &
        oid : NAT1 &
        oid : dom(what) &
        order_state(oid) = PLACED &
        qtd : NAT1
    THEN
        what(oid) := what(oid) <+ {pp |-> (what(oid)(pp) + qtd)}
    END;
    
mark_order_preparing(oid) =
    PRE
        oid : NAT1 &
        oid : dom(order_state) &
        order_state(oid) = PLACED &
        card({pr | pr : PRODUCT & what(oid)(pr) > 0}) > 0 &
        size(contents) < QUEUE_SIZE
    THEN
        order_state(oid) := PREPARING ||
        push(oid)
    END;
    
mark_order_ready(oid) =
  PRE
    oid : NAT1 &
    oid : dom(order_state) &
    order_state(oid) = PREPARING
  THEN
    order_state(oid) := READY
  END;

mark_order_moving(oid) =
  PRE
    oid : NAT1 &
    oid : dom(order_state) &
    order_state(oid) = READY
  THEN
    order_state(oid) := MOVING
  END;

mark_order_delivered(oid) =
  PRE
    oid : NAT1 &
    oid : dom(order_state) &
    order_state(oid) = MOVING
  THEN
    order_state(oid) := DELIVERED
  END;

st <-- get_order_state(oid) =
  PRE
    oid : NAT1 &
    oid : dom(order_state)
  THEN
    st := order_state(oid)
  END;

uu <-- get_order_user(oid) =
  PRE
    oid : NAT1 &
    oid : dom(who)
  THEN
    uu := who(oid)
  END;

aa <-- get_order_address(oid) =
  PRE
    oid : NAT1 &
    oid : dom(where)
  THEN
    aa := where(oid)
  END;
  
bb <-- order_exists(oid) =
    PRE
        oid : NAT1
    THEN
        IF oid : dom(order_state) THEN
            bb := TRUE
        ELSE
            bb := FALSE
        END
    END;
  
pps, aa, uu, ss <-- get_info(oid) =
    PRE
        oid : NAT &
        oid : dom(order_state)
    THEN
        aa := where(oid) ||
        uu := who(oid) ||
        pps := card({pr | pr : PRODUCT & what(oid)(pr) > 0}) ||
        ss := order_state(oid)
     END;
     
qtd <-- get_product_qtd(oid, pp) =
    PRE
        oid : NAT1 &
        oid : dom(what) &
        pp : PRODUCT
    THEN
        qtd := what(oid)(pp)
    END;
    
ff <-- is_full =
    BEGIN
        IF size(contents) < MAX_ORDERS THEN
            ff := FALSE
        ELSE
            ff := TRUE
        END
    END

END