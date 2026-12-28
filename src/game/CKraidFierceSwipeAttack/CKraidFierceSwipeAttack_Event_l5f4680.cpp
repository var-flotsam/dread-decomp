// CKraidFierceSwipeAttack's unit: an event handler. On a kind-1 event whose source carries the expected
// hash, sends the owner's (+0x8) sub-object at +0x220 one of two randomly chosen ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkHydrogigaAttack_b47;
void fn_71003627d0(UnkHydrogigaAttack_b47* self);  // returns the expected id's address; declared as the other units do

// An action's id, defined in another unit; the type is only declared here.
struct UnkActionId_l5f4680;

__attribute__((visibility("hidden"))) extern u64 g_unk_71726f2d28;
extern const UnkActionId_l5f4680 g_unk_710164a160;
extern const UnkActionId_l5f4680 g_unk_710164a168;

struct UnkKfsSourceInner_l5f4680 {
    u8 pad_0x0[0x38];
    u64 hash;
};

struct UnkKfsSource_l5f4680 {
    u8 pad_0x0[0x10];
    UnkKfsSourceInner_l5f4680* field_0x10;
};

struct UnkKfsEvent_l5f4680 {
    s32 kind;
    UnkKfsSource_l5f4680* source;  // 0x8
};

struct UnkKfsOwner_l5f4680 {
    u8 pad_0x0[0x220];
    void* field_0x220;
};

struct UnkKfsAttack_l5f4680 {
    u8 pad_0x0[0x8];
    UnkKfsOwner_l5f4680* owner;  // 0x8
};

// The attack's own expected id, as the step fn_71003627d0 returns it.
inline bool IsExpected(UnkKfsAttack_l5f4680* self, const UnkKfsSourceInner_l5f4680* inner) {
    const u64* expected = reinterpret_cast<const u64* (*)(UnkKfsAttack_l5f4680*)>(fn_71003627d0)(self);
    return inner->hash == *expected;
}

// Sends the picked id with mode 0 on all timeline layers.
inline void SendPicked(void* target, const UnkActionId_l5f4680& picked, u64 kind) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    u64 hash = reinterpret_cast<const u64&>(picked);
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

bool fn_71005f4680(UnkKfsAttack_l5f4680* self, const UnkKfsEvent_l5f4680* event) {
    if (event->kind == 1) {
        UnkKfsSourceInner_l5f4680* inner = event->source->field_0x10;
        if (inner->hash == g_unk_71726f2d28 || IsExpected(self, inner)) {
            void* target = self->owner->field_0x220;
            f32 roll = (rand() & 0x7fff) * (1.0 / 32767.0);
            SendPicked(target, roll < 0.5f ? g_unk_710164a160 : g_unk_710164a168, 0xf4061ff25a2163d6);
        }
    }
    return true;
}
