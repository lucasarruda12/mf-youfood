# Organizar o tipo PRODUCTS

Critical Runtime & Architecture Bugs

    Kitchen_i.imp: Duplicate IMPORTS Orders violates B architecture
       
    Kitchen_i.imp+ 1

        Both Kitchen_i and Top_i import Orders, which Atelier B forbids (a machine can only be imported once in an implementation tree). Kitchen_i no longer uses Orders after the refactor anyway.

        Fix: Remove Orders from Kitchen_i's IMPORTS.

    Orders_i.imp: Off-by-one in discard leaks the last product
       
    Orders_i.imp

        PRODUCT is 0..NUM_PRODUCTS, so WHILE pp < NUM_PRODUCTS skips pp = NUM_PRODUCTS. Discarding a draft that contained product NUM_PRODUCTS leaves its old quantity in arr_what(curr_id, NUM_PRODUCTS) while arr_what_sum(curr_id) resets to 0, corrupting the next draft.

        Fix: Loop WHILE pp <= NUM_PRODUCTS (with pp : 0..(NUM_PRODUCTS + 1) and variant NUM_PRODUCTS + 1 - pp).

    Top_i.imp: add_product_order subtracts curr_qtd instead of curr_sum
       
    Top_i.imp

        It reads curr_sum <-- get_curr_draft_sum and then ignores it, computing max_add := MAX_ITEMS - curr_qtd. That lets a single order exceed MAX_ITEMS across multiple distinct products.

        Fix: Change it to max_add := MAX_ITEMS - curr_sum and drop the unused curr_qtd.

    Kitchen_i.imp: is_order_in_kitchen(0) and is_order_in_counter(0) return TRUE
       
    Kitchen_i.imp

        Empty slots store 0, so passing oid = 0 matches val = oid whenever the kitchen or counter isn't completely full, contradicting preparing = ran(arr_preparing) - {0}.

        Fix: Guard the loop with IF oid /= 0 THEN ... END (or require val /= 0 & val = oid).

Refinement & Precondition Mismatches (Top_i vs Top)

    Top_i.imp: 1-based vs 0-based mismatch on get_kitchen_element and get_counter_element
       
    Top.mch+ 1

        Top.mch specifies 0 .. SIZE - 1, whereas Top_i.imp rejects 0 and accepts 1 .. SIZE. Pick one convention and update the other file to match.

    Top_i.imp: Swapped error priority in kitchen_take_next_order
       
    Top.mch+ 1

        Top.mch checks KitchenIsFull before QueueIsEmpty, while Top_i.imp checks QueueIsEmpty first. When the kitchen is full and the queue is empty, they return different error codes.

    Top_i.imp: Unchecked NAT arguments passed to ORDER operations
       
    Kitchen.mch+ 3

        get_order_info, get_order_product_qtd, and kitchen_ready_order accept any NAT, but Orders.exists and Kitchen.is_order_in_kitchen require ORDER (0..NUM_ORDERS).

        Fix: Guard with <= NUM_ORDERS (e.g., ELSIF oid = 0 or oid > NUM_ORDERS in kitchen_ready_order, and IF ii <= NUM_ORDERS before calling exists).

    Top_i.imp: Draft visibility mismatch in get_order_info and get_order_product_qtd
       
    Top.mch+ 1

        Top.mch checks ii : dom(what) (which includes an active draft), while Top_i.imp calls exists(ii) (which excludes drafts). Changing Top.mch to ii : 1 .. (current_ident - 1) aligns both.

    Top_i.imp: Error priority mismatch in add_product_order
       
    Top.mch+ 1

        Top_i.imp checks qtd = 0 before QuantityOverflow, while Top.mch checks overflow before qtd = 0. Align the order so both return the same error on a full draft with qtd = 0.

Proof, Invariant & B0 Issues

    Queue_i.imp: Missing gluing invariant
       
    Queue_i.imp

        INVARIANT only types array, sze, and pos without linking them to contents, so none of the operations can be proved against Queue.mch.

        Fix: Add sze = size(contents) & !(ii).(ii : 1..sze => contents(ii) = array((pos + ii - 1) mod PLACED_SIZE)).

    Kitchen_i.imp: Missing non-zero uniqueness invariant & INITIALISATION loop typing
       
    Kitchen.mch+ 1

        Without stating that non-zero entries in arr_preparing and arr_ready have no duplicates (e.g. arr_preparing |> (NAT - {0}) : 0..max_preparing_size >+> NAT1) and excluding 0 from Kitchen.mch's sets, take_next cannot prove a 0 slot exists and mark_ready cannot prove oid is removed from ran(arr_preparing).

        In INITIALISATION, Atelier B forgets the type of any array modified inside a WHILE loop unless repeated in the loop invariant—either use arr_preparing := (0..max_preparing_size) * {0} directly (like Orders_i) or include arr_preparing : 0..max_preparing_size --> NAT in the loop invariant (same for arr_ready).

    Orders_i.imp: discard loop invariant & create_draft zero-slot PO
       
    Orders_i.imp

        In discard, the loop invariant types arr_what over ORDER * PRODUCT instead of (0..max_order_idx) * (0..NUM_PRODUCTS), and arr_what = arr_what <+ (...) loses the fact that other orders (idx /= curr_id) were not modified. Preserve other rows with !(idx, pr).(idx : 0..max_order_idx & idx /= curr_id & pr : PRODUCT => arr_what(idx, pr) = arr_what$0(idx, pr)).

        Add to Orders_i's main INVARIANT that unused slots (idx + 1 /: dom(what)) are zeroed in arr_what and arr_what_sum; otherwise create_draft cannot prove the gluing invariant for the new draft.

    Context_i.imp: Set-valued constants in VALUES
       
    Context_i.imp

        Atelier B's B0 checker generally rejects valuing CONSTANTS as intervals (ORDER = 0..NUM_ORDERS, etc.) in VALUES—only deferred SETS take interval values there, while set-valued constants should be ABSTRACT_CONSTANTS and omitted from VALUES. Double-check whether your B0 check / b2c accepts these as-is.
