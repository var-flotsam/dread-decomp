// CYamplotXAIComponent unit: whether the target's body overlaps a 200 by 200 box at either of the owner's
// kind-2 limits (fn_71010fc864), each moved out by twice the owner's radius.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A point of the limits fn_71010fc864 reports (zero unless set).
struct UnkBigFistLimit_ovb0050 {
    f32 x, y, z;
    UnkBigFistLimit_ovb0050() : x(0.0f), y(0.0f), z(0.0f) {}
};

// The kind of limits asked for (an 8-byte slot).
struct UnkBigFistKind_ovb0050 {
    u32 value;
    u32 unk_0x4;
};

struct UnkHitObj_l64b884 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

struct UnkHitRef_l64b884 {
    UnkHitObj_l64b884* ptr;

    UnkHitRef_l64b884() : ptr(nullptr) {}
    ~UnkHitRef_l64b884() {
        if (UnkHitObj_l64b884* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l64b884 {
    f32 x, y, z;
    UnkHitVec_l64b884(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l64b884 {
    UnkHitRef_l64b884 object;
    UnkHitRef_l64b884 field_0x8;
    s32 id;
    UnkHitVec_l64b884 point;
    UnkHitVec_l64b884 field_0x20;
    UnkHitVec_l64b884 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l64b884()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

// The hit query the overlap test fills.
struct UnkHitQuery_l6f26d0 {
    void** vtable;
    UnkCollisionHit_l64b884 hit;

    UnkHitQuery_l6f26d0() : vtable(g_unk_7101a20ed8 + 2) {}
    ~UnkHitQuery_l6f26d0() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkBoxShape_l6f26d0 {
    void** vtable;
    u8 body[0xd0];

    explicit UnkBoxShape_l6f26d0(const UnkRotatedShapeDesc_a48fe0& desc) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this), &desc);
    }
    ~UnkBoxShape_l6f26d0() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }
};

struct UnkYamplotXAI_l6f26d0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

inline CVector2D Project_l6f26d0(const UnkBigFistLimit_ovb0050& point) {
    CVector2D xy;
    fn_710007b430(&xy, reinterpret_cast<const CVector3D*>(&point));
    return xy;
}

// An unrotated box centred on `point`'s x and y.
inline UnkRotatedShapeDesc_a48fe0 BoxAt_l6f26d0(const UnkBigFistLimit_ovb0050& point) {
    return UnkRotatedShapeDesc_a48fe0{
        Project_l6f26d0(point), {1.0f, 0.0f}, {-0.0f, 1.0f}, {200.0f, 200.0f}, 0.0f, 0};
}

inline bool Overlaps_l6f26d0(UnkBoxShape_l6f26d0* shape, void* body, UnkHitQuery_l6f26d0* query) {
    return fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(shape), &g_unk_7101a1a680, body, query, 0);
}

bool fn_71006f26d0(UnkYamplotXAI_l6f26d0* self) {
    UnkBigFistLimit_ovb0050 min;
    UnkBigFistLimit_ovb0050 max;
    bool found;
    {
        auto* ai = static_cast<UnkBigFistAI3_ovb0050*>(self->owner->field_0x240);
        UnkBigFistKind_ovb0050 kind;
        kind.value = 2;
        found = fn_71010fc864(ai, &kind, &min, &max);
    }
    UnkActor* owner = self->owner;
    f32 margin = owner->field_0x37c + owner->field_0x37c;
    min.x -= margin;
    max.x = margin + max.x;
    if (found) {
        if (void* body = fn_71010d7a6c(fn_7100d7c990(owner)->field_0x200)) {
            UnkRotatedShapeDesc_a48fe0 min_desc = BoxAt_l6f26d0(min);
            UnkBoxShape_l6f26d0 min_box(min_desc);
            UnkHitQuery_l6f26d0 min_query;
            if (Overlaps_l6f26d0(&min_box, body, &min_query))
                return true;

            UnkRotatedShapeDesc_a48fe0 max_desc = BoxAt_l6f26d0(max);
            UnkBoxShape_l6f26d0 max_box(max_desc);
            UnkHitQuery_l6f26d0 max_query;
            if (Overlaps_l6f26d0(&max_box, body, &max_query))
                return true;
        }
    }
    return false;
}
