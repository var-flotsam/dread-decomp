// CEmmyGrabSamusAttack: state entry. Runs fn_710050cd98, on state 3 blends two animation tracks on the
// owner and on its target, then sets the grab tunables at 0x6b8/0x6bc and 0x6c8 from the Emmy AI.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CEmmyGrabSamusAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::reflection::CClass;

struct UnkTunables_50d7cc {
    u8 pad_0x0[0x120];
    f32 field_0x120;
};

struct UnkObject_50d7cc {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkObject_50d7cc*)>(vtable[0])(this); }
    UnkTunables_50d7cc* vf_0xd8() { return reinterpret_cast<UnkTunables_50d7cc* (*)(UnkObject_50d7cc*)>(vtable[27])(this); }
};

struct UnkEmmyAI_50d7cc : UnkObject_50d7cc {
    u8 pad_0x8[8];
    UnkObject_50d7cc* field_0x10;
};

struct UnkSelf_710050d7cc {
    u8 pad_0x0[8];
    UnkActor* owner;
    u8 pad_0x10[0x6a8];
    f32 field_0x6b8;
    f32 field_0x6bc;
    u8 pad_0x6c0[8];
    f32 field_0x6c8;
    u8 pad_0x6cc[0xc4];
    bool field_0x790;
};
static_assert(__builtin_offsetof(UnkSelf_710050d7cc, field_0x790) == 0x790, "");

static const u64 kTrackA = 0xf4061ff25a2163d6;
static const u64 kTrackB = 0x7c5476647f60cdaa;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710050d7cc(UnkSelf_710050d7cc* self, s32 state) {
    fn_710050cd98(reinterpret_cast<UnkSelf_710050ccc8*>(self));
    if (state == 3) {
        fn_7101178010(self->owner->field_0x220, kTrackA, false, 23.0f);
        fn_7101178010(self->owner->field_0x220, kTrackB, false, 23.0f);
        if (UnkActor* target = fn_7100d7c990(self->owner)) {
            fn_7101178010(target->field_0x220, kTrackA, false, 23.0f);
            fn_7101178010(target->field_0x220, kTrackB, false, 23.0f);
        }
    }
    auto* object = static_cast<UnkEmmyAI_50d7cc*>(self->owner->field_0x240);
    UnkEmmyAI_50d7cc* ai = nullptr;
    if (object && fn_710009d50c(object->vf_0x0(), fn_710053b934()))
        ai = object;
    if (self->field_0x790) {
        self->field_0x6b8 = 0.4f;
        self->field_0x6bc = 0.4f;
    } else {
        f32 picked = fn_7100552e3c(reinterpret_cast<UnkEmmyAI*>(ai));
        self->field_0x6b8 = picked;
        self->field_0x6bc = picked;
    }
    if (ai) {
        if (UnkObject_50d7cc* inner = ai->field_0x10) {
            if (fn_710009d50c(inner->vf_0x0(), fn_710051e010())) {
                f32 scale = inner->vf_0xd8()->field_0x120;
                self->field_0x6c8 = 2.0f / scale * self->field_0x6b8 + 2.0f;
            }
        }
    }
}
