// CGooplotAIComponent (unit 851): hands the owner's effect sink a kind-3 parameter block, runs the
// behaviour-tree step, keeps only the owner's yaw, clears the jump points and takes the tunable's step off the
// jumps left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAutsharpAIComponent.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/CCharClassGooplotAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CGooplotAIComponentLayout.h"
#include "types.h"

struct UnkGooplotKind3Params_l59a234 {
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
    u32 kind;  // 0x38
    u8 pad_0x3c;
    u8 field_0x3d;

    UnkGooplotKind3Params_l59a234() : field_0xc(0), field_0x14(0), field_0x18(), field_0x28() {
        vtable = g_unk_7101a2e208 + 2;
        field_0x3d = 0;
        kind = 3;
    }
};

// The unit's tunable (g_tunable_char_class_gooplot_ai_component).
struct UnkGooplotTunable_l59a234 {
    u8 pad_0x0[0x48];
    s32 step;  // 0x48
};

struct UnkGooplotState_l59a234 {
    s32 jumps;  // 0x147f8 of the component
    u8 pad_0x4[0xc];
    UnkGooplotPointList points;  // 0x10
    u8 pad_0x38[0x41];
    bool field_0x79;
    bool field_0x7a;

    // Empties the list and takes a step off the jumps left, which stop at 1.
    void Restart(const UnkGooplotTunable_l59a234& tunable) {
        points.Clear();
        const s32 left = jumps - tunable.step;
        field_0x79 = left > 1;
        jumps = left > 1 ? left : 1;
        field_0x7a = false;
    }
};
static_assert(__builtin_offsetof(UnkGooplotState_l59a234, field_0x79) == 0x79, "layout");

struct UnkGooplotOwner_l59a234 {
    u8 pad_0x0[0x38];
    u8 xform_0x38[0x40];  // the Transform (game/UnkXformNode.h), with its cache below
    base::math::Vector3 angle_0x78;
    base::math::Vector3 scale_0x84;
    u32 flags_0x90;
    u8 pad_0x94[0x218 - 0x94];
    UnkEffectSink* sink;  // 0x218
    u8 pad_0x220[0x3c0 - 0x220];
    bool field_0x3c0;  // set when the transform changed

    Transform* Xform() { return reinterpret_cast<Transform*>(xform_0x38); }
    base::math::Vector3 GetAngle() {
        if (!(flags_0x90 & 2)) {
            angle_0x78 = fn_7100079b18(Xform(), angle_0x78.z);
            flags_0x90 |= 2;
        }
        return angle_0x78;
    }
    void SetAngle(const base::math::Vector3& angle) {
        Xform()->SetAngle(angle);
        field_0x3c0 = true;
    }
};

struct UnkGooplotAI_l59a234 {
    u8 pad_0x0[0x30];
    UnkGooplotOwner_l59a234* owner;
    u8 pad_0x38[0x147f8 - 0x38];
    UnkGooplotState_l59a234 state;  // 0x147f8
};

void fn_710059a234(UnkGooplotAI_l59a234* self, void* arg) {
    if (UnkEffectSink* sink = self->owner->sink) {
        if (fn_71010cc3a4(sink) != 3) {
            UnkGooplotKind3Params_l59a234 params;
            fn_71010c7e6c(sink, &params, 1);
        }
    }
    fn_7100369d80(reinterpret_cast<UnkWarriorSend_b58*>(self), arg);
    UnkGooplotState_l59a234& state = self->state;
    const f32 yaw = self->owner->GetAngle().y;
    self->owner->SetAngle(base::math::Vector3(0.0f, yaw, 0.0f));
    state.Restart(reinterpret_cast<const UnkGooplotTunable_l59a234&>(g_tunable_char_class_gooplot_ai_component));
}
