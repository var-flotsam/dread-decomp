// CFulmiteBellyMineAIComponent unit: the mine's update after the base one. It arms once the owner has stayed
// still for a moment, runs the pending requests, paces the beeps by the fuse, warns the timeline near the end,
// tints the model and checks whether to blow up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/IsNear.h"
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkFulmiteBellyMineAIMembers_0x146c8.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

using base::math::CVector3D;
using base::math::CVector4D;

struct UnkBellyMineKey_b60;
extern UnkBellyMineKey_b60 g_unk_7101649f70;  // reached through the GOT

struct UnkBellyMineAI_l57c914;
struct UnkBellyMineAI_l57d858;
struct UnkFulmiteBellyMine_l57d518;
struct UnkMineAI_l57cd48;
struct UnkMineAI_l57d6f0;
struct UnkMineAI_l57dccc;
struct UnkMineAI3_ovb0132;
void fn_710057cd48(UnkMineAI_l57cd48* self);
void fn_710057dccc(UnkMineAI_l57dccc* self);
void CFulmiteBellyMineAIComponent_PlayOrUpdateSoundVolumeAndPitch(UnkMineAI3_ovb0132* self, f32 volume, f32 pitch);
void fn_710057d040(UnkBellyMineAI_l57c914* self, bool flag);
bool fn_710057d6f0(UnkMineAI_l57d6f0* self);
void fn_710057d858(UnkBellyMineAI_l57d858* self);
void fn_710057d518(UnkFulmiteBellyMine_l57d518* self, f32 distance);

// The mine's tunables.
struct UnkBellyMineDef_l57c914 {
    u8 pad_0x0[0x558];
    f32 warn_time;          // 0x558
    f32 beep_interval_end;  // 0x55c
    f32 beep_interval;      // 0x560
    f32 volume_start;       // 0x564
    f32 volume_end;         // 0x568
    f32 pitch_start;        // 0x56c
    f32 pitch_end;          // 0x570
};

struct UnkBellyMineModel_l57c914 {
    u8 pad_0x0[0x30];
    CVector4D* tint;  // 0x30
};

struct UnkBellyMineMesh_l57c914 {
    u8 pad_0x0[0x14c];
    CVector4D tint;  // 0x14c
    u8 pad_0x15c[0x94];
    UnkBellyMineModel_l57c914* model;  // 0x1f0
};

struct UnkBellyMineNode3_l57c914 {
    u8 pad_0x0[0x48];
    UnkBellyMineMesh_l57c914** mesh;  // 0x48
};

struct UnkBellyMineNode2_l57c914 {
    u8 pad_0x0[0x78];
    UnkBellyMineNode3_l57c914* node;  // 0x78
};

struct UnkBellyMineNode1_l57c914 {
    u8 pad_0x0[0x138];
    UnkBellyMineNode2_l57c914* node;  // 0x138
};

struct UnkBellyMineRender_l57c914 {
    u8 pad_0x0[0x50];
    UnkBellyMineNode1_l57c914* node;  // 0x50
};

struct UnkBellyMineLife_l57c914 {
    u8 pad_0x0[0x70];
    u32 state;  // 0x70: 2 when dead
};

struct UnkBellyMineAI_l57c914 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkFulmiteBellyMineAIMembers_0x146c8 state;  // 0x146c8
};

inline bool IsNearPoint_l57c914(const CVector3D& a, const CVector3D& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y) && IsNear(a.z, b.z);
}

// From `from` to `to` by `t`, clamped to the ends.
static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return (1.0f - t) * from + t * to;
}

void fn_710057c914(UnkBellyMineAI_l57c914* self, f32 dt) {
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    UnkActor* owner = self->owner;
    if (static_cast<UnkBellyMineLife_l57c914*>(owner->field_0x1b8)->state == 2)
        return;
    UnkFulmiteBellyMineAIMembers_0x146c8& state = self->state;

    const CVector3D position = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
    if (IsNearPoint_l57c914(state.position, position)) {
        state.still_time += dt;
        if (state.still_time >= 0.2f && !state.field_0x146fa)
            state.field_0x146fa = true;
    } else {
        state.still_time = 0.0f;
        state.position = position;
    }

    if (state.field_0x146fc)
        fn_710057cd48(reinterpret_cast<UnkMineAI_l57cd48*>(self));
    if (state.field_0x146fb) {
        state.field_0x146fb = false;
        fn_710057dccc(reinterpret_cast<UnkMineAI_l57dccc*>(self));
    }
    if (state.field_0x1470c) {
        state.field_0x1470c = false;
        fn_71010d08d4(state.movement, reinterpret_cast<const UnkMovementVec_71010d08d4*>(state.field_0x14700), true);
    }

    if (state.field_0x146fa) {
        if (!state.field_0x146f8) {
            f32 progress = state.elapsed / state.duration;
            UnkBellyMineDef_l57c914* def = state.field_0x146d0;
            f32 interval = Lerp(def->beep_interval, def->beep_interval_end, progress);
            if (!(state.field_0x14754 >= interval)) {
                state.field_0x14754 += dt;
            } else {
                state.field_0x14754 = 0.0f;
                f32 volume = Lerp(def->volume_start, def->volume_end, progress);
                f32 pitch = Lerp(def->pitch_start, def->pitch_end, progress);
                CFulmiteBellyMineAIComponent_PlayOrUpdateSoundVolumeAndPitch(
                    reinterpret_cast<UnkMineAI3_ovb0132*>(self), volume, pitch);
            }
        }
        state.elapsed += dt;
        if (state.elapsed >= state.duration) {
            state.elapsed = 0.0f;
            fn_710057d040(self, false);
        }
    }

    f32 t = state.elapsed / state.duration;
    f32 glow;
    if (t >= 1.0f)
        glow = 1.0f;
    else if (t < 0.0f)
        glow = 0.0f;
    else
        glow = t + (1.0f - t) * 0.0f;

    if (state.duration - state.elapsed < state.field_0x146d0->warn_time && !state.field_0x14750) {
        state.field_0x14750 = true;
        if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_7101649f70), &mask.id, false, -1.0f);
        }
    }

    if (UnkBellyMineNode1_l57c914* node = static_cast<UnkBellyMineRender_l57c914*>(self->owner->field_0x228)->node) {
        f32 c = glow * glow;
        CVector4D tint;
        tint.x = c;
        tint.y = c;
        tint.z = c;
        tint.w = c;
        UnkBellyMineMesh_l57c914* mesh = *node->node->node->mesh;
        fn_710007b518(&mesh->tint, &tint);
        if (UnkBellyMineModel_l57c914* model = mesh->model)
            *model->tint = tint;
    }

    if (!state.field_0x146fa)
        fn_710057d518(reinterpret_cast<UnkFulmiteBellyMine_l57d518*>(self), dt);
    if (fn_710057d6f0(reinterpret_cast<UnkMineAI_l57d6f0*>(self)))
        fn_710057d858(reinterpret_cast<UnkBellyMineAI_l57d858*>(self));
}
