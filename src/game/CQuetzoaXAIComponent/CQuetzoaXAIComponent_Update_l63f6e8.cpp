// CQuetzoaXAIComponent unit (tools/tu_map.py): the update. After the two base updates it counts a timer up
// and, once it passes the limit while armed, sends a fixed request to the owner's character class; then,
// under a boss camera, eases the camera's value toward a target and keeps last frame's box.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttackComponent.h"
#include "game/UnkBossCameraCtrl.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "types.h"

extern f32 g_unk_7101a58f74;
extern f32 g_unk_7101a58f78;
extern f32 g_unk_7101a58f7c;

struct UnkQuetzoaXParams_l63f6e8 {
    u8 pad_0x0[0x808];
    f32 field_0x808;
};

// The extent kept for the camera: its two ends along x are 0xc apart.
struct UnkQuetzoaXExtent_l63f6e8 {
    base::math::CVector2D field_0x0;
    base::math::CVector2D field_0x8;
    f32 field_0x10;
    f32 field_0x14;

    f32 HalfWidth() const { return (field_0x8.y - field_0x0.x) * 0.5f; }

    void Keep(const UnkQuetzoaXExtent_l63f6e8& other) {
        field_0x10 = other.field_0x10;
        field_0x14 = other.field_0x14;
        field_0x0 = other.field_0x0;
        field_0x8 = other.field_0x8;
    }
};

struct UnkQuetzoaXState_l63f6e8 {
    UnkQuetzoaXParams_l63f6e8* params;
    u8 pad_0x8[0xa0];
    bool armed;  // 0xa8
    u8 pad_0xa9[3];
    f32 timer;  // 0xac
    UnkQuetzoaXExtent_l63f6e8 last_extent;  // 0xb0
    UnkQuetzoaXExtent_l63f6e8 extent;       // 0xc8
    f32 camera_value;  // 0xe0
};

struct UnkQuetzoaXOwner_l63f6e8 {
    u8 pad_0x0[0x220];
    void* field_0x220;
    u8 pad_0x228[0x50];
    void* field_0x278;
};

struct UnkQuetzoaXAI_l63f6e8 {
    u8 pad_0x0[0x30];
    UnkQuetzoaXOwner_l63f6e8* owner;
    u8 pad_0x38[0x14b20 - 0x38];
    UnkQuetzoaXState_l63f6e8 state;
};

struct UnkQuetzoaAI_l646760;
struct UnkQuetzoaAI_l64a8cc;
bool fn_710064ac98(UnkQuetzoaAI_l646760* ai);
void fn_710064a8cc(UnkQuetzoaAI_l64a8cc* self, f32 dt);

// Moves `value` toward `target` by at most `step`.
static inline f32 MoveToward(const f32& value, const f32& target, f32 step) {
    if (target > value) {
        const f32 next = value + step;
        return target < next ? target : next;
    }
    const f32 next = value - step;
    return target > next ? target : next;
}

void fn_710063f6e8(UnkQuetzoaXAI_l63f6e8* self, f32 dt) {
    UnkQuetzoaXState_l63f6e8* state = &self->state;
    fn_710064ac98(reinterpret_cast<UnkQuetzoaAI_l646760*>(self));
    fn_710064a8cc(reinterpret_cast<UnkQuetzoaAI_l64a8cc*>(self), dt);
    state->timer += dt;
    if (state->armed && state->timer > state->params->field_0x808) {
        void* attack = self->owner->field_0x278;
        if (attack && !fn_7101136308(attack)) {
            if (void* target = self->owner->field_0x220)
                UnkSpitSend(target, 0x946efc035e67d306, 0xf4061ff25a2163d6);
        }
    }
    if (CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310)) {
        UnkCameraCtrl* camera = fn_71010e2080(holder);
        if (camera && fn_710009d50c(camera->vf_0x0(), fn_710074eca8())) {
            if (state->extent.HalfWidth() > state->last_extent.HalfWidth())
                state->camera_value = g_unk_7101a58f74;
            else if (state->camera_value == g_unk_7101a58f74)
                state->camera_value = g_unk_7101a58f78;
            else
                state->camera_value = MoveToward(state->camera_value, g_unk_7101a58f74, g_unk_7101a58f7c * dt);
            static_cast<UnkBossCameraCtrl*>(camera)->field_0x344 = state->camera_value;
        }
    }
    state->last_extent.Keep(state->extent);
}
