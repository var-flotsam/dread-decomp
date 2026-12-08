// CScourgeAIComponent's unit: runs the AI's sweep (fn_710069fe28) with the owner's movement collision mask
// plus 0x20 and says whether the hit object's collision component belongs to the owner's target.
// Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkActor.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkTU365.h"
#include "types.h"

// The collision component of the object hit; +0x30 is the actor that owns it.
struct UnkScanComponent_l69fbf4 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
};

struct UnkScanEntity_l69fbf4 {
    u8 pad_0x0[0x10];
    UnkScanComponent_l69fbf4* component;  // 0x10
};

struct UnkScanObject_l69fbf4 : base::RefCounted {
    UnkScanEntity_l69fbf4* entity;
};
static_assert(__builtin_offsetof(UnkScanObject_l69fbf4, entity) == 0x10, "UnkScanObject_l69fbf4 layout");

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkScanRef_l69fbf4 {
    UnkScanObject_l69fbf4* ptr;

    UnkScanRef_l69fbf4() : ptr(nullptr) {}
    ~UnkScanRef_l69fbf4() {
        if (UnkScanObject_l69fbf4* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkScanRef_l69fbf4& operator=(const UnkScanRef_l69fbf4& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkScanVec_l69fbf4 {
    f32 x, y, z;

    UnkScanVec_l69fbf4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkScanVec_l69fbf4& operator=(const UnkScanVec_l69fbf4& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes).
struct UnkScanHit_l69fbf4 {
    UnkScanRef_l69fbf4 object;
    UnkScanRef_l69fbf4 field_0x8;
    s32 id;
    UnkScanVec_l69fbf4 point;
    UnkScanVec_l69fbf4 field_0x20;
    UnkScanVec_l69fbf4 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkScanHit_l69fbf4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
    UnkScanHit_l69fbf4& operator=(const UnkScanHit_l69fbf4& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        fraction = o.fraction;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkScanHit_l69fbf4) == 0x48, "UnkScanHit_l69fbf4 layout");

// The hit query the sweep fills.
struct UnkScanQuery_l69fbf4 {
    void** vtable;
    UnkScanHit_l69fbf4 hit;
    bool field_0x50;

    UnkScanQuery_l69fbf4() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkScanQuery_l69fbf4() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkScanMovement_l69fbf4 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkScourgeAI_ovb0115;
struct UnkProbeQuery_l6a01f8;

struct UnkScanAI_l69fbf4 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
};

bool fn_710069fe28(UnkScourgeAI_ovb0115* self, f32 angle, f32 range, f32 width, const base::math::Vector3* pos,
                   const base::math::Vector3* forward, const base::math::Vector3* up, u32 mask,
                   UnkProbeQuery_l6a01f8* query, f32* distance, bool flag);

bool fn_710069fbf4(UnkScourgeAI_ovb0115* self, f32 angle, f32 range, f32 width, const base::math::Vector3* pos,
                   const base::math::Vector3* forward, const base::math::Vector3* up, f32* distance) {
    *distance = 3.40282347e+38f;
    UnkScanHit_l69fbf4 hit;
    UnkScanAI_l69fbf4* ai = reinterpret_cast<UnkScanAI_l69fbf4*>(self);
    UnkScanMovement_l69fbf4* movement = static_cast<UnkScanMovement_l69fbf4*>(ai->actor->field_0x218);
    if (!movement)
        return false;
    u32 mask = movement->mask | 0x20;
    UnkScanQuery_l69fbf4 query;
    if (!fn_710069fe28(self, angle, range, width, pos, forward, up, mask,
                       reinterpret_cast<UnkProbeQuery_l6a01f8*>(&query), distance, false))
        return false;
    hit = query.hit;
    UnkScanObject_l69fbf4* object = hit.object.ptr;
    if (!object)
        return false;
    UnkScanEntity_l69fbf4* entity = object->entity;
    if (!entity)
        return false;
    UnkScanComponent_l69fbf4* component = entity->component;
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()))
        return false;
    UnkActor* owner = component->owner;
    if (!owner)
        return false;
    return owner == fn_7100d7c990(ai->actor);
}
