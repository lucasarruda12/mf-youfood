/* Top
 * Author: 
 * Creation date: 11/29/26
 */
MACHINE
    Top

SEES
    Context ,
    Error

OPERATIONS

ee <-- make_request ( pps , aa , uu ) =
    PRE
        pps : PRODUCTS &
        aa : ADRESS &
        uu : USER
    THEN
        ee := NotImplemented
    END ;

ee <-- ready_order ( ii ) =
    PRE
        ii : NAT
    THEN
        ee := NotImplemented
    END ;

ee <-- assign_order ( ii , dd ) =
    PRE
        ii : NAT &
        dd : NAT
    THEN
        ee := NotImplemented
    END ;

ee <-- send_driver ( dd ) =
    PRE
        dd : NAT
    THEN
        ee := NotImplemented
    END ;

ee <-- deliver_order ( ii , dd ) =
    PRE
        ii : NAT &
        dd : NAT
    THEN
        ee := NotImplemented
    END ;

ee <-- driver_return ( dd ) =
    PRE
        dd : NAT
    THEN
        ee := NotImplemented
    END

END
