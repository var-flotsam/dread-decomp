// Unit 1102 (tools/tu_map.py, hint CXParasiteAIComponent): the X parasite component's start. It registers with
// the game manager, levels and turns the owner, publishes its values in the blackboard, shows or hides the owner
// by state and starts its animation at a random frame.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>
#include <new>

#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CFXComponent.h"
#include "game/CXParasiteAIComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkGameManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTypedValue.h"
#include "game/UnkXParasiteAI.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::UnkReflTypeIdArg;
using base::reflection::ValueType;

u32 XParasiteAI_PickWeightedChoice(UnkXParasiteAI* self);
void fn_71006e75e8(UnkXParasiteAI* self, bool on);

extern UnkSpawnGroupKey g_unk_717270b8b0 __attribute__((visibility("hidden")));
extern UnkPropertyName g_unk_717270b8c8 __attribute__((visibility("hidden")));
extern UnkPropertyName g_unk_717270b8d0 __attribute__((visibility("hidden")));
extern UnkPropertyName g_unk_717270b8d8 __attribute__((visibility("hidden")));

static const u64 kTrack = 0xf4061ff25a2163d6;

struct UnkXParasiteKeyed_8208 {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

// The component's definition (+0x146c8) and the two values copied from it, which UnkXParasiteAI does not
// have yet.
struct UnkXParasiteDefinition_l6e6ee0 {
    u8 pad_0x0[0x530];
    f32 field_0x530;
    f32 field_0x534;
    f32 field_0x538;
    f32 field_0x53c;
};

struct UnkXParasiteDefined_l6e6ee0 {
    u8 pad_0x0[0x146c8];
    UnkXParasiteDefinition_l6e6ee0* definition;  // 0x146c8
    u8 pad_0x146d0[0x8];
    f32 field_0x146d8;
    f32 field_0x146dc;
};

static inline UnkXParasiteDefined_l6e6ee0* Defined(UnkXParasiteAI* self) {
    return reinterpret_cast<UnkXParasiteDefined_l6e6ee0*>(self);
}

// The owner's animation component (+0x220): its current animation's id at +0x2b8.
struct UnkXParasiteAnim_l6e6ee0 {
    u8 pad_0x0[0x2b8];
    CStrId current;  // 0x2b8
};

struct UnkXParasiteAnimEntry_l6e6ee0 {
    u8 pad_0x0[0x24];
    s32 frames;  // 0x24
};

struct UnkXParasiteOwner_l6e6ee0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkXParasiteAnim_l6e6ee0* animation;  // 0x220
    UnkXParasiteHolder* model;            // 0x228
    u8 pad_0x230[0x50];
    void* parts;  // 0x280
    u8 pad_0x288[0x18];
    u64 id;  // 0x2a0
    u8 pad_0x2a8[0x108];
    bool moved;  // 0x3b0
    u8 pad_0x3b1[0xf];
    bool turned;  // 0x3c0

    void SetHeight(f32 z) {
        xform.m[2][3] = z;
        moved = true;
    }
    void SetAngle(const base::math::Vector3& angle) {
        xform.SetAngle(angle);
        turned = true;
    }
};
static_assert(__builtin_offsetof(UnkXParasiteOwner_l6e6ee0, id) == 0x2a0, "layout");
static_assert(__builtin_offsetof(UnkXParasiteOwner_l6e6ee0, turned) == 0x3c0, "layout");

static inline UnkXParasiteOwner_l6e6ee0* Owner(UnkXParasiteAI* self) {
    return reinterpret_cast<UnkXParasiteOwner_l6e6ee0*>(self->owner);
}

// The player's list of parasites' ids (+0x2b0), full at 32.
struct UnkXParasiteIdList_l6e6ee0 {
    u8 pad_0x0[0x848];
    base::UnkCountedArray<u64, 32> ids;  // 0x848

    void Add(const u64& id) {
        const u32 count = ids.count;
        if (count == 32)
            return;
        new (&ids.begin()[count]) u64(id);
        ids.count = count + 1;
    }
};

struct UnkXParasitePlayer_l6e6ee0 {
    u8 pad_0x0[0x2b0];
    UnkXParasiteIdList_l6e6ee0* list;  // 0x2b0
};

struct UnkXParasitePart_l6e6ee0 {
    u8 pad_0x0[0xb];
    u8 id;  // 0xb
};

// Stores `value` under `name` in the component's section of its blackboard, unless the blackboard is locked.
template <class T>
static inline void Publish(CBlackboard* blackboard, UnkPropertyName* name, T* value) {
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, g_unk_71726b7cb8)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = ValueType<T>();
            v.value = value;
            fn_7100332c80(section, name, &v);
        }
    }
}

static inline void PublishFloat(CBlackboard* blackboard, UnkPropertyName* name, f32 value) {
    Publish(blackboard, name, &value);
}

static inline f32 Random01() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }

static inline f32 RandomRange(f32 lo, f32 hi) { return Random01() * (hi - lo) + lo; }

// The time of a frame on an animation's clock.
static inline AnimTimeRef AtFrame(f32 frame) { return {kAnimTimeAbsolute, kAnimTimeFrames, frame}; }

// Turns the owner's part for the state off, except in state 4.
static inline void HidePart(UnkXParasiteAI* self) {
    if (self->field_0x14724 == 4)
        return;
    void* parts = Owner(self)->parts;
    if (!parts)
        return;
    UnkPart* part = fn_7101152b90(static_cast<UnkWorld*>(parts), g_unk_717270b910[0]->key);
    if (part && fn_710114e668(static_cast<UnkObject*>(parts), reinterpret_cast<UnkXParasitePart_l6e6ee0*>(part)->id)) {
        fn_7100146e60(reinterpret_cast<UnkSwitchObject*>(part), false);
        fn_710115596c(static_cast<UnkRinkaControl_ruc*>(parts), part);
    }
}

// CLEANUP(steering): barrier: keeps the far point's two products in the registers they are given
void fn_71006e6ee0(UnkXParasiteAI* self) {
    fn_7100de9540(g_unk_7101d47310, reinterpret_cast<const CStrId&>(g_unk_717270b8b0),
                  reinterpret_cast<UnkWeakTarget*>(self));
    fn_7100369650(reinterpret_cast<char*>(self));

    Owner(self)->SetHeight(0.0f);
    Owner(self)->SetAngle(base::math::Vector3(0.0f, 1.5707964f, 0.0f));

    if (self->field_0x14724 == 5)
        self->field_0x14724 = XParasiteAI_PickWeightedChoice(self);
    const UnkXParasiteDefinition_l6e6ee0* definition = Defined(self)->definition;
    Defined(self)->field_0x146d8 = definition->field_0x538;
    Defined(self)->field_0x146dc = definition->field_0x53c;

    Publish(&self->blackboard, &g_unk_717270b8d8, &self->field_0x146e8);
    PublishFloat(&self->blackboard, &g_unk_717270b8c8, Defined(self)->definition->field_0x530);
    PublishFloat(&self->blackboard, &g_unk_717270b8d0, Defined(self)->definition->field_0x534);

    // A random point far away on the owner's plane.
    f32 angle = RandomRange(0.0f, 6.2831855f);
    const Transform& xform = Owner(self)->xform;
    CVector3D position = {xform.m[0][3], xform.m[1][3], xform.m[2][3]};
    f32 cosine = cosf(angle);
    f32 sine = sinf(angle);
    CVector3D offset = CVector3D{cosine, sine, 0.0f} * 10000.0f;
#if defined(__aarch64__)
    // Keeps the two products in the registers they are given (one is recoloured otherwise).
    asm("" : "+w"(offset.x), "+w"(offset.y));
#endif
    CVector3D target = position + offset;
    Publish(&self->blackboard, reinterpret_cast<UnkPropertyName*>(g_unk_717270b870), &target);

    if (self->state == 8 || (self->state == 0 && self->field_0x14798 && self->field_0x14798->target)) {
        if (UnkXParasiteHolder* model = Owner(self)->model) {
            UnkXParasiteShape* shape = model->shape;
            if (shape->field_0x11c)
                shape->field_0x114 = true;
        }
        HidePart(self);
    } else {
        fn_71006e75e8(self, true);
    }

    auto* player = reinterpret_cast<UnkXParasitePlayer_l6e6ee0*>(fn_7100defcd4(g_unk_7101d47310));
    if (player && player->list)
        player->list->Add(Owner(self)->id);

    // Restarts the current animation at a random frame.
    if (UnkXParasiteAnim_l6e6ee0* animation = Owner(self)->animation) {
        u64 key = animation->current.data->Key();
        auto* entry = static_cast<UnkXParasiteAnimEntry_l6e6ee0*>(
            fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(key)));
        if (entry) {
            s32 frames = entry->frames;
            bool playing =
                fn_7101177ae8(reinterpret_cast<UnkAnimationComponent*>(animation), kTrack)->data->Key() == key;
            UnkReflTypeIdArg flags;
            flags.id = playing ? 2 : 0;
            AnimTimeRef start = AtFrame(frames ? (rand() & 0x7fff) % frames : 0);
            UnkReflTypeIdArg layers;
            layers.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, key, kTrack, &flags, &g_action_blend_time_default, &start,
                                                  &layers);
        }
    }
}
