// CChozoWarriorXChangeWallAttack's unit (tools/tu_map.py): its event handler. On a kind-1 event with a fixed
// id it sends the owner's tracked object a mode-2 request under the AI's id and unhooks the attack's link;
// on a named "attack_walljump_end" event it hands the effect sink a kind-3 block and sends a fixed request.
// Names and layouts are placeholders.
#include "../../../src/game_5821e4/CAttackDtor.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/UnkMatrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkEffectSink;

// Returned in memory (it has a copy constructor).
struct UnkStrIdOut_b0266 {
    UnkAttackStrIdRaw raw;
    UnkStrIdOut_b0266(const UnkStrIdOut_b0266&);

    void Release() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (raw.data && raw.data != &pool->empty) {
                --raw.data->ref_count;
                if (raw.data->ref_count == 0) {
                    StringPool_Release(pool, raw.data);
                    pool = g_string_pool;
                }
            }
            raw.data = &pool->empty;
        }
    }
};

struct UnkWallParams_l480aa8 {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    u8 field_0x18[13];
    u8 pad_0x25[3];
    u8 field_0x28[13];
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkEventInner_l480aa8 {
    u8 pad_0x0[0x38];
    base::global::CStrId name;  // 0x38
};

struct UnkEventData_l480aa8 {
    u8 pad_0x0[0x10];
    UnkEventInner_l480aa8* field_0x10;
};

struct UnkEvent_l480aa8 {
    u32 kind;
    u8 pad_0x4[4];
    UnkEventData_l480aa8* field_0x8;
};

struct UnkOwner_l480aa8 {
    u8 pad_0x0[0x38];
    UnkMatrix44 field_0x38;
    u8 pad_0x78[0x1a0];
    UnkEffectSink* field_0x218;
    void* field_0x220;
    u8 pad_0x228[0x18];
    ReflectedObject* field_0x240;
};
static_assert(__builtin_offsetof(UnkOwner_l480aa8, field_0x218) == 0x218, "UnkOwner_l480aa8 layout");

struct UnkChangeWallAttack_l480aa8 {
    u8 pad_0x0[0x8];
    UnkOwner_l480aa8* owner;
    u8 pad_0x10[0x38];
    u8 link[0x18];             // 0x48
    WeakHandle* field_0x60;
};

static inline bool IsChozoWarrior_l480aa8(ReflectedObject* ai) {
    return fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100497f2c());
}

bool fn_7100480aa8(UnkChangeWallAttack_l480aa8* self, const UnkEvent_l480aa8* event) {
    // Declared past a goto (no lifetime markers), so each keeps its own slot.
    goto start;
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
start:
    if (event->kind == 1) {
        UnkEventInner_l480aa8* inner = event->field_0x8->field_0x10;
        if (inner->name.data->Key() == 0x318c3cc91bcee66f) {
            ReflectedObject* ai = self->owner->field_0x240;
            if (ai == nullptr)
                return true;
            ReflectedObject* warrior = IsChozoWarrior_l480aa8(ai) ? ai : nullptr;
            if (warrior) {
                if (void* target = self->owner->field_0x220) {
                    UnkStrIdOut_b0266 id = fn_710049c59c(warrior);
                    u64 hash = id.raw.data->Key();
                    id.Release();
                    mode.id = 2;
                    mask.id = UnkAll_SpitSend().value;
                    CAnimationComponent_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, &mode, &g_unk_710164b958,
                                                          &g_unk_7172769740, &mask);
                    if (WeakHandle* handle = self->field_0x60) {
                        if (handle->target)
                            fn_710117b3f0(handle->target, self->link);
                        ResetRef(&self->field_0x60);
                    }
                    return false;
                }
            }
        } else {
            ++inner->name.data->reads;
            if (inner->name.data != &g_string_pool->empty &&
                CRntString_Contains(&inner->name.data->string, "attack_walljump_end")) {
                UnkEffectSink* sink = self->owner->field_0x218;
                ReflectedObject* ai = self->owner->field_0x240;
                ReflectedObject* warrior = ai && IsChozoWarrior_l480aa8(ai) ? ai : nullptr;
                if (sink == nullptr || warrior == nullptr)
                    return true;
                {
                    if (void* target = self->owner->field_0x220) {
                        UnkWallParams_l480aa8 params;
                        params.field_0xc = 0;
                        params.field_0x14 = 0;
                        __builtin_memset(params.field_0x18, 0, 13);
                        __builtin_memset(params.field_0x28, 0, 13);
                        params.vtable = g_unk_7101a2e208 + 2;
                        params.field_0x3d = 0;
                        params.field_0x38 = 3;
                        fn_71010c7e6c(sink, &params, 1);
                        const UnkMatrix44& m = fn_710002614c(&self->owner->field_0x38);
                        fn_710049c2f4(warrior, m.m[2]);
                        base::reflection::UnkReflTypeIdArg end_mode;
                        end_mode.id = 2;
                        base::reflection::UnkReflTypeIdArg end_mask;
                        end_mask.id = UnkAll_SpitSend().value;
                        CAnimationComponent_SendActionToTrack(target, 0x5608a6bc2d9bf7b1, 0xf4061ff25a2163d6, &end_mode,
                                                              &g_unk_710164b958, &g_unk_7172769740, &end_mask);
                        return false;
                    }
                }
            }
        }
    }
    return true;
}
