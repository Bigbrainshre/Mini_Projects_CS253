# Function to calculate the base raw materials needed
def calculate_raw_materials(item, quantity, recipes):

    # Dictionary to store the raw materials we need
    raw_materials = {}



    # Base case wil be if the item is not a recipe it is a raw material
    if item not in recipes:

        return {item: quantity}



    # the recursive step, breaking down the item
    components = recipes[item]

    for comp, comp_qty in components.items():

        # How much of this component we need total
        total_comp_qty = comp_qty * quantity



        # recursively calling the function to get the base materials for this component
        comp_raw_materials = calculate_raw_materials(comp, total_comp_qty, recipes)



        # Merging the results into our main dictionary
        for raw_mat, raw_qty in comp_raw_materials.items():

            if raw_mat in raw_materials:

                raw_materials[raw_mat] += raw_qty

            else:

                raw_materials[raw_mat] = raw_qty



    # Returning the final dictionary
    return raw_materials


