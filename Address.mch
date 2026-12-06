/* Address
 * Author: 
 * Creation date: 12/6/26
 */
MACHINE
    Address

SEES
    Context

ABSTRACT_CONSTANTS
    addr_zone,
    zone_dist,
    addr_dist

CONSTANTS
    ZONE
    
PROPERTIES
    ZONE = 0..NUM_ZONES &
    addr_zone : ADDRESS --> ZONE &
    addr_zone(default_addr) = 0 &
    
    zone_dist : (ZONE * ZONE) --> NAT &
    !(zz).(zz : ZONE => zone_dist(zz, zz) = 0) &
    
    addr_dist : (ADDRESS * ADDRESS) --> NAT &
    !(a1, a2).(a1 : ADDRESS & a2 : ADDRESS =>
        (a1 = a2 => addr_dist(a1, a2) = 0))
     &
     !(a1, a2).(a1 : ADDRESS & a2 : ADDRESS =>
        (a1 /= a2 & addr_zone(a1) = addr_zone(a2) => addr_dist(a1, a2) = 1))
     &
     !(a1, a2).(a1 : ADDRESS & a2 : ADDRESS =>
        (addr_zone(a1) /= addr_zone(a2) => addr_dist(a1, a2) = zone_dist(addr_zone(a1), addr_zone(a2)))
    )
    
OPERATIONS
    
    zz <-- get_zone(aa) =
        PRE
            aa : ADDRESS
        THEN
            zz := addr_zone(aa)
        END;
        
    dd <-- get_distance(a1, a2) =
        PRE
            a1 : ADDRESS &
            a2 : ADDRESS
        THEN
            dd := addr_dist(a1, a2)
        END

END
