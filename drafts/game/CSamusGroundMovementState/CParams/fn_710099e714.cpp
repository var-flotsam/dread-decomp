// CSamusGroundMovementState::CParams' unit (tools/tu_map.py): the parkour step for a distance. The
// close, then the near (which also adds the aim component's value), then the plain
// CCharClassTweakParkourActionTrack fills in the track params, the first two only within their thresholds
// in the player-movement tunable; the params then go on as in the parkour fall step (fn_710099ee20).
// Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "types.h"

extern ActionBlendTime g_action_blend_time_default;

struct UnkGroundTrackTime_l99 {
    u64 key;
    u64 time;
};
struct UnkGroundTrackBlend_l99 {
    u32 a, b, c;
};

struct UnkGroundTrackParams_l99 {
    s64 id;
    UnkGroundTrackTime_l99 time;
    UnkGroundTrackBlend_l99 blend;
    u32 flags;
    u32 mask;

    UnkGroundTrackParams_l99(UnkGroundTrackTime_l99 time_, UnkGroundTrackBlend_l99 blend_, u32 mask_)
        : id(-1), time(time_), blend(blend_), flags(0), mask(mask_) {}
    UnkGroundTrackParams_l99()
        : UnkGroundTrackParams_l99(reinterpret_cast<const UnkGroundTrackTime_l99&>(g_action_blend_time_default),
                                   reinterpret_cast<const UnkGroundTrackBlend_l99&>(g_anim_time_ref_start),
                                   base::reflection::refl_GetEnumNot8<0x7101d57cb8, 0x7101d57cc8>()) {}
};

// The record a track query resolves; slot 0x18 fills in track params.
struct UnkGroundTrackRecord_l99 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkGroundTrackParams_l99* params);
};

// The reflected params base (vtable g_unk_7101a22cb8) holding the track params.
struct UnkGroundParamsBase_l99 {
    void* vtable = g_unk_7101a22cb8 + 2;
    UnkGroundTrackParams_l99 params;  // 0x8
};

// The parkour request (vtable g_unk_7101a22d18).
struct UnkGroundParkourRequest_l99 : UnkGroundParamsBase_l99 {
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;

    UnkGroundParkourRequest_l99() {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x40 = 0;
        field_0x44 = 0;
        vtable = g_unk_7101a22d18 + 2;
    }
};

struct UnkGroundAimHolder_l99 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* aim;  // 0x10
};

struct UnkGroundAimComponent_l99 {
    u8 pad_0x0[0x94];
    f32 field_0x94;
};

struct UnkGroundOwner_l99 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkGroundAimHolder_l99* aim_holder;  // 0x2b0
};

struct UnkGroundTargetMode_l99 {
    u8 pad_0x0[0x10];
    s32 mode;
};

struct UnkGroundTarget_l99 {
    u8 pad_0x0[0x10];
    UnkGroundTargetMode_l99* mode;  // 0x10
};

struct UnkGroundState_l99 {
    void* vtable;
    UnkGroundTarget_l99* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkGroundOwner_l99* owner;  // 0x30
};

void fn_71003529d4(UnkGroundAimHolder_l99* self, f32 value);

namespace base::reflection {
struct UnkTunable;
}
extern base::reflection::UnkTunable g_unk_7172a03d80;  // CTunablePlayerMovement's

struct UnkPlayerMovementTunable_l99e714 {
    u8 pad_0x0[0x4c];
    f32 parkour_close;  // 0x4c
    f32 parkour_near;   // 0x50
};

static inline const UnkPlayerMovementTunable_l99e714& PlayerMovementTunable() {
    return reinterpret_cast<const UnkPlayerMovementTunable_l99e714&>(g_unk_7172a03d80);
}

inline UnkGroundTrackRecord_l99* FindTrack_l99e714(UnkGroundState_l99* self, const base::reflection::CClass* cls) {
    UnkTrackQuery query = {cls, nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &query);
    return reinterpret_cast<UnkGroundTrackRecord_l99*>(query.result);
}

inline void AddAim_l99e714(UnkGroundState_l99* self) {
    UnkGroundAimHolder_l99* holder = self->owner->aim_holder;
    base::reflection::ReflectedObject* object = holder->aim;
    auto* aim = reinterpret_cast<UnkGroundAimComponent_l99*>(
        fn_710009d50c(object->refl_GetDynamicClass(), fn_7100359cb0()) ? object : nullptr);
    fn_71003529d4(holder, aim->field_0x94);
}

void fn_710099e714(UnkGroundState_l99* self, f32 distance) {
    UnkGroundTrackParams_l99 params;
    const UnkPlayerMovementTunable_l99e714& tunable = PlayerMovementTunable();
    if (tunable.parkour_close >= distance) {
        if (UnkGroundTrackRecord_l99* record = FindTrack_l99e714(self, fn_7100c5e128()))
            record->vf_0x18(&params);
    }
    if (params.id == -1 && tunable.parkour_near >= distance) {
        if (UnkGroundTrackRecord_l99* record = FindTrack_l99e714(self, fn_7100c5e6c8())) {
            record->vf_0x18(&params);
            AddAim_l99e714(self);
        }
    }
    if (params.id == -1) {
        if (UnkGroundTrackRecord_l99* record = FindTrack_l99e714(self, fn_7100d32498()))
            record->vf_0x18(&params);
        if (params.id == -1)
            return;
    }
    if (fn_710117ae38(self->owner->animation, params.id, false))
        params.flags |= 2;
    if (params.id == -1)
        return;

    UnkGroundTargetMode_l99* mode = self->target->mode;
    if (mode && mode->mode == 2) {
        CAnimationComponent_SendActionRequestRecordToTrack(reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                      reinterpret_cast<const UnkRequest_7101176ea8*>(&params), 0xf4061ff25a2163d6);
        return;
    }
    UnkGroundParkourRequest_l99 req;
    req.params = params;
    fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->target), reinterpret_cast<UnkAirRequest_B71a6*>(&req));
}
