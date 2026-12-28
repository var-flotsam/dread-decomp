// CCooldownXBossWindTunnelAttack's unit: advances to the next step of the picked pattern, starts the wind and
// the owner's action when the step asks for it, then spawns up to six fans from the last slot, each linked to
// the one spawned before it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCooldownXBossFireBallDef.h"
#include "game/CCooldownXBossWindTunnelAttack.h"
#include "game/UnkActionSend.h"
#include "base/global/CStrId.h"
#include "game/CPlayerInfo.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkPool_4cb554;
struct UnkEntry_71004cb554;
struct UnkWindTunnel_b59;
struct UnkWindTunnelAttack_l4cb680;
struct UnkCooldownActor_l4d43dc;
struct UnkCooldownActorState_l4d43dc;
struct UnkLinked_4d7980;
struct UnkWeakTarget;

void fn_71004cc644(UnkWindTunnel_b59* self);
void CCooldownXBossFireBallMovementComponent_SetLinkedObject(UnkLinked_4d7980* self, UnkWeakTarget* other);

extern CStrId g_unk_71726d80f8[2] __attribute__((visibility("hidden")));

struct UnkFanSlot_l4cbd24 {
    u8 pad_0x0[0x8];
    bool enabled;
    u8 pad_0x9[3];
    u32 field_0xc;
    bool field_0x10;
    u8 pad_0x11[7];
};

struct UnkStep_l4cbd24 {
    u8 pad_0x0[0x8];
    UnkFanSlot_l4cbd24* slots;
    u32 count;
    u8 pad_0x14[0x1c];
    f32 field_0x30;
    f32 field_0x34;
    bool field_0x38;
    bool field_0x39;
    bool field_0x3a;
};

struct UnkPatternId_l4cbd24 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkPattern_l4cbd24 {
    u8 pad_0x0[0x110];
    UnkPatternId_l4cbd24* id;
};

struct UnkPosition_l4cbd24 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkOwner_l4cbd24 {
    UnkPosition_l4cbd24 Position() const {
        UnkPosition_l4cbd24 position;
        position.x = x;
        position.y = y;
        position.z = z;
        return position;
    }
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
    u8 pad_0x68[0x220 - 0x68];
    void* field_0x220;
};

struct UnkFan_l4cbd24 {
    void** vtable;
    void vf_0xd0(const UnkPosition_l4cbd24* position, bool snap) {
        reinterpret_cast<void (*)(UnkFan_l4cbd24*, const UnkPosition_l4cbd24*, bool)>(vtable[0xd0 / 8])(
            this, position, snap);
    }
};

struct UnkFanMovement_l4cbd24 {
    void** vtable;
    void vf_0x290(UnkOwner_l4cbd24* owner) {
        reinterpret_cast<void (*)(UnkFanMovement_l4cbd24*, UnkOwner_l4cbd24*)>(vtable[0x290 / 8])(this, owner);
    }
    u8 pad_0x8[0x5e0 - 0x8];
    u32 field_0x5e0;
    bool field_0x5e4;
    bool field_0x5e5;
};

struct alignas(8) UnkSpawnKind_l4cbd24 {
    UnkSpawnKind_l4cbd24(u32 value) : id(value) {}
    UnkSpawnKind_l4cbd24(const UnkSpawnKind_l4cbd24& other) : id(other.id) {}
    u32 id;
};

struct UnkWindTunnel_l4cbd24 {
    u8 pad_0x0[0x8];
    UnkOwner_l4cbd24* owner;
    u8 pad_0x10[0x58];
    UnkPattern_l4cbd24* pattern;
    u8 pad_0x70[0x4];
    f32 field_0x74;
    u8 pad_0x78[0x4];
    u32 index;
    u32 step;
    u8 pad_0x84[0x8];
    bool field_0x8c;
};

inline UnkStep_l4cbd24* StepAt_l4cbd24(UnkPattern_l4cbd24* pattern, u32 index, u32 step) {
    return reinterpret_cast<UnkStep_l4cbd24*>(
        fn_71004ba10c(reinterpret_cast<UnkPool_4cb554*>(pattern), index, step));
}

inline const char* UseName_l4cbd24(CStrId* id) {
    StringPoolEntry* data = id->data;
    ++data->reads;
    return reinterpret_cast<const char*>(&data->String());
}

inline UnkFan_l4cbd24* SpawnFan_l4cbd24(UnkActorDefFactory* factory, const char* name, CStrId* id,
                                        UnkSpawnKind_l4cbd24 kind) {
    return reinterpret_cast<UnkFan_l4cbd24*>(fn_710119438c(
        factory, name, id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(kind), nullptr));
}

void fn_71004cbd24(UnkWindTunnelAttack_l4cb680* attack) {
    UnkWindTunnel_l4cbd24* self = reinterpret_cast<UnkWindTunnel_l4cbd24*>(attack);
    UnkStep_l4cbd24* entry = StepAt_l4cbd24(self->pattern, self->index, self->step);
    if (!entry)
        return;
    self->step++;
    UnkStep_l4cbd24* next = StepAt_l4cbd24(self->pattern, self->index, self->step);
    self->field_0x74 = next ? next->field_0x30 : 0.0f;

    if (entry->field_0x39) {
        fn_7100f0e238(g_unk_7101d47310->field_0x38, true);
        fn_71004cc644(reinterpret_cast<UnkWindTunnel_b59*>(self));
    }
    if (entry->field_0x3a) {
        if (void* target = self->owner->field_0x220) {
            UnkSendAction(target, self->pattern->id->hash, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
            self->field_0x8c = fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
        }
    }

    UnkFanMovement_l4cbd24* previous = nullptr;
    u32 row = 0;
    bool full = false;
    for (u32 i = entry->count - 1; !full & (i < entry->count); --i, ++row) {
        if (entry->slots[i].enabled) {
            UnkFanSlot_l4cbd24* slot = &entry->slots[i];
            CStrId* id = slot->field_0x10 ? &g_unk_71726d80f8[1] : &g_unk_71726d80f8[0];
            UnkFan_l4cbd24* fan =
                SpawnFan_l4cbd24(g_unk_71726a0220, UseName_l4cbd24(id), id, g_unk_7172a0ba48);
            if (fan) {
                UnkPosition_l4cbd24 position = self->owner->Position();
                position.x = position.x + 700.0f + entry->field_0x34;
                position.y = row * 200.0f + 100.0f + position.y;
                fan->vf_0xd0(&position, true);
                UnkFanMovement_l4cbd24* movement = reinterpret_cast<UnkFanMovement_l4cbd24*>(
                    fn_71004cc860(reinterpret_cast<UnkCooldownActor_l4d43dc*>(fan)));
                if (movement) {
                    movement->vf_0x290(self->owner);
                    movement->field_0x5e0 = slot->field_0xc;
                    movement->field_0x5e4 = slot->field_0x10;
                    movement->field_0x5e5 = entry->field_0x38;
                    CCooldownXBossFireBallMovementComponent_SetLinkedObject(
                        reinterpret_cast<UnkLinked_4d7980*>(movement), reinterpret_cast<UnkWeakTarget*>(previous));
                    previous = movement;
                }
            }
        }
        full = row > 4;
    }
}
