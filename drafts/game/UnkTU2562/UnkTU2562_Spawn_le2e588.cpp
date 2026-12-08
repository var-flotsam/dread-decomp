// UnkTU2562 (CLogicDroppedItemManager::CTunableDroppableBillboard): takes the first free billboard of a
// pool, resets and places it, and gives it a random effect and transition from the billboard manager.
// Names and layouts are placeholders.
#include <stdlib.h>
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU2560.h"
#include "game/UnkTU2561.h"
#include "types.h"

struct UnkStruct_71007455dc;
struct UnkTransition;
struct UnkTransitionTarget;
void fn_710074566c(UnkStruct_71007455dc* self, const f32* pos);
char* fn_71007456fc(char* p0, u32 p1);
void* fn_7100e1cc70(void* self_, u64* outer);
void fn_7100745994(UnkTransition* self, UnkTransitionTarget* target, u32 frames, u32 mode, f32 value);

struct UnkDroppedBillboard {
    u8 pad_0x0[0x24];
    u8 field_0x24;  // set once the billboard is placed
    u8 pad_0x25[0x78 - 0x25];
    u8 transition[0x60];  // 0x78
    s32 field_0xd8;
    u8 pad_0xdc[0x190 - 0xdc];
};
static_assert(sizeof(UnkDroppedBillboard) == 0x190, "");

struct UnkDroppedBillboardPool {
    u32 field_0x0;
    u32 count;
    UnkDroppedBillboard* items;
};

struct UnkEffectList {
    u8 pad_0x0[8];
    u32 count;
};

struct UnkTransitionList {
    u8 pad_0x0[0x18];
    u32 count;
};

struct UnkDroppedBillboardDesc {
    base::global::CStrId effectId;
    base::global::CStrId transitionId;
    u8 pad_0x10[0x34 - 0x10];
    f32 transitionValue;  // 0x34
    u8 pad_0x38[4];
    s32 transitionFrames;  // 0x3c; negative: pick one at random
};

static inline bool IsBusy(UnkDroppedBillboard* billboard) {
    return fn_7100744e1c(reinterpret_cast<UnkSwarmMember_ovb6*>(billboard));
}

static inline void* BillboardManager() {
    void* manager = g_unk_71726da048;
    if (!manager) {
        manager = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(manager);
        g_unk_71726da048 = manager;
    }
    return manager;
}

static inline u32 RandomBelow(u32 count) {
    return count ? (rand() & 0x7fff) % count : 0;
}

UnkDroppedBillboard* fn_7100e2e588(void* self, UnkDroppedBillboardPool* pool, base::global::CStrId* name,
                                   UnkDroppedBillboardDesc* desc, const f32* pos, u32 flag) {
    UnkDroppedBillboard* billboard = nullptr;
    for (u64 i = 0; i < pool->count; ++i) {
        billboard = &pool->items[i];
        if (!IsBusy(billboard))
            break;
        if (i == pool->count - 1)
            return nullptr;
    }
    if (!billboard || IsBusy(billboard))
        return nullptr;

    fn_7100744d90(reinterpret_cast<UnkUnit2560Element*>(billboard));
    billboard->field_0xd8 = 1;
    fn_710074566c(reinterpret_cast<UnkStruct_71007455dc*>(billboard), pos);
    fn_71007456fc(reinterpret_cast<char*>(billboard), flag);

    {
        void* manager = BillboardManager();
        u64 nameKey = name->data->string.key;
        u64 effectKey = desc->effectId.data->string.key;
        void* found = fn_7100e1cb50(manager, &nameKey, &effectKey);
        if (found) {
            UnkEffectList* effects = static_cast<UnkEffectList*>(found);
            fn_7100745440(reinterpret_cast<UnkTarget*>(billboard), effects, RandomBelow(effects->count));
        }
    }

    if (!(desc->transitionId == g_unk_71727c1088[0])) {
        void* manager = BillboardManager();
        u64 transitionKey = desc->transitionId.data->string.key;
        void* found = fn_7100e1cc70(manager, &transitionKey);
        if (found) {
            UnkTransitionList* transitions = static_cast<UnkTransitionList*>(found);
            s32 frames = desc->transitionFrames;
            if (frames < 0)
                frames = RandomBelow(transitions->count);
            fn_7100745994(reinterpret_cast<UnkTransition*>(billboard->transition),
                          reinterpret_cast<UnkTransitionTarget*>(transitions), frames, 0,
                          desc->transitionValue);
        }
    }

    billboard->field_0x24 = 1;
    return billboard;
}
