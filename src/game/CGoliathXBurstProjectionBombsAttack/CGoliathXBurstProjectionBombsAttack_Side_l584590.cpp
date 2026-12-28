// CGoliathXBurstProjectionBombsAttack unit: picks the side of the attack. When the owner has a
// CGoliathXAIComponent, the target in front of the owner (or, by a 30% chance, behind it the first time)
// selects one id; otherwise the other.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>
#include "../../game_s2/UnkSpitSend.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

extern const u64 g_unk_710164a000;  // reached through the GOT
extern const u64 g_unk_710164a008;  // reached through the GOT

struct UnkBombsAttackTunables_l584590 {
    u8 pad_0x0[0xf4];
    u32 field_0xf4;
};

struct UnkBombsAttack_l584590 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x18];
    UnkBombsAttackTunables_l584590* tunables;  // 0x28
    u8 pad_0x30[0x34];
    bool front;  // 0x64
    u8 pad_0x65[3];
    u32 field_0x68;
};

struct UnkGoliathXAI_l584590 {
    virtual const base::reflection::CClass* vf_0x0();
};

static inline f32 Random01_l584590() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }

// The actor's position (the translation of its transform).
inline base::math::CVector3D Pos_l584590(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

void fn_7100584590(UnkBombsAttack_l584590* self) {
    auto* ai = static_cast<UnkGoliathXAI_l584590*>(self->owner->field_0x240);
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_7100587ee4()))
        return;
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    base::math::CVector3D dir = {m.m[2], m.m[6], m.m[10]};
    UnkActor* target = fn_7100d7c990(self->owner);
    f32 dot = base::math::Dot(dir, Pos_l584590(target) - Pos_l584590(self->owner));
    if (dot <= 0.0f && (self->front || Random01_l584590() <= 0.7f)) {
        self->front = false;
        self->field_0x68 = 1;
    } else {
        self->front = true;
        self->field_0x68 = self->tunables->field_0xf4;
    }
    if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
        const u64* id = self->front ? &g_unk_710164a000 : &g_unk_710164a008;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, id, &mask.id, false, -1.0f);
    }
}
