// build-flags: debug-info
// CAreaFXComponent unit (tools/tu_map.py unit 1263): refreshes the area effect. Enables the owner's
// effect (or its shape), takes the area's centre (the owner's position or the saved one), builds the
// area's rectangle around it, fits it (fn_71007fefc4, which also gives an offset the owner is moved by
// when it is not zero), creates the effect with it and keeps the new centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAreaFXComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CSceneComponent.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkAreaFXColl_ovb0081;
struct UnkFXComponentSelf;
void CAreaFXComponent_CollectOwnerColliders(UnkAreaFXColl_ovb0081* self);
void fn_71007ff210(UnkFXComponentSelf* self, const f32* color);

struct UnkAreaFXOwner_l7fe49c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b0];
    void* movement;  // 0x218
    u8 pad_0x220[0x8];
    void* shape;  // 0x228
    u8 pad_0x230[0x180];
    bool moved;  // 0x3b0

    Vector3 Position() const { return Vector3(x, y, z); }
};
static_assert(__builtin_offsetof(UnkAreaFXOwner_l7fe49c, moved) == 0x3b0, "");

struct UnkAreaFXDef_l7fe49c {
    u8 pad_0x0[0x110];
    CVector2D size;  // 0x110
};

// A rectangle as the area's own (UnkAreaFXRecord_A5_b66), built from its edges.
struct UnkAreaRect_l7fe49c {
    f32 left;
    f32 bottom;
    f32 right;
    f32 top;

    UnkAreaRect_l7fe49c(f32 l, f32 b, f32 r, f32 t) : left(l), bottom(b), right(r), top(t) {}
    explicit UnkAreaRect_l7fe49c(const UnkAreaFXRecord_A5_b66& record)
        : left(record.field_0x0), bottom(record.field_0x4), right(record.field_0x8), top(record.field_0xc) {}

    const UnkAreaFXRecord_A5_b66& Record() const { return reinterpret_cast<const UnkAreaFXRecord_A5_b66&>(*this); }
};

struct UnkAreaFXComponent_l7fe49c {
    u8 pad_0x0[0x30];
    UnkAreaFXOwner_l7fe49c* owner;  // 0x30
    u8 pad_0x38[0x3b0];
    Vector3 centre;  // 0x3e8
    bool use_centre;   // 0x3f4
    u8 pad_0x3f5[0x3];
    UnkAreaFXDef_l7fe49c* def;  // 0x3f8
};
static_assert(__builtin_offsetof(UnkAreaFXComponent_l7fe49c, centre) == 0x3e8, "");

struct UnkAreaFX_e794;
struct UnkAreaFXAnchor_l7feb70;
struct UnkAreaFX_l7fefc4;
void* fn_71007fe6b8(void* object);
void fn_710088c098(char* self);
void fn_71007fe794(UnkAreaFX_e794* self);
void fn_71007feb70(UnkAreaFXAnchor_l7feb70* self, CVector3D* pos);
UnkAreaFXRecord_A5_b66 fn_71007fefc4(UnkAreaFX_l7fefc4* self, UnkAreaFXRecord_A5_b66 rect, CVector2D* offset);
struct UnkAreaFXSelf_l7ff358;
struct UnkAreaFXRect_l7ff358;
void fn_71007ff358(UnkAreaFXSelf_l7ff358* self, const UnkAreaFXRect_l7ff358* rect);
struct UnkFrozenAsFrostbite_l7f48d8;
void CFrozenComponent_BeginFreeze(UnkFrozenAsFrostbite_l7f48d8* self, u32 arg);

// Creates the effect over `rect`.
static inline void Create(UnkAreaFXComponent_l7fe49c* self, UnkAreaFXRecord_A5_b66 rect) {
    fn_71007ff210(reinterpret_cast<UnkFXComponentSelf*>(self), &rect.field_0x0);
}

static inline bool IsNear(f32 a, f32 b) {
    return fabsf(a - b) < 0.001f;
}

void fn_71007fe49c(UnkAreaFXComponent_l7fe49c* self, u32 mode) {
    if (void* effect = fn_71007fe6b8(self->owner))
        fn_710088c098(static_cast<char*>(effect));
    else if (void* shape = self->owner->shape)
        fn_71009f19b0(shape, false);
    if (mode == 1)
        fn_71007fe794(reinterpret_cast<UnkAreaFX_e794*>(self));
    void* movement = self->owner->movement;
    Vector3 centre = self->owner->Position();
    if (self->use_centre) {
        if (!movement || fn_71010cc3a4(movement) != 2)
            centre = self->centre;
        self->use_centre = false;
    } else {
        fn_71007feb70(reinterpret_cast<UnkAreaFXAnchor_l7feb70*>(self), reinterpret_cast<CVector3D*>(&centre));
    }
    CAreaFXComponent_CollectOwnerColliders(reinterpret_cast<UnkAreaFXColl_ovb0081*>(self));
    UnkAreaRect_l7fe49c area(centre.x - self->def->size.x * 0.5f, centre.y - self->def->size.y * 0.5f,
                             centre.x + self->def->size.x * 0.5f, centre.y + self->def->size.y * 0.5f);
    CVector2D offset = {0.0f, 0.0f};
    UnkAreaRect_l7fe49c fitted(fn_71007fefc4(reinterpret_cast<UnkAreaFX_l7fefc4*>(self), area.Record(), &offset));
    Create(self, fitted.Record());
    f32 dx = offset.x;
    f32 dy = offset.y;
    const bool near_x = IsNear(dx, g_unk_7101647778.x);
    f32 left = fitted.left;
    f32 right = fitted.right;
    f32 bottom = fitted.bottom;
    f32 top = fitted.top;
    if (!(near_x && IsNear(dy, g_unk_7101647778.y))) {
        UnkAreaFXOwner_l7fe49c* o = self->owner;
        o->moved = true;
        f32 x = o->x;
        f32 y = o->y;
        o->x = dx + x;
        o->y = dy + y;
    }
    fn_71007ff358(reinterpret_cast<UnkAreaFXSelf_l7ff358*>(self), reinterpret_cast<const UnkAreaFXRect_l7ff358*>(&fitted));
    const CVector2D sum = {left + right, bottom + top};
    self->centre = Vector3(sum.x * 0.5f, sum.y * 0.5f, 0.0f);
    CFrozenComponent_BeginFreeze(reinterpret_cast<UnkFrozenAsFrostbite_l7f48d8*>(self), mode);
}
