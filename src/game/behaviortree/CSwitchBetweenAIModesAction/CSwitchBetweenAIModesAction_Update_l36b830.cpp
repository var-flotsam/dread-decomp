// behaviortree::CSwitchBetweenAIModesAction's unit: updates the node. It is done once the animation component
// has the prefix to add or the AI reports it; until then it starts the mode change animation (the turning one when the
// target is behind) and tells the owner's navigation and movement which way it turns.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game/nn/time.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

struct UnkAnimComponent_ovb0009;

struct UnkModesAI_l36b830 {
    void** vtable;
    // Whether the AI is in the mode.
    bool vf_0x608(u32 mode) {
        return reinterpret_cast<bool (*)(UnkModesAI_l36b830*, u32)>(vtable[0x608 / 8])(this, mode);
    }
};

struct UnkSwitchModes_l36b830 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x18];
    CStrId sTurnAnim;  // 0x38
    u8 pad_0x40[0x8];
    u32 ePrefixToAdd;            // 0x48
    u32 ePrefixToRemove;         // 0x4c
    u32 eStatusIfCantSetAction;  // 0x50
    u8 pad_0x54[0x14];
    bool anim_started;  // 0x68
    bool anim_ended;
    bool anim_interrupted;
    bool bWaitUntilActionEnds;
    CStrId change_anim;  // 0x70
    bool bSetAction;
    bool bMaintainFrame;
    bool prefixes_applied;  // 0x7a
    u8 pad_0x7b[5];
    UnkModesAI_l36b830* ai;  // 0x80
    void* animation;          // 0x88
    bool in_smart_link;       // 0x90
};
static_assert(__builtin_offsetof(UnkSwitchModes_l36b830, in_smart_link) == 0x90, "layout");

// An animation of the owner's character class, with the tracks it holds.
struct UnkAnimEntry_l36b830 {
    u8 pad_0x0[0x170];
    u8 tracks[8];  // 0x170

    // Whether it has a track of the class.
    bool HasTrack(const base::reflection::CClass* cls) { return fn_710006ba58(tracks, cls); }
};

// The block the owner's navigation takes (vtable g_unk_7101a24b58): the direction to face.
struct UnkTurnQuery_l36b830 {
    void** vtable;
    CVector3D dir;  // 0x8
    bool has_dir;
    u8 pad_0x15[7];
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34

    void Set(const CVector3D& way) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = false;
        kind = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
        dir = way;
        has_dir = true;
    }
};

template <class T>
struct UnkOpt_l36b830 {
    T value;
    bool has;
};

// The block the owner's movement takes (vtable g_unk_7101a24b80): the direction to look.
struct UnkViewQuery_l36b830 {
    void** vtable;
    UnkOpt_l36b830<u32> field_0x8;
    UnkOpt_l36b830<f32> field_0x10;
    UnkOpt_l36b830<CVector3D> dir;  // 0x18
    UnkOpt_l36b830<CVector3D> field_0x28;
    u32 kind;  // 0x38

    void Set(const CVector3D& way) {
        vtable = g_unk_7101a24b80 + 2;
        field_0x8.has = false;
        field_0x10.has = false;
        kind = 0;
        field_0x28.value.x = 0.0f;
        field_0x28.value.y = 0.0f;
        field_0x28.value.z = 0.0f;
        field_0x28.has = false;
        dir.value = way;
        dir.has = true;
    }
};

inline CVector3D Position_l36b830(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

inline bool FacesRight_l36b830(const UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38)).m[2] > 0.0f;
}

inline bool IsSet_l36b830(const CStrId& id) {
    return id.data != &g_string_pool->empty;
}

// Whether the track `track` would take the action `id`, with the flags by value.
inline bool CanSend_l36b830(void* animation, u64 track, u64 id, UnkFlags_7101176ea8 flags) {
    return fn_7101178394(static_cast<UnkAnimComponent_ovb0009*>(animation), track, reinterpret_cast<void*>(id),
                         &flags.value);
}

u32 fn_710036b830(UnkSwitchModes_l36b830* self) {
    using namespace base::math;
    const u64 body = 0xf4061ff25a2163d6;
    if (self->in_smart_link)
        return 6;
    if (!IsSet_l36b830(self->change_anim) ||
        (self->animation && self->ePrefixToAdd &&
         fn_7101178e6c(static_cast<UnkTakumakuComponent*>(self->animation), self->ePrefixToAdd)))
        return 5;
    if (self->ai && self->ai->vf_0x608(self->ePrefixToAdd))
        return 2;
    if (!self->anim_started) {
        if (IsSet_l36b830(self->sTurnAnim)) {
            UnkActor* target = fn_7100d7c990(self->owner);
            CVector3D dir = Normalized(Position_l36b830(target) - Position_l36b830(self->owner));
            CVector3D facing = {FacesRight_l36b830(self->owner) ? 1.0f : -1.0f, 0.0f, 0.0f};
            f32 ahead = Dot(dir, facing);
            bool turning = fn_710117b348(static_cast<UnkAnimationComponent*>(self->animation), fn_7100d2b3a8());
            if (!turning && ahead < 0.0f)
                self->change_anim = self->sTurnAnim;
        }
        if (!CanSend_l36b830(self->animation, body, self->change_anim.data->Key(), 0))
            return self->eStatusIfCantSetAction;
        if (!UnkSendAction(self->animation, self->change_anim.data->Key(), body, 0, base::global::timeline::AllLayers().bits))
            return self->eStatusIfCantSetAction;
        self->anim_started = true;
        if (self->animation) {
            void* navigation = self->owner->field_0x298;
            void* movement = self->owner->field_0x218;
            auto* entry = static_cast<UnkAnimEntry_l36b830*>(
                fn_7101176d34(static_cast<UnkStruct_7101176ea8*>(self->animation),
                              reinterpret_cast<void*>(self->change_anim.data->Key())));
            if (entry && entry->HasTrack(fn_7100d2b3a8())) {
                CVector3D way = {FacesRight_l36b830(self->owner) ? -1.0f : 1.0f, 0.0f, 0.0f};
                if (navigation) {
                    UnkTurnQuery_l36b830 query;
                    query.Set(way);
                    fn_71006f4b0c(navigation, &query, 1);
                }
                if (movement) {
                    UnkViewQuery_l36b830 query;
                    query.Set(way);
                    fn_71010c7e6c(static_cast<UnkEffectSink*>(movement), &query, 0);
                }
            }
        }
    }
    if (self->anim_interrupted) {
        self->anim_ended = true;
        self->anim_interrupted = false;
        if (!self->prefixes_applied) {
            if (self->animation) {
                if (self->ePrefixToRemove)
                    fn_7101178e08(static_cast<UnkActorTarget*>(self->animation), self->ePrefixToRemove, false, false, -1.0f);
                if (self->ePrefixToAdd)
                    fn_710117662c(static_cast<UnkActorTarget*>(self->animation), self->ePrefixToAdd, 0, self->bSetAction,
                                  self->bMaintainFrame, -1.0f);
            }
            self->prefixes_applied = true;
        }
    }
    if (!self->bWaitUntilActionEnds)
        return 5;
    return self->anim_ended ? 5 : 2;
}
