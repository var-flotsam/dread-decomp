// CSwarmControllerComponent unit: the base message handler for a swarm member. One message starts the
// billboard's effect on the member; another releases its hold and drops an item. Names and layouts are
// placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU2560.h"
#include "types.h"

using base::reflection::CClass;

struct UnkTypeRef {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkMessage_579d08 {
    UnkTypeRef* field_0x0;
};

struct UnkSwarmKeyHolder_l74ddd8 {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkSwarmBillboard_l74ddd8 {
    void** vtable;
    u8 pad_0x8[0xc8];
    UnkSwarmKeyHolder_l74ddd8* field_0xd0;
};

struct UnkSwarmChain2_l74ddd8 {
    u8 pad_0x0[0x10];
    UnkSwarmBillboard_l74ddd8* field_0x10;
};

struct UnkSwarmChain1_l74ddd8 {
    u8 pad_0x0[0x10];
    UnkSwarmChain2_l74ddd8* field_0x10;
};

struct UnkSwarmTuning_l74ddd8 {
    u8 pad_0x0[0xf0];
    f32 field_0xf0;
    f32 field_0xf4;
};

struct UnkSwarmSelf_l74ddd8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0xb0];
    UnkSwarmChain1_l74ddd8* field_0xe8;
    u8 pad_0xf0[0xf0];
    UnkSwarmTuning_l74ddd8* field_0x1e0;
    u8 pad_0x1e8[4];
    f32 spawn_period;
    f32 spawn_timer;
};

// What a member holds: a count of holders and whether to let go when the last one leaves.
struct UnkSwarmHold_l74ddd8 {
    u8 pad_0x0[0x24];
    u8 release_when_empty;
    u8 pad_0x25[0xbb];
    u32 count;

    // Drops one holder; true when none is left.
    u32 Release() {
        u32 released = 1;
        if (count != 0) {
            released = --count == 0;
        } else {
            // Barrier: keeps the empty case's own test of the result.
            asm("" : "+r"(released));
        }
        return released;
    }
};

struct UnkSwarmMember_l74ddd8 {
    u8 pad_0x0[0x10];
    UnkSwarmHold_l74ddd8* hold;
    u8 pad_0x18[0xc];
    u16 field_0x24;
    u8 pad_0x26[0x12e];
    f32 field_0x154;
    u8 pad_0x158[0x30];
    u8 field_0x188;
};

struct UnkOffsetObj_1159_l7452d0;
struct UnkSwarmController_ovb6;
struct UnkSwarmGroup_ovb6;
struct UnkDropSpawnComp_ovb0096;

void fn_7100748234(UnkSwarmController_ovb6* self, UnkSwarmGroup_ovb6* group);
bool fn_71007c1d50(UnkDropSpawnComp_ovb0096* self);
void fn_71007c47c0(UnkDropSpawnComp_ovb0096* self, const base::math::Vector3* pos);
char* fn_71007c36a0(char* p0, char* p1);

extern char g_unk_710164aa18[];

// CLEANUP(steering): barrier: keeps the unthreaded constant-true test of the hold release
bool fn_710074ddd8(UnkSelf_7100579d08* base_self, UnkTarget* target, UnkMessage_579d08* message) {
    UnkSwarmSelf_l74ddd8* self = reinterpret_cast<UnkSwarmSelf_l74ddd8*>(base_self);
    UnkSwarmMember_l74ddd8* member = reinterpret_cast<UnkSwarmMember_l74ddd8*>(target);
    if (!target)
        return false;
    switch (message->field_0x0->field_0x30) {
    case 0x7531238cb72381d8ull: {
        UnkSwarmHold_l74ddd8* hold = member->hold;
        member->field_0x24 = 0;
        if (hold->Release() && hold->release_when_empty)
            fn_7100748234(reinterpret_cast<UnkSwarmController_ovb6*>(self), reinterpret_cast<UnkSwarmGroup_ovb6*>(hold));

        UnkSwarmTuning_l74ddd8* tuning = self->field_0x1e0;
        if (!(tuning->field_0xf4 < 0.0f) && !(tuning->field_0xf0 < 0.0f) && !(member->field_0x154 > 0.0f))
            return false;
        f32 period = self->spawn_period;
        if (!(period > -1.0f))
            return false;
        f32 timer = self->spawn_timer;
        if (period > 0.0f) {
            timer += -1.0f;
            self->spawn_timer = timer;
        }
        if (!(timer <= 0.0f))
            return false;
        UnkActor* owner = self->owner;
        self->spawn_timer = period + timer;
        UnkDropSpawnComp_ovb0096* drop = reinterpret_cast<UnkDropSpawnComp_ovb0096*>(fn_71004dad10(owner));
        if (drop && member->field_0x188) {
            base::math::Vector3 pos =
                fn_71007452d0(reinterpret_cast<const UnkOffsetObj_1159_l7452d0*>(member));
            if (fn_71007c1d50(drop))
                fn_71007c47c0(drop, &pos);
            else
                fn_71007c36a0(reinterpret_cast<char*>(drop), reinterpret_cast<char*>(&pos));
        }
        return true;
    }
    case 0x1e69e8c28c5be72eull: {
        if (self->field_0xe8 && self->field_0xe8->field_0x10) {
            UnkSwarmBillboard_l74ddd8* obj = self->field_0xe8->field_0x10->field_0x10;
            if (obj && fn_710009d50c(reinterpret_cast<const CClass* (*)(UnkSwarmBillboard_l74ddd8*)>(obj->vtable[0])(obj),
                                     fn_710072be34())) {
                void* manager = g_unk_71726da048;
                if (!manager) {
                    manager = AllocateObject(0xe0, 0x3f);
                    fn_7100e1bca4(manager);
                    g_unk_71726da048 = manager;
                }
                u64 key = obj->field_0xd0->field_0x30;
                if (void* effect = fn_7100e1cb50(manager, &key, g_unk_710164aa18))
                    fn_7100745440(reinterpret_cast<UnkUnit2560Element*>(target), effect, 0);
            }
        }
        return true;
    }
    default:
        return false;
    }
}
