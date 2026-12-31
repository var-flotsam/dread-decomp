// build-flags: debug-info
// UnkTU2523 (the CEntity unit): whether an entity is in view. Asks the render manager (fn_7100219588)
// about the entity's position (mode 0) or the points of its box (other modes: how many must pass).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CBillboardComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkCollider.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU315.h"
#include "game/UnkVec2.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;

struct UnkActor;

struct UnkEntity_d7bea0 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x208 - 0x94];
    UnkPlayerMovementCache* movement;  // 0x208
    u8 pad_0x210[0x18];
    void* model_updater;  // 0x228
    u8 pad_0x230[0x158];
    UnkVec2 size;  // 0x388
    f32 field_0x390;
    f32 center_y;  // 0x394, added to y
};
static_assert(__builtin_offsetof(UnkEntity_d7bea0, center_y) == 0x394, "UnkEntity_d7bea0 layout");

static inline bool InView(const Vector3& p) {
    return IsPositionOnScreen(g_unk_7101d47300, &p, 0, 0);
}

bool fn_7100d7bea0(UnkActor* owner, u32 mode) {
    UnkEntity_d7bea0* self = reinterpret_cast<UnkEntity_d7bea0*>(owner);
    if (self->model_updater && fn_7101173964(self->model_updater))
        return false;
    if (void* found = fn_7100d7c214(reinterpret_cast<char*>(self)))
        return fn_7100729978(found);
    if (mode == 0) {
        UnkRenderManager* manager = g_unk_7101d47300;
        Vector3 pos = self->transform.GetTranslation();
        return IsPositionOnScreen(manager, &pos, 0, 0);
    }
    Vector3 center = self->transform.GetTranslation();
    center.y += self->center_y;
    UnkVec2 size = self->size;
    if (self->movement && fn_71010d7aac(self->movement)) {
        UnkCollider* rect = static_cast<UnkCollider*>(fn_71010d7aac(self->movement));
        if (rect->dirty)
            rect->UpdateBounds();
        center = Vector3((rect->minX + rect->maxX) * 0.5f, (rect->minY + rect->maxY) * 0.5f, 0.0f);
        size = UnkVec2(rect->maxX - rect->minX, rect->maxY - rect->minY);
    }
    if (mode == 3) {
        // The middles of the four sides: any three must be in view.
        f32 half_h = size.y * 0.5f;
        f32 half_w = size.x * 0.5f;
        Vector3 top(center.x, center.y + half_h, center.z);
        Vector3 bottom(center.x, center.y - half_h, center.z);
        Vector3 left(center.x - half_w, center.y, center.z);
        Vector3 right(center.x + half_w, center.y, center.z);
        bool t = InView(top);
        bool b = InView(bottom);
        bool l = InView(left);
        bool r = InView(right);
        return (t && b && l) || (t && b && r) || (t && l && r) || (b && l && r);
    } else {
        // The four corners: 1, any; 2, all; 4, one at the bottom and one at the top; 5, both at the
        // bottom or both at the top.
        f32 half_w = size.x * 0.5f;
        f32 half_h = size.y * 0.5f;
        Vector3 top_right(center.x + half_w, center.y + half_h, center.z);
        Vector3 top_left(center.x - half_w, center.y + half_h, center.z);
        Vector3 bottom_right(center.x + half_w, center.y - half_h, center.z);
        Vector3 bottom_left(center.x - half_w, center.y - half_h, center.z);
        bool bl = InView(bottom_left);
        if (mode == 1 && bl)
            return true;
        bool br = InView(bottom_right);
        if (mode == 1 && br)
            return true;
        bool tr = InView(top_right);
        if (mode == 1 && tr)
            return true;
        bool tl = InView(top_left);
        if (mode == 1 && tl)
            return true;
        switch (mode) {
        case 4:
            return (bl || br) && (tr || tl);
        case 2:
            return bl && br && tr && tl;
        case 5:
            return (bl && br) || (tr && tl);
        }
    }
    return false;
}
