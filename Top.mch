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
    Kitchen

PROMOTES
    // De Kitchen
    create_order,
    place_order,
    add_product_order,
    discard_order,
    get_order_info,
    get_order_product_qtd,
    get_placed_size,
    get_placed_element
    
END