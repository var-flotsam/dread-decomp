// A position: the stored offset (0x2c) on its own when the mode at 0xd8 is 1 or there is no
// parent (0x10); otherwise the parent's position (fn_7100745e24) plus that offset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "types.h"

struct UnkParent_71007455dc;
struct UnkUnit2560Element;

struct UnkStruct_71007455dc {
    u8 unk_0x0[0x10];
    UnkParent_71007455dc* parent;
    u8 unk_0x18[0x14];
    UnkVec3Result offset;  // 0x2c
    u8 unk_0x38[0xa0];
    s32 mode;  // 0xd8
};

UnkVec3Result GetPositionFromParentAndOffset(UnkStruct_71007455dc* self) {
    if (self->mode != 1 && self->parent) {
        UnkVec3Result p = fn_7100745e24(self->parent);
        return UnkVec3Result(p.x + self->offset.x, p.y + self->offset.y, p.z + self->offset.z);
    }
    return self->offset;
}

// The other way round: stores `pos` as the offset from the parent's position (or as it is, as above).
void fn_710074566c(UnkUnit2560Element* element, const f32* pos) {
    UnkStruct_71007455dc* self = reinterpret_cast<UnkStruct_71007455dc*>(element);
    if (self->parent && self->mode != 1) {
        UnkVec3Result p = fn_7100745e24(self->parent);
        self->offset = UnkVec3Result(pos[0] - p.x, pos[1] - p.y, pos[2] - p.z);
        return;
    }
    self->offset.x = pos[0];
    self->offset.y = pos[1];
    self->offset.z = pos[2];
}
