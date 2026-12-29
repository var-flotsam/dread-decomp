// CSamusMovementState::CParams's unit (tools/tu_map.py): starts a jump: picks the collision the movement takes (its
// own, or the owner's named one), plays the jump whoosh while the owner is in mode 2, then hands the collision to the
// movement.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

extern "C" int rand();

extern u64 g_unk_717273caf0 __attribute__((visibility("hidden")));

struct UnkJumpModeInfo_l9b1e14 {
    u8 pad_0x0[0x10];
    s32 mode;  // 0x10
};

struct UnkJumpModeHolder_l9b1e14 {
    u8 pad_0x0[0x50];
    UnkJumpModeInfo_l9b1e14* info;  // 0x50
};

struct UnkJumpOwner_l9b1e14 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[8];
    UnkJumpModeHolder_l9b1e14* mode;  // 0x2b0
};

struct UnkJumpMovement_l9b1e14 {
    void** vtable;
    u8 pad_0x8[0x3a0];
    bool field_0x3a8;  // 0x3a8

    UnkCollisionObject* vf_0x2a8() {
        return reinterpret_cast<UnkCollisionObject* (*)(UnkJumpMovement_l9b1e14*)>(vtable[0x2a8 / 8])(this);
    }
    void vf_0x2b0(UnkCollisionObject* collision) {
        reinterpret_cast<void (*)(UnkJumpMovement_l9b1e14*, UnkCollisionObject*)>(vtable[0x2b0 / 8])(this,
                                                                                                collision);
    }
};
static_assert(__builtin_offsetof(UnkJumpMovement_l9b1e14, field_0x3a8) == 0x3a8, "layout");

bool fn_71009ecd58(UnkJumpMovement_l9b1e14* movement);

struct UnkJumpState_l9b1e14 {
    u8 pad_0x0[0x30];
    UnkJumpOwner_l9b1e14* owner;        // 0x30
    UnkJumpMovement_l9b1e14* movement;  // 0x38
};

// The state as the analog-aim state's update passes it.
struct UnkAimState_l98f63c;

// Whether the owner's animation plays the converting-to-morph-ball track.
static inline bool IsConvertingToMorphBall(UnkJumpOwner_l9b1e14* owner) {
    if (owner) {
        UnkAnimationComponent* animation = owner->animation;
        if (animation)
            return fn_710117b348(animation, fn_7100cf2ae8());
    }
    return false;
}

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function's statics in the unit's block, and their guards.
struct UnkJumpStatics_l9b1e14 {
    base::global::FilePathStrIdBase whoosh1;
    u64 whoosh1_guard;                        // 0x8
    base::global::FilePathStrIdBase whoosh2;  // 0x10
    u64 whoosh2_guard;                        // 0x18
    u64 desc_guard;                           // 0x20
    u8 pad_0x28[0x98 - 0x28];
    UnkSoundDesc desc;  // 0x98
};
static_assert(__builtin_offsetof(UnkJumpStatics_l9b1e14, desc) == 0x98, "layout");
extern UnkJumpStatics_l9b1e14 g_unk_717273cb18 __attribute__((visibility("hidden")));

void fn_710034e0b8(void* desc);  // UnkSoundDesc's destructor

void fn_71009b1e14(UnkAimState_l98f63c* state, bool) {
    UnkJumpState_l9b1e14* self = reinterpret_cast<UnkJumpState_l9b1e14*>(state);
    bool converting = IsConvertingToMorphBall(self->owner);
    UnkJumpMovement_l9b1e14* movement = self->movement;
    UnkCollisionObject* collision;
    if (movement->field_0x3a8 || converting || fn_71009ecd58(movement)) {
        collision = self->movement->vf_0x2a8();
        UnkJumpModeHolder_l9b1e14* mode = self->owner->mode;
        if (mode && mode->info && mode->info->mode == 2) {
            UnkJumpStatics_l9b1e14& statics = g_unk_717273cb18;
            if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.whoosh1_guard), __ATOMIC_ACQUIRE) & 1), 0)) {
                if (__cxa_guard_acquire(&statics.whoosh1_guard)) {
                    new (static_cast<void*>(&statics.whoosh1)) CFilePathStrId("actors/samus/samus_jumpwhoosh_01.wav", true);
                    __cxa_atexit(CFilePathStrId_Destroy, &statics.whoosh1, g_unk_7101a19000);
                    __cxa_guard_release(&statics.whoosh1_guard);
                }
            }
            if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.whoosh2_guard), __ATOMIC_ACQUIRE) & 1), 0)) {
                if (__cxa_guard_acquire(&statics.whoosh2_guard)) {
                    new (static_cast<void*>(&statics.whoosh2)) CFilePathStrId("actors/samus/samus_jumpwhoosh_02.wav", true);
                    __cxa_atexit(CFilePathStrId_Destroy, &statics.whoosh2, g_unk_7101a19000);
                    __cxa_guard_release(&statics.whoosh2_guard);
                }
            }
            if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.desc_guard), __ATOMIC_ACQUIRE) & 1), 0)) {
                if (__cxa_guard_acquire(&statics.desc_guard)) {
                    new (&statics.desc) UnkSoundDesc;
                    __cxa_atexit(fn_710034e0b8, &statics.desc, g_unk_7101a19000);
                    __cxa_guard_release(&statics.desc_guard);
                }
            }
            statics.desc.kind.field_0x0 = 0;
            // Both choices name the first whoosh in the original.
            statics.desc.path = static_cast<const CFilePathStrId&>((rand() & 1) ? statics.whoosh1 : statics.whoosh1);
            statics.desc.field_0x6d = true;
            statics.desc.field_0x38 = 0.0f;
            statics.desc.field_0x3c = 500.0f;
            statics.desc.field_0x40 = 3000.0f;
            statics.desc.field_0x44 = 1.3f;
            fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->owner), &statics.desc, &CStrId::Empty(), false, true,
                          true);
        }
    } else {
        collision = fn_71008640a4(self->owner->collision, reinterpret_cast<CStrId*>(&g_unk_717273caf0));
    }
    self->movement->vf_0x2b0(collision);
}
