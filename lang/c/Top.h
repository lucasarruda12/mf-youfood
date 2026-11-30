#ifndef _Top_h
#define _Top_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "Context.h"
#include "Error.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
/* Array and record constants */

/* Clause CONCRETE_VARIABLES */

extern void Top__INITIALISATION(void);

/* Clause OPERATIONS */

extern void Top__make_request(Context__PRODUCTS pps, Context__ADRESS aa, Context__USER uu, Error__ERROR *ee);
extern void Top__ready_order(int32_t ii, Error__ERROR *ee);
extern void Top__assign_order(int32_t ii, int32_t dd, Error__ERROR *ee);
extern void Top__send_driver(int32_t dd, Error__ERROR *ee);
extern void Top__deliver_order(int32_t ii, int32_t dd, Error__ERROR *ee);
extern void Top__driver_return(int32_t dd, Error__ERROR *ee);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _Top_h */
