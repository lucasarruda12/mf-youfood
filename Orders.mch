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
    what : NAT1 +-> (PRODUCT --> NAT) &
    where : NAT1 +-> ADDRESS &
    who : NAT1 +-> USER &
    current_ident : NAT1 &
    
    has_draft : BOOL &

    dom(what) = dom(who) &
    dom(where) = dom(who) &
    card(who) <= MAX_ORDERS &
    !(oid).(oid : dom(who) => oid < current_ident) &
    
    // dummys não estão nos pedidos de verdade
    !(oid).(oid : dom(what) => what(oid)(default_prod) = 0) &
    !(oid).(oid : dom(where) => where(oid) /= default_addr) &
!(oid).(oid : dom(who) => who(oid) /= default_user)

    // Não é possível criar um pedido vazio
    

INITIALISATION
    what := {} ||
    where := {} ||
    who := {} ||
    has_draft := FALSE ||
    current_ident := 1

OPERATIONS

create_order(aa, uu) =
  PRE
    aa : ADDRESS &
    uu : USER &
    aa /= default_addr &
    uu /= default_user &
    card(who) < MAX_ORDERS &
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
        has_draft = TRUE
    THEN
        what(current_ident) := what(current_ident) <+ {pp |-> (what(current_ident)(pp) + qtd)}
    END;
    
oid <-- place_order =
    PRE
        has_draft = TRUE &
        card({pr | pr : PRODUCT & what(current_ident)(pr) > 0}) > 0
    THEN
        oid := current_ident ||
        current_ident := current_ident + 1 ||
        has_draft := FALSE
    END;
    
discard_draft =
    PRE
        has_draft = TRUE
    THEN
        what := {current_ident} <<| what ||
        where := {current_ident} <<| where ||
        who := {current_ident} <<| who ||
        has_draft := FALSE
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
        IF oid : dom(what) THEN
            bb := TRUE
        ELSE
            bb := FALSE
        END
    END;
  
pps, aa, uu <-- get_info(oid) =
    PRE
        oid : NAT &
        oid : dom(what)
    THEN
        aa := where(oid) ||
        uu := who(oid) ||
        pps := card({pr | pr : PRODUCT & what(oid)(pr) > 0})
     END;
     
qtd <-- get_product_qtd(oid, pp) =
    PRE
        oid : NAT1 &
        oid : dom(what) &
        pp : PRODUCT
    THEN
        qtd := what(oid)(pp)
    END

END