// Unit 2563: fills a minimap icon's box and string id from its object's position and facing (the id
// picked by the icon's kind and by which way it faces).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/UnkMinMaxBox2D.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU55.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::Vector3;

struct UnkMinimapIconOut {
    CVector2D position;  // 0x0
    UnkMinMaxBox2D box;  // 0x8
    CStrId id;           // 0x18
};

struct UnkMinimapIconObj {
    u8 unk_0x0[0x38];
    Transform transform;  // 0x38
};

struct UnkMinimapIconKind {
    u8 unk_0x0[0x124];
    u32 kind;
};

struct UnkMinimapIconSelf {
    u8 unk_0x0[0x18];
    UnkMinimapIconObj* obj;  // 0x18
    u8 unk_0x20[0x468];
    UnkMinimapIconKind* kind;  // 0x488
};

void fn_7100e3cee0(UnkMinimapIconSelf* self, UnkMinimapIconOut* out) {
    Vector3 position = self->obj->transform.GetTranslation();
    fn_710007b444(out, reinterpret_cast<const UnkVec3*>(&position));
    bool neg = self->obj->transform.GetMatrix().m[2] < 0.0f;
    f32 lo = neg ? -300.0f : 150.0f;
    f32 hi = neg ? -150.0f : 300.0f;
    const CVector2D max = out->position + CVector2D{hi, 300.0f};
    const CVector2D min = out->position + CVector2D{lo, 0.0f};
    out->box = {min, max};
    const CStrId* id;
    switch (self->kind->kind) {
    case 0: id = neg ? &g_unk_71727c81e8 : &g_unk_71727c81f0; break;
    case 1: id = neg ? &g_unk_71727c81f8 : &g_unk_71727c8200; break;
    case 3: id = neg ? &g_unk_71727c8208 : &g_unk_71727c8210; break;
    case 4: id = neg ? &g_unk_71727c8218 : &g_unk_71727c8220; break;
    case 5: id = neg ? &g_unk_71727c8188 : &g_unk_71727c8190; break;
    default: return;
    }
    out->id = *id;
}
