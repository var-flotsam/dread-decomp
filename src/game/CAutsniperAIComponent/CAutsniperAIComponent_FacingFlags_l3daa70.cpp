// CAutsniperAIComponent's unit: picks one of two names by which side the owner's transform faces, and
// when the owner's model-updater object lacks that state (or restart is set) swaps the two flags and restarts
// the owner's animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "types.h"

extern char g_unk_71016492f8[];
extern char g_unk_71016492f0[];

struct UnkAutsniperOwner_l3daa70 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;
    u8 pad_0x78[0x220 - 0x78];
    UnkActorTarget* field_0x220;
    char* field_0x228;
};

struct UnkAutsniperAI_l3daa70 {
    u8 pad_0x0[0x30];
    UnkAutsniperOwner_l3daa70* owner;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; not proved under rules 13 of tools/equiv_test.py: at the call to 0x7101173914 the two builds may differ in v3, which that callee's bound may read and its estimate does not, so the test is inconclusive.
void fn_71003daa70(UnkAutsniperAI_l3daa70* self, bool restart) {
    char* target = self->owner->field_0x228;
    if (!target)
        return;
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    char* first;
    char* second;
    f32 x = m.m[0] * 0.0f;
    f32 y = m.m[4] * 0.0f;
    f32 z = m.m[8];
    if (z + (x + y) >= 0.0f) {
        first = g_unk_71016492f0;
        second = g_unk_71016492f8;
        if (fn_7101173914(target, first) && !restart)
            return;
    } else {
        first = g_unk_71016492f8;
        second = g_unk_71016492f0;
        if (fn_7101173914(target, first) && !restart)
            return;
    }
    fn_7101172764(reinterpret_cast<UnkFlagTarget*>(target), first);
    fn_7101172780(reinterpret_cast<UnkFlagTarget*>(target), second);
    fn_7101176a88(self->owner->field_0x220, true);
}
