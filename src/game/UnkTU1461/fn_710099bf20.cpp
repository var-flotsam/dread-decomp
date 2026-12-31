// Unit 1461 (tools/tu_map.py): with `flag` set, gives the node its own angles with y negated, and the second node the
// same; then sends the node's +0x220 the hash the holder keeps.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/UnkActionSend.h"
#include "game/UnkTU1730.h"
#include "game/UnkXformNode.h"
#include "types.h"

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

    void vf_0xd8(const base::math::Vector3* angle, bool flag) {
        reinterpret_cast<void (*)(UnkNode_bf20*, const base::math::Vector3*, bool)>(vtable[0xd8 / 8])(this, angle, flag);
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

bool fn_710099bf20(UnkGrappleState_bf20* self, UnkHolderRef_bf20* ref, bool flag) {
    if (flag) {
        base::math::Vector3 flipped = self->node->xform.GetAngle();
        flipped.y = -flipped.y;
        self->node->vf_0xd8(&flipped, true);
        if (UnkMirror_bf20* mirror = self->mirror)
            mirror->xform.SetAngle(flipped);
    }
    return UnkSendAction(self->node->props, ref->holder->hash, 0xf4061ff25a2163d6, 9, base::global::timeline::AllLayers().bits);
}
