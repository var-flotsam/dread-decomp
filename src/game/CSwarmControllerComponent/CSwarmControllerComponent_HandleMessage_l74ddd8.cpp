// CSwarmControllerComponent unit: the base message handler for a swarm member. One message starts the
// billboard's effect on the member; another releases it from its group and may drop an item.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CDropComponent.h"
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

struct UnkSwarmPendingGroup_l74ddd8 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0xbb];
    u32 pending;  // 0xe0

    // True once nothing is pending (also when nothing was).
    bool Release() {
        if (pending == 0)
            return true;
        return --pending == 0;
    }
};

struct UnkSwarmMember_l74ddd8 {
    u8 pad_0x0[0x10];
    UnkSwarmPendingGroup_l74ddd8* group;  // 0x10
    u8 pad_0x18[0xc];
    u16 flags;  // 0x24
    u8 pad_0x26[0x12e];
    f32 field_0x154;
    u8 pad_0x158[0x30];
    u8 field_0x188;
};

struct UnkOffsetObj_1159_l7452d0;
struct UnkSwarmController_ovb6;
struct UnkSwarmGroup_ovb6;
struct UnkDropSpawnComp_ovb0096;

void fn_71007c47c0(UnkDropSpawnComp_ovb0096* self, const base::math::Vector3* pos);
char* fn_71007c36a0(char* p0, char* p1);

extern char g_unk_710164aa18[];

// Starts the billboard's effect, when it has one, on the member.
static inline void StartEffect(UnkSwarmSelf_l74ddd8* self, UnkTarget* target) {
    if (!self->field_0xe8 || !self->field_0xe8->field_0x10)
        return;
    UnkSwarmBillboard_l74ddd8* obj = self->field_0xe8->field_0x10->field_0x10;
    if (!obj || !fn_710009d50c(reinterpret_cast<const CClass* (*)(UnkSwarmBillboard_l74ddd8*)>(obj->vtable[0])(obj),
                               fn_710072be34()))
        return;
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

// Clears the member's flags and counts it out of its group, removing the group when it was the last.
static inline void ReleaseMember(UnkSwarmSelf_l74ddd8* self, UnkSwarmMember_l74ddd8* member) {
    member->flags = 0;
    UnkSwarmPendingGroup_l74ddd8* group = member->group;
    u32 done = group->Release();
    // Keeps the compiler from threading the constant result past the test below.
    asm("" : "+r"(done));
    if (__builtin_expect(done != 0, true) && group->active)
        fn_7100748234(reinterpret_cast<UnkSwarmController_ovb6*>(self), reinterpret_cast<UnkSwarmGroup_ovb6*>(group));
}

// Whether a member that is released now may drop an item: always unless both rates are set, then only while its
// timer still runs.
static inline bool DropsAtRelease(const UnkSwarmSelf_l74ddd8* self, const UnkSwarmMember_l74ddd8* member) {
    const UnkSwarmTuning_l74ddd8* tuning = self->field_0x1e0;
    return tuning->field_0xf4 < 0.0f || tuning->field_0xf0 < 0.0f || member->field_0x154 > 0.0f;
}

// Counts one release towards the next drop; true when it is due.
static inline bool SpawnDue(UnkSwarmSelf_l74ddd8* self) {
    f32 period = self->spawn_period;
    if (!(period > -1.0f))
        return false;
    if (period > 0.0f)
        self->spawn_timer += -1.0f;
    if (!(self->spawn_timer <= 0.0f))
        return false;
    self->spawn_timer += period;
    return true;
}

static inline void SpawnDrop(UnkSwarmSelf_l74ddd8* self, UnkSwarmMember_l74ddd8* member) {
    UnkDropSpawnComp_ovb0096* drop = reinterpret_cast<UnkDropSpawnComp_ovb0096*>(fn_71004dad10(self->owner));
    if (!drop || !member->field_0x188)
        return;
    base::math::Vector3 pos = fn_71007452d0(reinterpret_cast<const UnkOffsetObj_1159_l7452d0*>(member));
    if (fn_71007c1d50(drop))
        fn_71007c47c0(drop, &pos);
    else
        fn_71007c36a0(reinterpret_cast<char*>(drop), reinterpret_cast<char*>(&pos));
}

// CLEANUP(steering): barrier: keeps the test of the release result apart from the count's own test
bool fn_710074ddd8(UnkSelf_7100579d08* base_self, UnkTarget* target, UnkMessage_579d08* message) {
    UnkSwarmSelf_l74ddd8* self = reinterpret_cast<UnkSwarmSelf_l74ddd8*>(base_self);
    UnkSwarmMember_l74ddd8* member = reinterpret_cast<UnkSwarmMember_l74ddd8*>(target);
    if (!target)
        return false;
    u64 id = message->field_0x0->field_0x30;
    if (id == 0x7531238cb72381d8ull) {
        ReleaseMember(self, member);
        if (!DropsAtRelease(self, member) || !SpawnDue(self))
            return false;
        SpawnDrop(self, member);
        return true;
    }
    if (id == 0x1e69e8c28c5be72eull) {
        StartEffect(self, target);
        return true;
    }
    return false;
}
