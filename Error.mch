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
        CounterIsEmpty,
        InvalidOrderNumber,
        InvalidAddress,
        InvalidUser,
        InvalidProduct,
        DraftInProgress,
        MaxAmmountOfOrdersReached,
        NoDraftInProgress,
        EmptyOrder,
        QuantityOverflow,
        NoAvailableDrivers,
        DriverIsBusy,
        EmptyRoute
    }
    
OPERATIONS
    cc <-- test(pp) =
        PRE pp : PRODUCT THEN
           cc :: PRODUCT
        END
END