// CGooplotAIComponent unit: launches the Gooplot along a direction, sends its movement an effect block and its
// animation an action, and sets two flags on the owner's +0x228. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CMovementComponent.h"
#include "types.h"

using base::math::CVector3D;

struct UnkFlagTarget;
extern char g_unk_710164a040[];
extern char g_unk_710164a048[];
extern f32 g_unk_7101a4d0c0;
extern u64 g_unk_710164a050;
extern u64 g_unk_710164a058;

struct UnkGooplotMovement_l59b0c0 {
    u8 pad_0x0[0x1d8];
    CVector3D velocity;
};

// The 0x40-byte kind of the block fn_71010c7e6c takes (game/UnkEffectParams_b0117.h).
struct UnkEffectParams_l59b0c0 {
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
};

struct UnkGooplotOwner_l59b0c0 {
    u8 pad_0x0[0x218];
    UnkGooplotMovement_l59b0c0* movement;
    void* animation;
    UnkFlagTarget* field_0x228;
};

struct UnkGooplotAI_l59b0c0 {
    u8 pad_0x0[0x30];
    UnkGooplotOwner_l59b0c0* owner;
    u8 pad_0x38[0x146cc - 0x38];
    CVector3D velocity;
    u8 pad_0x146d8[0x14870 - 0x146d8];
    bool field_0x14870;
    u8 pad_0x14871[3];
    CVector3D field_0x14874;
};

// -1, 0 or 1 for the sign of v.
static inline f32 Sign_l59b0c0(f32 v) {
    return (f32)((s32)(v > 0.0f) - (s32)(v < 0.0f));
}

// Sends the track the hash with the given mode, over all timeline layers.
static inline void SendMode_l59b0c0(void* target, const u64& hash, u64 kind, u32 m) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = m;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

static inline void SetUp_l59b0c0(CVector3D& v) {
    v.x = 0.0f;
    v.y = 1.0f;
    v.z = 0.0f;
}

void fn_710059b0c0(UnkGooplotAI_l59b0c0* self, const CVector3D* dir, bool keepVertical, bool vertical) {
    UnkGooplotMovement_l59b0c0* movement = self->owner->movement;
    self->velocity.x = movement->velocity.x;
    self->velocity.y = movement->velocity.y;
    self->velocity.z = movement->velocity.z;
    f32 sign = Sign_l59b0c0(dir->x);
    f32 speed = g_unk_7101a4d0c0;
    self->velocity.x = speed * sign;
    if (keepVertical) {
        self->velocity.y = __builtin_fabsf(dir->y) * self->velocity.y;
    } else if (vertical) {
        self->velocity.y = speed * Sign_l59b0c0(dir->y);
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&self->velocity), true);
    }
    SetUp_l59b0c0(self->field_0x14874);

    UnkEffectParams_l59b0c0 params;
    params.field_0xc = 0;
    params.field_0x14 = 0;
    __builtin_memset(params.field_0x18, 0, 13);
    __builtin_memset(params.field_0x28, 0, 13);
    params.vtable = reinterpret_cast<void**>(g_unk_7101a2e1c0) + 2;
    params.field_0x38 = 2;
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &params, 1);

    SendMode_l59b0c0(self->owner->animation, self->field_0x14870 ? g_unk_710164a050 : g_unk_710164a058, 0xf4061ff25a2163d6, 2);

    if (UnkFlagTarget* comp = self->owner->field_0x228) {
        fn_7101172764(comp, g_unk_710164a040);
        fn_7101172780(comp, g_unk_710164a048);
    }
    SetUp_l59b0c0(self->field_0x14874);
}
