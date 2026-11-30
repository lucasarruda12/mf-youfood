/* WARNING if type checker is not performed, translation could contain errors ! */

#include "Orders.h"

/* Clause SEES */
#include "Context.h"
#include "Queue_ctx.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

#define Orders__max_order_idx Context__MAX_ORDERS-1
/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static int32_t Orders__arr_id[Orders__max_order_idx+1];
static int32_t Orders__arr_what[Orders__max_order_idx+1];
static Context__ADDRESS Orders__arr_where[Orders__max_order_idx+1];
static Context__USER Orders__arr_who[Orders__max_order_idx+1];
static Context__ORDER_STATE Orders__arr_state[Orders__max_order_idx+1];
static int32_t Orders__next_id;
static int32_t Orders__active_count;
/* Clause INITIALISATION */
void Orders__INITIALISATION(void)
{
    
    {
        int32_t ii;
        
        ii = 0;
        while((ii) < (Context__MAX_ORDERS))
        {
            Orders__arr_id[ii] = 0;
            Orders__arr_what[ii] = 0;
            Orders__arr_where[ii] = Context__default_addr;
            Orders__arr_who[ii] = Context__default_user;
            Orders__arr_state[ii] = Context__PLACED;
            ii = ii+1;
        }
    }
    Orders__next_id = 1;
    Orders__active_count = 0;
}

/* Clause OPERATIONS */

void Orders__create_order(int32_t prod_qty, Context__ADDRESS aa, Context__USER uu, int32_t *oid)
{
    (*oid) = Orders__next_id;
    if((Orders__active_count) < (Context__MAX_ORDERS))
    {
        Orders__arr_id[Orders__active_count] = Orders__next_id;
        Orders__arr_what[Orders__active_count] = prod_qty;
        Orders__arr_where[Orders__active_count] = aa;
        Orders__arr_who[Orders__active_count] = uu;
        Orders__arr_state[Orders__active_count] = Context__PREPARING;
        Orders__active_count = Orders__active_count+1;
        Orders__next_id = Orders__next_id+1;
    }
}

void Orders__mark_order_ready(int32_t oid)
{
    int32_t ii;
    bool found;
    int32_t cur_id;
    
    ii = 0;
    found = false;
    while(((ii) < (Orders__active_count)) &&
    (found == false))
    {
        cur_id = Orders__arr_id[ii];
        if(cur_id == oid)
        {
            Orders__arr_state[ii] = Context__READY;
            found = true;
        }
        ii = ii+1;
    }
}

void Orders__mark_order_moving(int32_t oid)
{
    int32_t ii;
    bool found;
    int32_t cur_id;
    
    ii = 0;
    found = false;
    while(((ii) < (Orders__active_count)) &&
    (found == false))
    {
        cur_id = Orders__arr_id[ii];
        if(cur_id == oid)
        {
            Orders__arr_state[ii] = Context__MOVING;
            found = true;
        }
        ii = ii+1;
    }
}

void Orders__mark_order_delivered(int32_t oid)
{
    int32_t ii;
    bool found;
    int32_t cur_id;
    
    ii = 0;
    found = false;
    while(((ii) < (Orders__active_count)) &&
    (found == false))
    {
        cur_id = Orders__arr_id[ii];
        if(cur_id == oid)
        {
            Orders__arr_state[ii] = Context__DELIVERED;
            found = true;
        }
        ii = ii+1;
    }
}

void Orders__get_order_state(int32_t oid, Context__ORDER_STATE *st)
{
    int32_t ii;
    Context__ORDER_STATE res;
    bool found;
    int32_t cur_id;
    Context__ORDER_STATE cur_st;
    
    ii = 0;
    res = Context__PLACED;
    found = false;
    while(((ii) < (Orders__active_count)) &&
    (found == false))
    {
        cur_id = Orders__arr_id[ii];
        cur_st = Orders__arr_state[ii];
        if(cur_id == oid)
        {
            res = cur_st;
            found = true;
        }
        ii = ii+1;
    }
    (*st) = res;
}

void Orders__get_order_user(int32_t oid, Context__USER *uu)
{
    int32_t ii;
    Context__USER res;
    bool found;
    int32_t cur_id;
    Context__USER cur_uu;
    
    ii = 0;
    res = Context__default_user;
    found = false;
    while(((ii) < (Orders__active_count)) &&
    (found == false))
    {
        cur_id = Orders__arr_id[ii];
        cur_uu = Orders__arr_who[ii];
        if(cur_id == oid)
        {
            res = cur_uu;
            found = true;
        }
        ii = ii+1;
    }
    (*uu) = res;
}

void Orders__get_order_address(int32_t oid, Context__ADDRESS *aa)
{
    int32_t ii;
    Context__ADDRESS res;
    bool found;
    int32_t cur_id;
    Context__ADDRESS cur_aa;
    
    ii = 0;
    res = Context__default_addr;
    found = false;
    while(((ii) < (Orders__active_count)) &&
    (found == false))
    {
        cur_id = Orders__arr_id[ii];
        cur_aa = Orders__arr_where[ii];
        if(cur_id == oid)
        {
            res = cur_aa;
            found = true;
        }
        ii = ii+1;
    }
    (*aa) = res;
}

void Orders__order_exists(int32_t oid, bool *ex)
{
    int32_t ii;
    bool found;
    int32_t cur_id;
    
    ii = 0;
    found = false;
    while(((ii) < (Orders__active_count)) &&
    (found == false))
    {
        cur_id = Orders__arr_id[ii];
        if(cur_id == oid)
        {
            found = true;
        }
        ii = ii+1;
    }
    (*ex) = found;
}

