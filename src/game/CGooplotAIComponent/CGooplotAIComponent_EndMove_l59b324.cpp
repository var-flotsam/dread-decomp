// CGooplotAIComponent's unit (tools/tu_map.py unit 851): ends the AI's move, restoring the owner's angle and
// position and sending the animation and movement their requests.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/CGooplotAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CMovementComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActionSend.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "types.h"

using base::reflection::UnkReflTypeIdArg;

extern char g_unk_710164a040[];
extern char g_unk_710164a048[];
__attribute__((visibility("hidden"))) extern const base::global::CStrId g_unk_71726e7738;  // the bag key

struct UnkGooplotAI_A3_b66;
void fn_7100599ec4(UnkGooplotAI_A3_b66* self);
bool fn_710059ad88(UnkNoArg self);

struct UnkGooplotAnim_l59b324 {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkGooplotNode_l59b324 {
    void** vtable;
    u8 pad_0x8[0xf1];
    bool dirty;  // 0xf9

    void vf_0x260() { reinterpret_cast<void (*)(UnkGooplotNode_l59b324*)>(vtable[0x260 / 8])(this); }
};

struct UnkGooplotOwner_l59b324 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    UnkGooplotNode_l59b324* node;  // 0x1f0
    u8 pad_0x1f8[0x218 - 0x1f8];
    void* movement;                     // 0x218
    UnkGooplotAnim_l59b324* animation;  // 0x220
    char* model_updater;                // 0x228
    u8 pad_0x230[0x3b0 - 0x230];
    bool translation_changed;  // 0x3b0
    u8 pad_0x3b1[0xf];
    bool angle_changed;  // 0x3c0

    void OnXformChanged(Transform* x, const u32& what) {
        reinterpret_cast<void (*)(UnkGooplotOwner_l59b324*, Transform*, const u32&)>(vtable[0x118 / 8])(this, x, what);
    }
};
static_assert(__builtin_offsetof(UnkGooplotOwner_l59b324, angle_changed) == 0x3c0, "");

struct UnkGooplotLimit_l59b324 {
    u8 pad_0x0[0x6f0];
    s32 value;  // 0x6f0
};

struct UnkGooplotAI_l59b324 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkGooplotOwner_l59b324* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    bool active;  // 0x146c8
    u8 pad_0x146c9[3];
    u8 target[0xc];  // 0x146cc
    bool field_0x146d8;
    u8 pad_0x146d9[0x147f0 - 0x146d9];
    UnkGooplotLimit_l59b324* limit;  // 0x147f0
    s32 count;                       // 0x147f8
    u8 pad_0x147fc[0x14870 - 0x147fc];
    bool field_0x14870;
    bool field_0x14871;
    bool field_0x14872;
    bool field_0x14873;
    base::math::Vector3 angle;  // 0x14874
    base::math::Vector3 pos;    // 0x14880

    void vf_0x3d8() { reinterpret_cast<void (*)(UnkGooplotAI_l59b324*)>(vtable[0x3d8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkGooplotAI_l59b324, count) == 0x147f8, "");
static_assert(__builtin_offsetof(UnkGooplotAI_l59b324, pos) == 0x14880, "");

// A send's argument that travels as the address of the caller's copy.
struct UnkGooplotSendArg_l59b324 {
    UnkReflTypeIdArg arg;

    UnkGooplotSendArg_l59b324() {}
    UnkGooplotSendArg_l59b324(u32 bits) { arg.id = bits; }
    UnkGooplotSendArg_l59b324(const UnkGooplotSendArg_l59b324& other) { arg.id = other.arg.id; }
};

// Sends the action on every layer: `layers` is filled in here, once the mode is in place.
static inline void SendOnAllLayers(void* animation, u64 id, UnkGooplotSendArg_l59b324 mode,
                                   UnkGooplotSendArg_l59b324 layers) {
    UnkReflTypeIdArg* modeArg = &mode.arg;
    layers.arg.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, id, 0xf4061ff25a2163d6ull, modeArg, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &layers.arg);
}

// Counts the jump that has just ended; whether it was the last one, with no chance of another.
static inline bool UseJump(UnkGooplotAI_l59b324* self) {
    bool finished = false;
    if (self->field_0x14871 && self->field_0x14872) {
        self->count--;
        self->field_0x14872 = false;
        fn_7100599ec4(reinterpret_cast<UnkGooplotAI_A3_b66*>(self));
        if (self->count <= 0 && self->limit->value == 0) {
            if (fn_710059ad88(UnkNoArg()))
                self->field_0x146d8 = true;
            else
                finished = true;
        }
    }
    return finished;
}

// CLEANUP(steering): fixed-store: three runs of the effect parameters' members are zeroed in one block each
void fn_710059b324(UnkGooplotAI_l59b324* self) {
    UnkGooplotOwner_l59b324* owner = self->owner;
    UnkGooplotAnim_l59b324* animation = owner->animation;
    f32 facing = owner->xform.GetAngle().x;
    f32 heading = fn_710007a1d0(fn_710007a1d0(facing + 3.14159265f) - self->angle.x);
    fn_710033187c(&self->owner->animation->bag, g_unk_71726e7738, heading);

    void* movement = self->owner->movement;
    if (self->active) {
        bool finished = UseJump(self);
        self->field_0x14871 = true;

        owner = self->owner;
        if (char* updater = owner->model_updater) {
            fn_7101172780(reinterpret_cast<UnkFlagTarget*>(updater), g_unk_710164a040);
            fn_7101172764(reinterpret_cast<UnkFlagTarget*>(updater), g_unk_710164a048);
            owner = self->owner;
        }
        owner->xform.SetAngle(self->angle);
        owner->OnXformChanged(&owner->xform, 2);
        owner->angle_changed = true;

        owner = self->owner;
        owner->xform.SetTranslation(self->pos);
        owner->OnXformChanged(&owner->xform, 1);
        owner->translation_changed = true;

        if (!finished) {
            if (self->field_0x14870) {
                SendOnAllLayers(animation, 0xf01ae707797ad5a8ull, 0, UnkGooplotSendArg_l59b324());
            } else {
                SendOnAllLayers(animation, 0x57283d1470fff249ull, 0, UnkGooplotSendArg_l59b324());
            }
        }
        self->vf_0x3d8();

        UnkEffectParams_b0117 effect;
        effect.field_0xc = 0;
        effect.field_0x14 = 0;
        __builtin_memset(effect.field_0x18, 0, 13);
        __builtin_memset(effect.field_0x28, 0, 13);
        effect.vtable = g_unk_7101a24db8 + 2;
        effect.field_0x3d = 0;
        effect.field_0x41 = 0;
        effect.field_0x52 = 0;
        __builtin_memset(effect.field_0x44, 0, 13);
        effect.field_0x38 = 1;
        effect.field_0x3e = 1;
        effect.field_0x3f = 1;
        fn_71010c7e6c(static_cast<UnkEffectSink*>(movement), &effect, 1);

        UnkGooplotNode_l59b324* node = self->owner->node;
        if (node->dirty) {
            node->dirty = false;
            node->vf_0x260();
        }
        if (finished) {
            fn_710059aa2c(reinterpret_cast<UnkGooplotAI*>(self));
            return;
        }
    } else {
        fn_71010d08d4(static_cast<UnkMovement_71010d08d4*>(movement),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(self->target), true);
    }

    if (char* updater = self->owner->model_updater)
        fn_71011729a8(updater);
    self->active = false;
    self->field_0x14873 = false;
}
