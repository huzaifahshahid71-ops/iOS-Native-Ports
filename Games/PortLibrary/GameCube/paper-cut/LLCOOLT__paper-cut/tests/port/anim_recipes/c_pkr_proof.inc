/* Made by tools/port/anim_recipe.py cinc from tests/port/anim_recipes/c_pkr_proof.json: don't edit. Our numbers only (docs/LUIGI_ANIMS.md,
 * "New animations from a recipe"): the animations are made from the player's disc at startup. */

static const PortRecipePoint kPkrProofRecipePoints[] = {
    {0.0, 0.0, 0},
    {3.0, 1.5, 0},
    {6.0, 2.5, 0},
    {0.0, 0.9, 0},
    {3.0, 1.12, 0},
    {6.0, 1.04, 0},
    {0.0, 1.08, 0},
    {3.0, 0.94, 0},
    {6.0, 0.98, 0},
    {0.0, 0.0, 0},
    {2.0, -14.0, 0},
    {6.0, -9.0, 0},
    {0.0, 0.0, 0},
    {2.0, 1.2, 0},
    {6.0, 1.0, 0},
};
static const PortRecipeTrack kPkrProofRecipeTracks[] = {
    {"locator5", 1, 0, 3},
    {"locator5", 4, 3, 3},
    {"locator5", 3, 6, 3},
    {"locator5", 8, 9, 3},
    {"locator5", 0, 12, 3},
};
static const PortRecipeAnim kPkrProofRecipeAnims[] = {
    {"M_W_1", "PKR_W_1", 0, 0.0, 0.0, 1, 40.0, 1, 1, 0, 0, 0},
    {"M_R_1", "PKR_R_1", 0, 0.0, 0.0, 1, 20.0, 1, 1, 0, 0, 0},
    {"M_J_1A", "PKR_J_1A", 1, 0.0, 10.0, 1, 6.0, 1, 0, 0, 0, 3},
    {"M_J_1C", "PKR_J_1B", 0, 0.0, 0.0, 1, 8.0, 1, 1, 0, 3, 0},
    {"M_D_1", "PKR_D_3", 1, 0.0, 7.0, 1, 6.0, 1, 0, 0, 3, 2},
};
static const PortRecipe kPkrProofRecipe = {"c_pkr", kPkrProofRecipeAnims, 5, kPkrProofRecipeTracks, kPkrProofRecipePoints};
