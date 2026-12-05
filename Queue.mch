/* Queue
 * Author: lucas.arruda.125
 * Creation date: 23/11/2026
 */
MACHINE
    Queue

SEES
    Context

VARIABLES         
    contents

INVARIANT         
    contents : seq(NAT) & 
    size(contents) <= PLACED_SIZE

INITIALISATION    
    contents := <>

OPERATIONS

push(ee) =
  PRE ee : NAT & size(contents) < PLACED_SIZE
  THEN contents := contents <- ee
  END;

ee <-- pop =
  PRE size(contents) > 0
  THEN ee := first(contents) || contents := tail(contents)
  END;
  
ss <-- get_size =
    BEGIN
        ss := size(contents)
    END;

ee <-- get_element(ii) =
    PRE
        ii : NAT1 &
        ii <= size(contents)
    THEN
        ee := contents(ii)
    END;

bb <-- is_queue_full =
    BEGIN
        IF size(contents) = PLACED_SIZE THEN
            bb := TRUE
        ELSE
            bb := FALSE
        END
    END;
    
bb <-- is_queue_empty =
    BEGIN
        IF size(contents) = 0 THEN
            bb := TRUE
        ELSE
            bb := FALSE
        END
    END
        

END
