// CGoliathXBurstProjectionBombsAttack's unit: starts the attack. Plays one of the two attack animations (the second
// while a "walkback" action is playing), hands the owner's +0x298 object a parameter block and picks the side
// (fn_7100584590). Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CGoliathXBurstProjectionBombsAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;

extern const UnkAnimKey_l38ce9c g_unk_7101649fc8;

struct UnkBombsAttack_l584590;
void fn_7100584590(UnkBombsAttack_l584590* self);

struct UnkAttackNames_l585acc {
    CStrId standing;
    CStrId walking_back;  // 0x8
};

struct UnkStartParams_l585acc {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[0x7];
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    u64 field_0x20[2];
    bool field_0x30;
    u8 pad_0x31[0x3];
    u32 field_0x34;
    u8 pad_0x38[0x4];
    bool field_0x3c;
    u8 pad_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool field_0x88;

    UnkStartParams_l585acc() {
        field_0x1c = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        value = base::reflection::refl_EmptyValue();
        field_0x3e = false;
        field_0x40 = false;
        __builtin_memset(field_0x8, 0, sizeof(field_0x8));
        field_0x68 = false;
        field_0x6a = false;
        field_0x58 = false;
        field_0x88 = false;
        field_0x34 = 1;
        field_0x30 = true;
        __builtin_memset(field_0x48, 0, sizeof(field_0x48));
        __builtin_memset(field_0x20, 0, sizeof(field_0x20));
    }
    ~UnkStartParams_l585acc() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }
};

struct UnkBombsAttack_l585acc {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[4];
    bool field_0x14;
};

struct alignas(8) UnkPlayFlags_l585acc {
    u32 bits;

    explicit UnkPlayFlags_l585acc(u32 bits) : bits(bits) {}
    UnkPlayFlags_l585acc(const UnkPlayFlags_l585acc& other) : bits(other.bits) {}
};

static inline bool IsPlaying_l585acc(void* animation, const CStrId& name) {
    return CAnimationComponent_IsPlayingActionNameContaining(
        static_cast<UnkStruct_710117af10*>(animation),
        reinterpret_cast<UnkCls_710117af10**>(const_cast<CStrId*>(&name)), false);
}

static inline void Play_l585acc(void* ai, const CStrId& anim, UnkPlayFlags_l585acc flags) {
    fn_7101110964(static_cast<UnkInPathPatrolAI_l38ce9c*>(ai), &anim, &g_unk_7101649fc8,
                  reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f);
}

// CLEANUP(steering): fixed-store: the parameter block's zeroed run written as single wide stores
void fn_7100585acc(UnkBombsAttack_l585acc* self) {
    self->field_0x14 = false;
    void* animation = self->owner->field_0x220;
    void* target = self->owner->field_0x298;
    if (animation && target) {
        // The two attack animations' ids, side by side.
        const auto& names = reinterpret_cast<const UnkAttackNames_l585acc&>(g_unk_71726e55b8);
        CStrId anim = IsPlaying_l585acc(animation, CStrId("walkback", true)) ? names.walking_back : names.standing;
        Play_l585acc(self->owner->field_0x240, anim, UnkPlayFlags_l585acc(1));
    }
    UnkStartParams_l585acc params;
    fn_71006f4b0c(target, &params, 0);
    fn_7100584590(reinterpret_cast<UnkBombsAttack_l584590*>(self));
}
