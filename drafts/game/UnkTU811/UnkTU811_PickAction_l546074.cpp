// UnkTU811 (CEmmyAIComponent's unit): picks the E.M.M.I.'s next search action from the movement's direction
// (or a fixed one while it stands on a special cell) and plays it on the animation's main track when the AI
// lets it. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/CEmmyMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU39.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// CEmmyAIComponent's class, which its getter (fn_710053b934, in this unit) builds and returns.
extern base::reflection::CClass g_unk_71726e2950 __attribute__((visibility("hidden")));

// The search actions by direction index: plain and turned (the second of each pair), for the ground, the
// ceiling and the walls.
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e00[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e18[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e30[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e48[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e60[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e78[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e90[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649ea8[3];

struct UnkEmmyComponent_l545c8c;
struct UnkInlineString_l545c8c;

static const u64 kMainTrack = 0xf4061ff25a2163d6;

struct UnkEmmyDirection_l546074 {
    u8 pad_0x0[0xfc];
    u8 field_0xfc[4];  // 0xfc
};

struct UnkEmmyMovement_l546074 {
    void** vtable;
    u8 pad_0x8[0x8e8 - 0x8];
    UnkEmmyDirection_l546074 direction;  // 0x8e8

    base::math::Vector3 vf_0x280() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkEmmyMovement_l546074*)>(vtable[0x280 / 8])(this);
    }
    UnkNavMeshCell* vf_0x2d0() {
        return reinterpret_cast<UnkNavMeshCell* (*)(UnkEmmyMovement_l546074*)>(vtable[0x2d0 / 8])(this);
    }
    UnkEmmyMovement* Movement() { return reinterpret_cast<UnkEmmyMovement*>(this); }
};

struct UnkEmmyAI_l546074 {
    u8 pad_0x0[0x29418];
    u8 timer[0x29f26 - 0x29418];  // 0x29418
    bool stunned;                 // 0x29f26
};

struct UnkEmmyOwner_l546074 {
    u8 pad_0x0[0x1f0];
    void* movement;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    void* ai;  // 0x240
};

struct UnkSearchFlags_l546074 {
    bool ignoring;  // 0x0
    bool turning;   // 0x1
    bool playing;   // 0x2
};

struct UnkEmmyComponent_l546074 {
    u8 pad_0x0[0x30];
    UnkEmmyOwner_l546074* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    u64 action;  // 0x146c8
    u8 pad_0x146d0[0x2a60d - 0x146d0];
    UnkSearchFlags_l546074 search;  // 0x2a60d
};

bool fn_71005464d0(UnkEmmyComponent_l546074* self);
void fn_710054667c(UnkEmmyComponent_l546074* self, u32 state);

static inline UnkEmmyMovement_l546074* AsMovement(void* component) {
    base::reflection::ReflectedObject* object = static_cast<base::reflection::ReflectedObject*>(component);
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_710057134c()) ? reinterpret_cast<UnkEmmyMovement_l546074*>(object) : nullptr;
}

static inline UnkEmmyAI_l546074* AsEmmyAI(void* component) {
    base::reflection::ReflectedObject* object = static_cast<base::reflection::ReflectedObject*>(component);
    if (!object)
        return nullptr;
    const base::reflection::CType* type = object->refl_GetDynamicClass();
    fn_710053b934();
    return fn_710009d50c(type, &g_unk_71726e2950) ? reinterpret_cast<UnkEmmyAI_l546074*>(object) : nullptr;
}

// The id's key, counting the read.
static inline s64 CountedKey(const CStrId& id) {
    ++id.data->reads;
    return id.data->string.key;
}

bool fn_7100546074(UnkEmmyComponent_l545c8c* component, UnkInlineString_l545c8c* name, bool* chase) {
    UnkEmmyComponent_l546074* self = reinterpret_cast<UnkEmmyComponent_l546074*>(component);
    UnkSearchFlags_l546074& search = self->search;
    u64& action = self->action;
    UnkEmmyMovement_l546074* movement = AsMovement(self->owner->movement);
    u32 kind = fn_71010cc3a4(movement);
    UnkEmmyDirection_l546074* direction = kind == 1 ? &movement->direction : nullptr;
    UnkAnimationComponent* animation = self->owner->animation;
    bool ok;

    UnkNavMeshCell* cell = movement->vf_0x2d0();
    if (cell && fn_71002b005c(cell)) {
        action = 0x40f27c5994da9e04;
        ok = true;
    } else {
        base::math::CVector2D flat;
        base::math::Vector3 pos = movement->vf_0x280();
        fn_710007b430(&flat, reinterpret_cast<const base::math::CVector3D*>(&pos));
        s32 index = fn_71005717d4(movement->Movement(), &flat);
        if (kind == 1 && !*chase)
            index = fn_71005717d4(movement->Movement(), direction->field_0xfc);
        bool turned = fn_71005464d0(self);

        const CStrId& searching = *reinterpret_cast<const CStrId*>(g_unk_71726df1a0);
        s64 key = CountedKey(searching);
        if (reinterpret_cast<CRntString*>(name)->key != key) {
            if (search.ignoring) {
                if (turned)
                    action = g_unk_7101649e78[index];
                else
                    action = g_unk_7101649e60[index];
            } else {
                if (turned)
                    action = g_unk_7101649ea8[index];
                else
                    action = g_unk_7101649e90[index];
            }
            ok = true;
        } else {
            CStrId current = *fn_7101177ae8(animation, kMainTrack);
            s64 current_key = current.data->string.key;
            ok = true;
            if (current_key == StringCrc64("groundwalk_to_search", 20) || current_key == StringCrc64("ceilingwalk_to_search", 21) ||
                current_key == StringCrc64("ceilingwalk_to_search", 21)) {
                ok = fn_71011782ec(animation, kMainTrack);
                if (!ok)
                    search.turning = true;
            }
            const u64* table;
            if (search.ignoring || search.turning)
                table = turned ? g_unk_7101649e18 : g_unk_7101649e00;
            else
                table = turned ? g_unk_7101649e48 : g_unk_7101649e30;
            action = table[index];
        }
    }

    UnkEmmyAI_l546074* ai = AsEmmyAI(self->owner->ai);
    if (ai && !fn_710002fb70(ai->timer) && !ai->stunned && ok) {
        u64 next = action;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 0;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::reflection::refl_GetEnumNot8<0x7101d57cb8, 0x7101d57cc8>();
        if (CAnimationComponent_SendActionToTrack(animation, next, kMainTrack, &mode, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask)) {
            search.playing = true;
            search.ignoring = search.turning = false;
        } else {
            search.playing = false;
            action = -1;
        }
    }
    fn_710054667c(self, 2);
    *chase = ok;
    return ok;
}
