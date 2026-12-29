// UnkTU811 (CEmmyAIComponent's unit): picks the E.M.M.I.'s next search action from the movement's direction
// (or a fixed one on a special cell) and plays it on the animation's main track when the AI lets it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
#include "game/UnkActionSend.h"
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

// The search actions by direction index, in pairs (plain, turned).
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e00[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e18[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e30[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e48[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e60[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e78[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649e90[3];
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649ea8[3];

struct UnkInlineString_l545c8c;
struct UnkEmmyOwner_l545c8c;

struct UnkEmmyComponent_l545c8c {
    u8 pad_0x0[0x30];
    UnkEmmyOwner_l545c8c* owner;  // 0x30
    u8 pad_0x38[0x2a60c - 0x38];
    bool requested;  // 0x2a60c
    bool ignoring;  // 0x2a60d
};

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

// The component's flags from `ignoring` (0x2a60d) on.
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
};

struct UnkEmmyAI_l5464d0;
bool fn_71005464d0(UnkEmmyAI_l5464d0* self);
void fn_710054667c(char* self, u32 on);

inline UnkEmmyMovement_l546074* AsMovement_l546074(void* component) {
    base::reflection::ReflectedObject* object = static_cast<base::reflection::ReflectedObject*>(component);
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_710057134c())
               ? reinterpret_cast<UnkEmmyMovement_l546074*>(object)
               : nullptr;
}

inline UnkEmmyAI_l546074* AsEmmyAI_l546074(void* component) {
    base::reflection::ReflectedObject* object = static_cast<base::reflection::ReflectedObject*>(component);
    if (!object)
        return nullptr;
    const base::reflection::CType* type = object->refl_GetDynamicClass();
    fn_710053b934();
    return fn_710009d50c(type, &g_unk_71726e2950) ? reinterpret_cast<UnkEmmyAI_l546074*>(object) : nullptr;
}

// Whether `string` spells `id`, counting the read of the id.
inline bool Spells_l546074(const CRntString& string, const CStrId& id) {
    ++id.data->reads;
    return string.key == id.data->string.key;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100546074(UnkEmmyComponent_l545c8c* component, UnkInlineString_l545c8c* name, bool* chase) {
    UnkEmmyComponent_l546074* self = reinterpret_cast<UnkEmmyComponent_l546074*>(component);
    UnkSearchFlags_l546074& search = reinterpret_cast<UnkSearchFlags_l546074&>(component->ignoring);
    u64& action = self->action;
    UnkEmmyMovement_l546074* movement = AsMovement_l546074(self->owner->movement);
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
        s32 found = fn_71005717d4(movement->Movement(), &flat);
        if (kind == 1 && !*chase)
            found = fn_71005717d4(movement->Movement(), direction->field_0xfc);
        s64 index = found;
        bool turned = fn_71005464d0(reinterpret_cast<UnkEmmyAI_l5464d0*>(self));

        const CStrId& searching = *reinterpret_cast<const CStrId*>(g_unk_71726df1a0);
        if (Spells_l546074(*reinterpret_cast<CRntString*>(name), searching)) {
            CStrId current = *fn_7101177ae8(animation, 0xf4061ff25a2163d6);
            u64 current_key = current.data->string.key;
            ok = true;
            if (current_key == StringCrc64("groundwalk_to_search", 20) ||
                current_key == StringCrc64("ceilingwalk_to_search", 21) ||
                current_key == StringCrc64("ceilingwalk_to_search", 21)) {
                if (!fn_71011782ec(animation, 0xf4061ff25a2163d6)) {
                    search.turning = true;
                    ok = false;
                }
            }
            const u64* mirrored;
            const u64* plain;
            if (search.ignoring || search.turning) {
                plain = g_unk_7101649e00;
                mirrored = g_unk_7101649e18;
            } else {
                plain = g_unk_7101649e30;
                mirrored = g_unk_7101649e48;
            }
            action = (turned ? mirrored : plain)[index];
        } else {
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
        }
    }

    UnkEmmyAI_l546074* ai = AsEmmyAI_l546074(self->owner->ai);
    if (ai && !fn_710002fb70(ai->timer) && !ai->stunned && ok) {
        if (UnkSendAction(animation, action, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits)) {
            search.playing = true;
            search.ignoring = search.turning = false;
        } else {
            search.playing = false;
            action = -1;
        }
    }
    fn_710054667c(reinterpret_cast<char*>(self), 2);
    *chase = ok;
    return ok;
}
