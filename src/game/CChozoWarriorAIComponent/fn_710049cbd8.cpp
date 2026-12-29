// Whether the owner is far enough above a reference point: needs a position object whose object at
// +0x208 is flagged (+0xf9) with a positive count and either a set test or the manager at
// 0x7101d47310 answering a query; then, when the mode at +0x70 differs from "nonzero and flag clear",
// the height of the owner above a point computed from the reference at +0x68 (the reference itself
// in mode 1, else the point 12 bytes in) must reach a tunable (at +0x7fc of the object at +0x149d0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkFlagged {
    u8 pad_0x0[0xf9];
    u8 field_0xf9;
};

struct UnkBody_49cbd8 {
    u8 pad_0x0[0x54];
    f32 field_0x54;
    u8 pad_0x58[0x1b0];
    UnkFlagged* field_0x208;
};

struct UnkTunables_49cbd8 {
    u8 pad_0x0[0x7fc];
    f32 field_0x7fc;
};

struct UnkSelf_710049cbd8 {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
    u8 pad_0x38[0x30];
    UnkPolygonVertex* field_0x68;
    u32 field_0x70;
    u8 pad_0x74[0x20];
    u8 field_0x94;
    u8 pad_0x95[0x1];
};

struct UnkSelfFar {
    u8 pad_0x0[0x149d0];
    UnkTunables_49cbd8* field_0x149d0;
};

bool CChozoWarriorAIComponent_IsTargetHighEnoughToForceGlaiveSpinAttack(UnkSelf_710049cbd8* self) {
    UnkBody_49cbd8* body = reinterpret_cast<UnkBody_49cbd8*>(fn_7100d7c990(self->field_0x30));
    if (body && body->field_0x208 && body->field_0x208->field_0xf9 && fn_71009e8590(body->field_0x208) >= 1 &&
        (fn_71009e75e8(body->field_0x208) || fn_7100df5630(g_unk_7101d47310))) {
        u32 mode = self->field_0x70;
        u8 flag = self->field_0x94;
        bool clear = flag == 0;
        bool nonzero = mode != 0;
        u32 expected = nonzero & clear;
        if (mode != expected) {
            const UnkPolygonVertex* from = self->field_0x68;
            const UnkPolygonVertex* to = mode == 1 ? from : from + 1;
            UnkSegment2D seg(from->pos, to->pos);
            f32 below = seg.start.y;
            if (body->field_0x54 - below >= reinterpret_cast<UnkSelfFar*>(self)->field_0x149d0->field_0x7fc)
                return true;
        }
    }
    return false;
}
