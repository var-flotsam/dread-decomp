// UnkTU2562 (CLogicDroppedItemManager::CTunableDroppableBillboard): takes the first free billboard of a
// pool, resets and places it, and gives it a random effect and transition from the billboard manager.
// Names and layouts are placeholders.
#include <stdlib.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/StartColorFadeFromToOverTime.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU2560.h"
#include "game/UnkTU2561.h"
#include "types.h"

struct UnkTransition;
struct UnkTransitionTarget;
void* fn_7100e1cc70(void* self_, u64* outer);
void fn_7100745994(UnkTransition* self, UnkTransitionTarget* target, u32 frames, u32 mode, f32 value);

struct UnkDroppedBillboardPool {
    u32 field_0x0;
    u32 count;
    UnkUnit2560Element* items;

    // The first billboard not in use (null when all are).
    inline UnkUnit2560Element* FirstFree() {
        UnkUnit2560Element* found = nullptr;
        for (u64 i = 0; i < count; ++i) {
            found = &items[i];
            if (!fn_7100744e1c(found))
                break;
            if (i == count - 1)
                return nullptr;
        }
        return found;
    }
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

UnkUnit2560Element* fn_7100e2e588(void* self, UnkDroppedBillboardPool* pool, base::global::CStrId* name,
                                   UnkDroppedBillboardDesc* desc, const f32* pos, u8 flag) {
    UnkUnit2560Element* billboard = pool->FirstFree();
    if (!billboard || fn_7100744e1c(billboard))
        return nullptr;

    fn_7100744d90(billboard);
    billboard->field_0xd8 = 1;
    fn_710074566c(billboard, pos);
    fn_71007456fc(billboard, flag);

    {
        void* manager = BillboardManager();
        u64 nameKey = name->data->string.key;
        u64 effectKey = desc->effectId.data->string.key;
        void* found = fn_7100e1cb50(manager, &nameKey, &effectKey);
        if (found) {
            UnkEffectList* effects = static_cast<UnkEffectList*>(found);
            fn_7100745440(billboard, effects, RandomBelow(effects->count));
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
                          reinterpret_cast<UnkTransitionTarget*>(transitions), frames, 0, desc->transitionValue);
        }
    }

    billboard->placed = true;
    return billboard;
}
