/* Error
 * Author: 
 * Creation date: 11/29/26
 */
MACHINE
    Error

SEES
    Context

SETS
    ERROR = {
        NotImplemented,
        OK,
        OutOfBounds,
        QueueIsFull,
    QueueIsEmpty,
        KitchenIsFull,
        CounterIsFull,
        InvalidOrderNumber,
        InvalidAddress,
        InvalidUser,
        InvalidProduct,
        DraftInProgress,
        MaxAmmountOfOrdersReached,
        NoDraftInProgress,
        EmptyOrder,
        QuantityOverflow        
    }
    
OPERATIONS
    cc <-- test(pp) =
        PRE pp : PRODUCT THEN
           cc :: PRODUCT
        END
END