/* WARNING if type checker is not performed, translation could contain errors ! */

#include "Queue.h"

/* Clause SEES */
#include "Queue_ctx.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

#define Queue__max_array_size Queue_ctx__QUEUE_SIZE-1
/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static Queue_ctx__PRODUCT Queue__array[Queue__max_array_size+1];
static int32_t Queue__sze;
static int32_t Queue__pos;
/* Clause INITIALISATION */
void Queue__INITIALISATION(void)
{
    
    {
        int32_t ii;
        
        ii = 0;
        while((ii) < (Queue_ctx__QUEUE_SIZE))
        {
            Queue__array[ii] = Queue_ctx__pp0;
            ii = ii+1;
        }
    }
    Queue__sze = 0;
    Queue__pos = 0;
}

/* Clause OPERATIONS */

void Queue__push(Queue_ctx__PRODUCT ee)
{
    if((Queue__sze) < (Queue_ctx__QUEUE_SIZE))
    {
        Queue__array[(Queue__pos+Queue__sze) % Queue_ctx__QUEUE_SIZE] = ee;
        Queue__sze = Queue__sze+1;
    }
}

void Queue__pop(Queue_ctx__PRODUCT *ee)
{
    Queue_ctx__PRODUCT res;
    int32_t next_pos;
    
    if((Queue__sze) > (0))
    {
        res = Queue__array[Queue__pos];
        next_pos = (Queue__pos+1) % Queue_ctx__QUEUE_SIZE;
        Queue__pos = next_pos;
        Queue__sze = Queue__sze-1;
    }
    else
    {
        res = Queue_ctx__pp0;
    }
    (*ee) = res;
}

