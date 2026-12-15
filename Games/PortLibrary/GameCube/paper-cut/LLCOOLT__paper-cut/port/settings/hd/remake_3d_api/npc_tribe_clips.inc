// The remake's field NPC states over the GameCube tribe's slot animations (remake_npc_tribe_pc.c): whether a field
// character's row would draw `clip`, one of its remake model's own clips, where the GameCube animation gcName draws
// another today. 1: the model has the clip and gcName's field pick is a different one (the remake's talk, walk, run or
// damage clip in place of the stand the GameCube tribe names for it); -1: the same, but the row names gcName's clip by
// hand (a committed row, not "=" rule row: its pick stands); 0: no row, no remake model, the model lacks the clip, or
// gcName already draws it.
int portRemake3dTribeClip(const char* file, const char* gcName, const char* clip) {
  const CharRow* c = file != nullptr && gcName != nullptr && clip != nullptr ? charRow(file, gcName) : nullptr;
  if (c == nullptr || (c->flags & kPaper) == 0 || (c->flags & kBattle) != 0 || c->also != nullptr) {
    return 0;
  }
  Model* m = rowModel(*c, false);
  if (m == nullptr) {
    return 0;
  }
  const Anim* want = animNamed(*m, clip);
  if (want == nullptr) {
    return 0;
  }
  const char* how = "";
  const Anim* now = pickAnimFor(*m, *c, gcName, false, &how);
  if (now == want) {
    return 0;
  }
  for (size_t i = 0; i < c->nAnims; i++) {
    if (std::strcmp(c->anims[i].gc, gcName) == 0 && c->anims[i].remake[0] != '=' &&
        animNamed(*m, c->anims[i].remake) == now) {
      return -1;
    }
  }
  return 1;
}

// the remake model file basename a field character's row draws for gcName (its row's model: "character/pera/<code>" ->
// "<code>"), for a GameCube tribe the remake has no tribe of the same name for (remake_npc_tribe_pc.c); nullptr: no row
const char* portRemake3dTribeModel(const char* file, const char* gcName) {
  const CharRow* c = file != nullptr && gcName != nullptr ? charRow(file, gcName) : nullptr;
  if (c == nullptr || c->model == nullptr || (c->flags & kPaper) == 0 || (c->flags & kBattle) != 0 ||
      c->also != nullptr) {
    return nullptr;
  }
  const char* model = rtNameOf(c->model);
  const char* slash = std::strrchr(model, '/');
  return slash != nullptr ? slash + 1 : model;
}
