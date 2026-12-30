// Whether another object stands between this object and its target: false without a position
// object; otherwise, over the registered objects other than this one (looked up by key through the
// global at 0x7101d47310), true for one at nearly the same height (within 10) whose x lies between
// the two.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkSoldierList.h"
#include "types.h"

struct UnkEntity_4744a4 {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
};

extern char g_unk_71726cca00[] __attribute__((visibility("hidden")));

// NON_MATCHING(minor): the height band test (+-10) is a conditional-compare chain with its two operands
// swapped, and the two constants are materialised in the other order
bool fn_71004744a4(UnkEntity_4744a4* self) {
    UnkActor* target = fn_7100d7c990(self->field_0x30);
    if (!target)
        return false;
    UnkSoldierList* list = reinterpret_cast<UnkSoldierList*>(
        fn_7100de94cc(g_unk_7101d47310, reinterpret_cast<const u64*>(g_unk_71726cca00)));
    for (UnkSoldierEntry* entry : *list) {
        UnkEntity_4744a4* other = entry ? static_cast<UnkEntity_4744a4*>(entry->ai) : nullptr;
        if (other == self)
            continue;
        UnkActor* me = self->field_0x30;
        f32 my_y = me->field_0x54;
        f32 other_y = other->field_0x30->field_0x54;
        f32 lo = my_y + -10.0f;
        f32 hi = my_y + 10.0f;
        if (!(lo <= other_y) || !(hi >= other_y))
            continue;
        f32 other_x = other->field_0x30->field_0x44;
        f32 my_x = me->field_0x44;
        f32 target_x = target->field_0x44;
        if (my_x > other_x && other_x > target_x)
            return true;
        if (other_x > my_x && other_x < target_x)
            return true;
    }
    return false;
}
