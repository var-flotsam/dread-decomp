// CAbilityMultiLockon's unit (431): ends the ability, resetting the owner's key and passing each aim pair's
// object on; unless forced, also releases the held targets, locked handles and marks. Placeholder names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "game/CAbility.h"
#include "game/UnkActor.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkMultiLockon_ovb0092;
struct UnkStruct_71002334fc;
void fn_710031965c(UnkMultiLockon_ovb0092* self, UnkStruct_71002334fc* target);

extern u64 g_unk_7101648dc8;

struct UnkAimPair_l31a29c {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x10];
};
static_assert(sizeof(UnkAimPair_l31a29c) == 0x30, "UnkAimPair_l31a29c layout");

// The mark drawn over a target: the node the render manager holds is at +0x8.
struct UnkLockonMark_l31a29c {
    u8 pad_0x0[0x8];
    u8 node[1];  // 0x8
};

struct UnkLockonEntry_l31a29c {
    f32 time;
    UnkLockonMark_l31a29c* mark;
};

struct UnkMultiLockon_l31a29c {
    u8 pad_0x0[0x3a0];
    WeakHandle* slots[5];  // 0x3a0
    base::global::CRntVector<UnkRefPtr> locked;  // 0x3c8
    u8 pad_0x3f0[0x210];
    UnkActor* owner;  // 0x600
    u8 pad_0x608[0x4];
    base::UnkCountedArray<UnkAimPair_l31a29c, 5> pairs;  // 0x60c
    UnkLockonEntry_l31a29c* marks;                       // 0x700
    u32 mark_count;                                      // 0x708
};
static_assert(__builtin_offsetof(UnkMultiLockon_l31a29c, owner) == 0x600, "UnkMultiLockon_l31a29c layout");
static_assert(__builtin_offsetof(UnkMultiLockon_l31a29c, marks) == 0x700, "UnkMultiLockon_l31a29c layout");

void fn_710031a460(UnkMultiLockon_ovb0092* self, UnkActor* actor, bool flag);

void fn_710031a29c(UnkMultiLockon_ovb0092* ability, bool forced) {
    auto* self = reinterpret_cast<UnkMultiLockon_l31a29c*>(ability);
    if (self->owner)
        fn_7100d7c828(self->owner, &g_unk_7101648dc8, false);
    for (UnkAimPair_l31a29c& pair : self->pairs)
        fn_710031a460(ability, pair.actor, !forced);
    if (!forced) {
        for (u32 i = 0; i < 5; ++i) {
            WeakHandle* slot = self->slots[i];
            if (slot && slot->target)
                fn_710031965c(ability,
                              reinterpret_cast<UnkStruct_71002334fc*>(slot->target));
        }
        self->locked.Clear();
        if (self->mark_count) {
            for (UnkLockonEntry_l31a29c *e = self->marks, *end = e + self->mark_count; e != end; ++e) {
                if (e->mark)
                    fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(e->mark->node), 0);
            }
            self->mark_count = 0;
        }
    }
    fn_71002f9460(reinterpret_cast<UnkSelf_710030c0c0*>(self), false);
}
