#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU1730.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::reflection::UnkReflTypeIdArg;

struct UnkReflZeroWord_bf20 {
    u32 value;
    UnkReflZeroWord_bf20() : value(0) {}
};

inline const UnkReflZeroWord_bf20& UnkMaskZero() {
    static UnkReflZeroWord_bf20 s_value asm("g_unk_7101d57cc8");
    return s_value;
}

inline u32 UnkDefaultMask() {
    static u32 s_mask asm("g_unk_7101d57cb8") = ~UnkMaskZero().value & 0xff;
    return s_mask;
}


struct UnkHolder_bf20 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkHolderRef_bf20 {
    UnkHolder_bf20* holder;
};

// The object an animated node drives: its transform at +0x38.
struct UnkNode_bf20 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x98[0x220 - 0x98];
    void* props;  // 0x220

    void vf_0xd8(const base::math::CVector3D* angle, bool flag) {
        reinterpret_cast<void (*)(UnkNode_bf20*, const base::math::CVector3D*, bool)>(vtable[0xd8 / 8])(this, angle, flag);
    }
};

// The second node: its transform at +0xb8, mirrored at +0xf8.
struct UnkMirror_bf20 {
    u8 pad_0x0[0xb8];
    Transform xform;  // 0xb8
};

struct UnkGrappleState_bf20 {
    u8 pad_0x0[0x30];
    UnkNode_bf20* node;  // 0x30
    u8 pad_0x38[0xb88 - 0x38];
    UnkMirror_bf20* mirror;  // 0xb88
};

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_710099bf20(UnkGrappleState_bf20* self, UnkHolderRef_bf20* ref, bool flag) {
    base::math::CVector3D angle;
    base::math::CVector3D flipped;
    UnkReflTypeIdArg arg;
    UnkReflTypeIdArg value;
    if (flag) {
        UnkNode_bf20* node = self->node;
        angle = node->xform.GetAngle();
        flipped.x = angle.x;
        flipped.y = -angle.y;
        flipped.z = angle.z;
        self->node->vf_0xd8(&flipped, true);
        if (UnkMirror_bf20* mirror = self->mirror)
            mirror->xform.SetAngle(flipped);
    }
    void* props = self->node->props;
    u64 hash = ref->holder->hash;
    value.id = 9;
    arg.id = UnkDefaultMask();
    return CAnimationComponent_SendActionToTrack(props, hash, 0xf4061ff25a2163d6, &value, &g_action_blend_time_default, &g_anim_time_ref_start, &arg);
}
