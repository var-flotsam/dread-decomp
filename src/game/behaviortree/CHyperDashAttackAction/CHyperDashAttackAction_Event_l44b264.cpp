// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): the node's event handler. On one
// of two animation events, turns the owner toward its target when it does not face it already and plays the
// turn action; on a third event moves to state 2. Returns true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;

struct UnkDashEventId_l44b264 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkDashEventInner_l44b264 {
    u8 pad_0x0[0x38];
    UnkDashEventId_l44b264* field_0x38;
};

struct UnkDashEventSource_l44b264 {
    u8 pad_0x0[0x10];
    UnkDashEventInner_l44b264* field_0x10;
};

struct UnkDashEvent_l44b264 {
    s32 kind;
    UnkDashEventSource_l44b264* source;  // 0x8
};

// The block sent to the owner's +0x298 to turn it (vtable g_unk_7101a24b58).
struct UnkDashTurnQuery_l44b264 {
    void** vtable;
    CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    void Set(const CVector3D& dir) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x8 = dir;
        field_0x14 = 1;
    }
};

struct UnkHyperDashAction_l44b264 {
    u8 pad_0x0[0x18];
    UnkActor* actor;
    u8 pad_0x20[0x6c - 0x20];
    u32 state;
};

inline CVector3D Facing_l44b264(UnkActor* actor) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

inline f32 Dot_l44b264(const CVector3D& a, const CVector3D& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

bool fn_710044b264(UnkHyperDashAction_l44b264* self, const UnkDashEvent_l44b264* event) {
    if (event->kind == 1) {
        UnkDashEventInner_l44b264* inner = event->source->field_0x10;
        u64 hash = inner->field_0x38->hash;
        if (hash == 0xd895e97b02768a14 || hash == 0xb6437005e0c512cf) {
            UnkActor* target = fn_7100d7c990(self->actor);
            CVector3D dir;
            dir.x = target->field_0x44 >= self->actor->field_0x44 ? 1.0f : -1.0f;
            dir.y = 0.0f;
            dir.z = 0.0f;
            if (Dot_l44b264(dir, Facing_l44b264(self->actor)) <= 0.9f) {
                UnkDashTurnQuery_l44b264 query;
                query.Set(dir);
                fn_71006f4b0c(self->actor->field_0x298, &query, 0);
                void* track = self->actor->field_0x220;
                base::reflection::UnkReflTypeIdArg mode;
                mode.id = 1;
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(track, 0x32047b5bb229eac5, 0xf4061ff25a2163d6, &mode,
                                                      &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
            }
        }
        if (inner->field_0x38->hash == 0xd0b14e7bc107b112)
            self->state = 2;
    }
    return true;
}
