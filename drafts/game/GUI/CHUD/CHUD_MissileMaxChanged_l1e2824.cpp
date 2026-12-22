// GUI::CHUD (unit 2751): tells the missile counter that the missile maximum changed (no ammo added).
// Names and layouts are placeholders.
// Graded with the callee in the same translation unit (the include below); the types and Qid_2950 come from it.
#include "../../../../src/game/GUI/CHUD/CHUD_MissileCount_l1e2950.cpp"

void fn_71011e2824(UnkHud_2950* self) {
    base::global::CStrId item = Qid_2950(g_unk_717275a218).id;
    UnkItemChange_2950 change{item};
    CHUD_UpdateMissileCounterOnItemChange(self, &change);
}
