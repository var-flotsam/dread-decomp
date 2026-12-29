// CKraidAIComponent's unit (tools/tu_map.py): the area box. While the word at +0x1140 is clear or the
// slot at +0x14e38 is set, the base component's box (fn_71011063a4); otherwise a box around the target actor
// (fn_7100d7c990 of the owner at +0x30): 100 left of it to 1400 right, 100 below to 100 above.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/UnkActor.h"
#include "game/UnkBox3.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::math::CVector3D;

struct UnkKraidBox_b65a4;

struct UnkKraidAI_b65a4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1140 - 0x38];
    u32 field_0x1140;
    u8 pad_0x1144[0x14e38 - 0x1144];
    void* field_0x14e38;
};

void CKraidAIComponent_GetBoxAroundTargetOrBase(UnkKraidAI_b65a4* self, UnkKraidBox_b65a4* result) {
    auto* out = reinterpret_cast<UnkBox3*>(result);
    if (self->field_0x1140 == 0 || self->field_0x14e38) {
        fn_71011063a4(reinterpret_cast<UnkBoundsSelf_l1063a4*>(self), reinterpret_cast<UnkBox_l1063a4*>(out));
        return;
    }
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return;
    CVector3D pos = {target->field_0x44, target->field_0x54, target->field_0x64};
    CVector3D lo = {-100.0f, -100.0f, 0.0f};
    CVector3D hi = {1400.0f, 100.0f, 0.0f};
    out->min = pos + lo;
    out->max = pos + hi;
}
