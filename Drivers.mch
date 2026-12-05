/* Drivers
 * Author: 
 * Creation date: 12/5/26
 */
MACHINE
    Drivers

SEES
    Context

VARIABLES
    driver_state

INVARIANT
    driver_state : (DRIVER - {default_driv}) --> DRIVER_STATE

INITIALISATION
    driver_state := (DRIVER - {default_driv}) * {AVAILABLE}

OPERATIONS

    set_busy(dd) =
        PRE
            dd : DRIVER &
            dd /= default_driv &
            driver_state(dd) = AVAILABLE
        THEN
            driver_state(dd) := BUSY
        END;

    set_available(dd) =
        PRE
            dd : DRIVER &
            dd /= default_driv &
            driver_state(dd) = BUSY
        THEN
            driver_state(dd) := AVAILABLE
        END;

    st <-- get_state(dd) =
        PRE
            dd : DRIVER &
            dd /= default_driv
        THEN
            st := driver_state(dd)
        END;

    bb <-- is_available(dd) =
        PRE
            dd : DRIVER &
            dd /= default_driv
        THEN
            IF driver_state(dd) = AVAILABLE THEN
                bb := TRUE
            ELSE
                bb := FALSE
            END
        END;

    cc <-- available_count =
        BEGIN
            cc := card(driver_state |> {AVAILABLE})
        END

END
