// build-flags: debug-info
// Unit 818: when the vision cone is on and `arg` is within its scaled radius, casts 41 rays across the cone's arc and
// reports whether one of them hits a collision component whose object the game manager accepts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkSegmentHitQuery_ovb0198u.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;

inline const CVector3D* Address_l573a60(const CVector3D& v) {
    return &v;
}

// The owner's AI; when it is an E.M.M.I.'s, the byte at +0x1fc of its vf_0xd8 narrows the rays' mask.
struct UnkConeViewState_l573a60 {
    u8 pad_0x0[0x1fc];
    bool field_0x1fc;
};
struct UnkConeAI_l573a60 : base::reflection::ReflectedObject {
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual UnkConeViewState_l573a60* vf_0xd8();
};

struct UnkConeOwner_l573a60 {
    u8 pad_0x0[0x10];
    UnkConeAI_l573a60* ai;
};

struct UnkVisionCone_l573a60 {
    u8 pad_0x0[0x20];
    UnkConeOwner_l573a60* owner;  // 0x20
    u8 pad_0x28[0x14];
    f32 radius;  // 0x3c
    f32 arc;     // 0x40
    u8 pad_0x44[0x4];
    CVector2D center;  // 0x48
    CVector2D dir;     // 0x50
    u8 pad_0x58[0x20];
    bool field_0x78;
};
static_assert(__builtin_offsetof(UnkVisionCone_l573a60, field_0x78) == 0x78, "layout");

// A component hit by a ray, and what the hit object belongs to.
struct UnkHitComponent_l573a60 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    void* field_0x30;
};
struct UnkHitOwner_l573a60 {
    u8 pad_0x0[0x10];
    UnkHitComponent_l573a60* component;
};
struct UnkHitObject_l573a60 : base::RefCounted {
    UnkHitOwner_l573a60* owner;
};

struct UnkWatch_b0258w;
struct UnkWatchArg_b0258w;

bool fn_7100573a60(UnkWatch_b0258w* watch, UnkWatchArg_b0258w* arg, f32 scale, f32 spread) {
    UnkVisionCone_l573a60* self = reinterpret_cast<UnkVisionCone_l573a60*>(watch);
    bool found = false;
    if (self->field_0x78) {
        const f32 radius = self->radius * scale;
        UnkLavaDropsShape_A2_b71 shape(Address_l573a60(CVector3D{self->center.x, self->center.y, 0.0f}), radius);
        if (fn_7100d57ca0(&shape, shape.body, arg, nullptr, 0)) {
            UnkGameManagerSub_0x608* world = g_unk_7101d47310->field_0x608;
            UnkTree* tree = world ? static_cast<UnkTree*>(world->field_0x820) : nullptr;
            f32 width = self->arc;
            if (spread != -1.0f)
                width = spread;
            const f32 start = atan2f(self->dir.x, self->dir.y) - width * 0.5f;
            const f32 step = width / 40.0f;
            GetDefaultAllocator();
            for (u32 i = 0; !found && i <= 40; ++i) {
                const f32 angle = start + step * i;
                const f32 dx = radius * sinf(angle);
                const f32 dy = radius * cosf(angle);
                UnkHitSegment2D segment(self->center, CVector2D{self->center.x + dx, self->center.y + dy});
                UnkSegmentHitQuery_ovb0198u query(CVector3D{self->center.x, self->center.y, 0.0f});
                UnkConeAI_l573a60* ai = self->owner->ai;
                u32 mask;
                if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710051e010()) && ai->vf_0xd8()->field_0x1fc)
                    mask = 0x20;
                else
                    mask = 0x23;
                if (fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
                    UnkHitComponent_l573a60* component =
                        static_cast<UnkHitObject_l573a60*>(query.hit.object.ptr)->owner->component;
                    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()) &&
                        component->field_0x30)
                        found = fn_7100df5c38(g_unk_7101d47310, component->field_0x30);
                }
            }
        }
    }
    return found;
}
