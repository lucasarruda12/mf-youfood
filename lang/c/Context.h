#ifndef _Context_h
#define _Context_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "Queue_ctx.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* TODO : #define Context__PRODUCTS__max */
/* TODO : #define Context__ADRESS__max */
/* TODO : #define Context__USER__max */
/* TODO : #define Context__ORDER_STATE__max */
/* Clause SETS */
typedef int Context__PRODUCTS;
typedef int Context__ADRESS;
typedef int Context__USER;
typedef int Context__ORDER_STATE;

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
/* Array and record constants */

/* Clause CONCRETE_VARIABLES */

extern void Context__INITIALISATION(void);


#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _Context_h */
