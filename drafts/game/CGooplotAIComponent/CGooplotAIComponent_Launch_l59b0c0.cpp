// CGooplotAIComponent unit: launches the Gooplot along a direction, sends its movement an effect block and its
// animation an action, and sets two flags on the owner's +0x228. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CGooplotAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CMovementComponent.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern base::global::timeline::TLayers g_unk_7101d57cc8;  // no timeline layer, built on first use
extern u64 g_unk_7101d57cd0;                              // its guard

// NoLayers() and AllLayers() with the first one's guard named, so that the two can be told apart.
inline const base::global::timeline::TLayers& NoLayers_l59b0c0() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57cd0), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57cd0)) {
            g_unk_7101d57cc8.bits = 0;
            __cxa_guard_release(&g_unk_7101d57cd0);
        }
    }
    return g_unk_7101d57cc8;
}

inline const base::global::timeline::TLayers& AllLayers_l59b0c0() {
    static base::global::timeline::TLayers s_all asm("g_unk_7101d57cb8") =
        base::global::timeline::MakeLayers(u8(~NoLayers_l59b0c0().bits));
    return s_all;
}

extern char g_unk_710164a040[];
extern char g_unk_710164a048[];
extern f32 g_unk_7101a4d0c0;  // the launch speed
extern const u64 g_unk_710164a050;
extern const u64 g_unk_710164a058;

template <class T>
struct UnkOpt_l59b0c0 {
    T value;
    bool has;
};

// The block sent to the movement (vtable g_unk_7101a2e1c0).
struct UnkMoveParams_l59b0c0 {
    void** vtable;
    UnkOpt_l59b0c0<u32> field_0x8;
    UnkOpt_l59b0c0<f32> field_0x10;
    UnkOpt_l59b0c0<CVector3D> field_0x18;
    UnkOpt_l59b0c0<CVector3D> field_0x28;
    u32 kind;  // 0x38
};

struct UnkGooplotMovement_l59b0c0 {
    u8 pad_0x0[0x1d8];
    Vector3 velocity;  // 0x1d8
};

struct UnkGooplotOwner_l59b0c0 {
    u8 pad_0x0[0x218];
    UnkGooplotMovement_l59b0c0* movement;  // 0x218
    void* animation;                       // 0x220
    UnkFlagTarget* field_0x228;
};

struct UnkGooplotAI_l59b0c0 {
    u8 pad_0x0[0x30];
    UnkGooplotOwner_l59b0c0* owner;  // 0x30
    u8 pad_0x38[0x146cc - 0x38];
    Vector3 velocity;  // 0x146cc
    u8 pad_0x146d8[0x14870 - 0x146d8];
    bool field_0x14870;
    u8 pad_0x14871[3];
    Vector3 up;  // 0x14874
};
static_assert(__builtin_offsetof(UnkGooplotAI_l59b0c0, up) == 0x14874, "layout");

// -1, 0 or 1 for the sign of v.
static inline f32 Sign_l59b0c0(f32 v) {
    return static_cast<f32>(static_cast<s32>(v > 0.0f) - static_cast<s32>(v < 0.0f));
}

// NON_MATCHING(minor): the two action ids' addresses sit in swapped registers.
void fn_710059b0c0(UnkGooplotAI_l59b0c0* self, const CVector3D* dir, bool keepVertical, bool vertical) {
    UnkGooplotMovement_l59b0c0* movement = self->owner->movement;
    self->velocity = movement->velocity;
    const f32 speed = g_unk_7101a4d0c0;
    self->velocity.x = speed * Sign_l59b0c0(dir->x);
    if (keepVertical) {
        self->velocity.y = __builtin_fabsf(dir->y) * self->velocity.y;
    } else if (vertical) {
        self->velocity.y = speed * Sign_l59b0c0(dir->y);
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&self->velocity), true);
    }
    self->up = Vector3(0.0f, 1.0f, 0.0f);

    UnkMoveParams_l59b0c0 params;
    params.field_0x8.has = false;
    params.field_0x10.has = false;
    __builtin_memset(&params.field_0x18, 0, 13);
    __builtin_memset(&params.field_0x28, 0, 13);
    params.vtable = g_unk_7101a2e1c0 + 2;
    params.kind = 2;
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &params, 1);

    void* animation = self->owner->animation;
    const u64& launch = self->field_0x14870 ? g_unk_710164a050 : g_unk_710164a058;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 2;
    const u64 action = launch;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = AllLayers_l59b0c0().bits;
    CAnimationComponent_SendActionToTrack(animation, action, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &mask);

    if (UnkFlagTarget* model = self->owner->field_0x228) {
        fn_7101172764(model, g_unk_710164a040);
        fn_7101172780(model, g_unk_710164a048);
    }
    self->up = Vector3(0.0f, 1.0f, 0.0f);
}
