/* Top
 * Author: 
 * Creation date: 11/29/26
 */
 
MACHINE
    Top
    
SEES
    Context,
    Error
    
INCLUDES
    Youfood
    
PROMOTES
    place_order,
    create_order,
    add_product_order,
    discard_order,
    get_order_info,
    get_order_product_qtd,
    kitchen_take_next_order,
    kitchen_ready_order,
    dispatch_step,
    send_driver,
    get_kitchen_size,
    get_kitchen_element,
    get_placed_size,
    get_placed_element,
    get_counter_size,
    get_counter_element,
    get_driver_route_element,
    driver_deliver_next,
    driver_return,
    get_driver_info

END