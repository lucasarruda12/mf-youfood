/* Orders
 * Author: jorgelino
 * Creation date: 26/11/2026
 */
MACHINE
    Orders

SEES
    Context

VARIABLES
    what,
    where,
    who,
    has_draft,
    current_ident

INVARIANT
    what : ORDER +-> (PRODUCT --> NAT) &
    where : ORDER +-> ADDRESS &
    who : ORDER +-> USER &
    current_ident : 1..(NUM_ORDERS + 1) &
    has_draft : BOOL &

    // Todo pedido que está em uma das listas tem que estar em todas
    dom(what) = dom(who) &
    dom(where) = dom(who) &
    
    (has_draft = FALSE => dom(who) = 1 .. (current_ident - 1)) &
    (has_draft = TRUE  => dom(who) = 1 .. current_ident) &
    
    // dummys não estão nos pedidos de verdade
    !(oid).(oid : dom(what) => what(oid)(default_prod) = 0) &
    !(oid).(oid : dom(where) => where(oid) /= default_addr) &
!(oid).(oid : dom(who) => who(oid) /= default_user) &

    // Não é possível criar um pedido vazio
    !(oid).(oid : dom(what) & oid < current_ident =>
        card({pr | pr : PRODUCT & what(oid)(pr) > 0}) > 0) &
    
    // Não é possível criar um pedido com mais de MAX_ITEMS
    !(oid).(oid : dom(what) =>
        SIGMA(pr).(pr : PRODUCT | what(oid)(pr)) <= MAX_ITEMS)
    

INITIALISATION
    what := {} ||
    where := {} ||
    who := {} ||
    has_draft := FALSE ||
    current_ident := 1

OPERATIONS

create_draft(aa, uu) =
  PRE
    aa : ADDRESS &
    uu : USER &
    aa /= default_addr &
    uu /= default_user &
    card(who) < NUM_ORDERS &
    has_draft = FALSE
  THEN
    what := what \/ {current_ident |-> (PRODUCT * {0})} ||
    where := where \/ {current_ident |-> aa} ||
    who := who \/ {current_ident |-> uu} ||
    
    has_draft := TRUE
  END;
  
add_product(pp, qtd) =
    PRE
        pp : PRODUCT &
        pp /= default_prod &
        qtd : NAT1 &
        qtd <= MAXINT - what(current_ident)(pp) &
        SIGMA(pr).(pr : PRODUCT | what(current_ident)(pr)) <= MAX_ITEMS - qtd &
        has_draft = TRUE 
    THEN
        what(current_ident) := what(current_ident) <+ {pp |-> (what(current_ident)(pp) + qtd)}
    END;
    
oid <-- finish_draft =
    PRE
        has_draft = TRUE &
        card({pr | pr : PRODUCT & what(current_ident)(pr) > 0}) > 0
    THEN
        oid := current_ident ||
        current_ident := current_ident + 1 ||
        has_draft := FALSE
    END;
    
discard =
    PRE
        has_draft = TRUE
    THEN
        what := {current_ident} <<| what ||
        where := {current_ident} <<| where ||
        who := {current_ident} <<| who ||
        has_draft := FALSE
    END;

uu <-- get_user(oid) =
  PRE
    oid : ORDER &
    oid : dom(who)
  THEN
    uu := who(oid)
  END;

aa <-- get_address(oid) =
  PRE
    oid : ORDER &
    oid : dom(where)
  THEN
    aa := where(oid)
  END;
  
bb <-- exists(oid) =
    PRE
        oid : ORDER
    THEN
        IF oid /: dom(what) THEN
            bb := FALSE
        ELSIF has_draft = TRUE & oid = current_ident THEN
            bb := FALSE
        ELSE
            bb := TRUE
        END
    END;
  
pps, aa, uu <-- get_info(oid) =
    PRE
        oid : ORDER &
        oid : dom(what)
    THEN
        aa := where(oid) ||
        uu := who(oid) ||
        pps := SIGMA(pr).(pr : PRODUCT | what(oid)(pr))
     END;
     
qtd <-- get_product_qtd(oid, pp) =
    PRE
        oid : ORDER &
        oid : dom(what) &
        pp : PRODUCT
    THEN
        qtd := what(oid)(pp)
    END;

bb <-- is_draft_nonempty =
    PRE
        has_draft = TRUE
    THEN
        IF card({pr | pr : PRODUCT & what(current_ident)(pr) > 0}) > 0 THEN
            bb := TRUE
        ELSE
            bb := FALSE
        END
    END;
    
bb <-- is_draft =
    BEGIN
        bb := has_draft
    END;

bb <-- is_orders_full =
    IF card(who) = NUM_ORDERS THEN
        bb := TRUE
    ELSE
        bb := FALSE
    END;

qtd <-- get_curr_qtd(pp) =
    PRE
        pp : PRODUCT &
        has_draft = TRUE
    THEN
        qtd := what(current_ident)(pp)
    END;
    
ss <-- get_curr_draft_sum =
    PRE
        has_draft = TRUE
    THEN
        ss := SIGMA(pr).(pr : PRODUCT | what(current_ident)(pr))
    END

END