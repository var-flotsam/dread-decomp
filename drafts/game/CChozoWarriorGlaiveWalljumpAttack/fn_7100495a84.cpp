// CChozoWarriorGlaiveWalljumpAttack unit: the attack's event handler. On a kind-1 event it picks the animation
// to play from the event source's hash: the AI's own track (mode 2), or a turn or a jump towards the other actor
// chosen by which side it is on, facing and height. Names and layouts are placeholders.
// Status: builds, 24.5%. Left: the original keeps the chosen direction in general-purpose registers (one
// more saved GPR, two fewer saved FP registers) and does not merge the two band compares into one ccmp.
#include "../../../src/game_5821e4/CAttackDtor.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU1501.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::ReflectedObject;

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

__attribute__((visibility("hidden"))) extern const CVector3D g_unk_71016499a0;
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_71016499ac;
extern const u64 g_unk_71016499b8;  // reached through the GOT
extern const u64 g_unk_71016499c0;  // reached through the GOT
extern const u64 g_unk_71016499c8;  // reached through the GOT
extern const u64 g_unk_71016499d0;  // reached through the GOT

struct UnkGlaiveCharClass_l495a84 : ReflectedObject {
    u8 pad_0x8[0xec];
    f32 field_0xf4;  // half the width of the band the other actor must be in
};

struct UnkGlaiveAI_l495a84 : ReflectedObject {
    u8 pad_0x8[0x8];
    UnkGlaiveCharClass_l495a84* char_class;  // 0x10
};

struct UnkGlaiveHashed_l495a84 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkGlaiveSourceInner_l495a84 {
    u8 pad_0x0[0x38];
    UnkGlaiveHashed_l495a84* field_0x38;
};

struct UnkGlaiveSource_l495a84 {
    u8 pad_0x0[0x10];
    UnkGlaiveSourceInner_l495a84* field_0x10;
};

struct UnkGlaiveEvent_l495a84 {
    s32 kind;
    UnkGlaiveSource_l495a84* source;  // 0x8
};

struct UnkGlaiveAttack_l495a84 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

// The navigation query (vtable g_unk_7101a24b58) handed to the owner's +0x298.
struct UnkGlaiveQuery_l495a84 {
    void** vtable;
    CVector3D dir;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    void Init() {
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        vtable = g_unk_7101a24b58 + 2;
        field_0x30 = 0;
    }
};

// The object when it is of the getter's class (or derives from it), else null.
template <class T>
inline T* AsClass_l495a84(T* object, const base::reflection::CClass* (*get_class)()) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), get_class()) ? object : nullptr;
}

bool fn_7100495a84(UnkGlaiveAttack_l495a84* self, const UnkGlaiveEvent_l495a84* event) {
    if (event->kind != 1)
        return true;
    switch (event->source->field_0x10->field_0x38->hash) {
        // Declared ahead of the case labels: each request keeps a stack slot of its own.
        base::reflection::UnkReflTypeIdArg own_mode;
        base::reflection::UnkReflTypeIdArg own_mask;
        base::reflection::UnkReflTypeIdArg jump_mode;
        base::reflection::UnkReflTypeIdArg jump_mask;
        base::reflection::UnkReflTypeIdArg turn_mode;
        base::reflection::UnkReflTypeIdArg turn_mask;
    case 0x318c3cc91bcee66full: {
        UnkGlaiveAI_l495a84* ai = static_cast<UnkGlaiveAI_l495a84*>(self->owner->field_0x240);
        if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100497f2c()))
            break;
        void* animation = self->owner->field_0x220;
        if (!animation)
            break;
        UnkStrIdOut_b0266 id = fn_710049c59c(ai);
        u64 hash = id.raw.data->Key();
        id.Release();
        own_mode.id = 2;
        own_mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, &own_mode, &g_action_blend_time_default, &g_anim_time_ref_start, &own_mask);
        break;
    }
    case 0xa7859e19ae4a200bull:
    case 0xe02fe4f005addf3full:
    case 0x5301a84e060a8050ull: {
        UnkActor* other = fn_7100d7c990(self->owner);
        UnkGlaiveAI_l495a84* ai = AsClass_l495a84(static_cast<UnkGlaiveAI_l495a84*>(self->owner->field_0x240), fn_7100497f2c);
        if (!ai)
            break;
        UnkGlaiveCharClass_l495a84* char_class = AsClass_l495a84(ai->char_class, fn_7100496fbc);
        if (!other || !char_class)
            break;
        if (!self->owner->field_0x220)
            break;
        const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        f32 fx = m.m[2];
        f32 fy = m.m[6];
        f32 fz = m.m[10];
        CVector3D dir;
        if (other->field_0x44 > self->owner->field_0x44)
            dir = g_unk_71016499a0;
        else
            dir = g_unk_71016499ac;
        bool above = false;
        if (void* movement = other->field_0x208) {
            if (fn_71009e8524(movement)) {
                f32 x = self->owner->field_0x44;
                f32 half = char_class->field_0xf4;
                if (other->field_0x44 >= x - half && other->field_0x44 <= x + half &&
                    other->field_0x54 >= self->owner->field_0x54)
                    above = other->field_0x54 <= self->owner->field_0x54 + 900.0f;
            }
        }
        if (fx * dir.x + fy * dir.y + fz * dir.z > 0.0f) {
            void* animation = self->owner->field_0x220;
            u64 hash = above ? g_unk_71016499b8 : g_unk_71016499c0;
            jump_mode.id = 0;
            jump_mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, &jump_mode, &g_action_blend_time_default, &g_anim_time_ref_start, &jump_mask);
        } else {
            if (void* nav = self->owner->field_0x298) {
                UnkGlaiveQuery_l495a84 query;
                query.Init();
                query.dir = dir;
                query.field_0x14 = 1;
                fn_71006f4b0c(nav, &query, 0);
            }
            void* animation = self->owner->field_0x220;
            u64 hash = above ? g_unk_71016499c8 : g_unk_71016499d0;
            turn_mode.id = 0;
            turn_mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, &turn_mode, &g_action_blend_time_default, &g_anim_time_ref_start, &turn_mask);
        }
        break;
    }
    }
    return true;
}
