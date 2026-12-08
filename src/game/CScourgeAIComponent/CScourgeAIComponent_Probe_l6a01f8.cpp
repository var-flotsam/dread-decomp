// CScourgeAIComponent's unit: runs the AI's sweep (fn_710069fe28) with the owner's movement collision mask
// and says whether it hit; the closest distance goes to `distance` (FLT_MAX when nothing is hit).
// Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/math/Vector3.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkTU365.h"
#include "types.h"

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkProbeRef_l6a01f8 {
    base::RefCounted* ptr;

    UnkProbeRef_l6a01f8() : ptr(nullptr) {}
    ~UnkProbeRef_l6a01f8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkProbeRef_l6a01f8& operator=(const UnkProbeRef_l6a01f8& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkProbeVec_l6a01f8 {
    f32 x, y, z;

    UnkProbeVec_l6a01f8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkProbeVec_l6a01f8& operator=(const UnkProbeVec_l6a01f8& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes).
struct UnkProbeHit_l6a01f8 {
    UnkProbeRef_l6a01f8 object;
    UnkProbeRef_l6a01f8 field_0x8;
    s32 id;
    UnkProbeVec_l6a01f8 point;
    UnkProbeVec_l6a01f8 field_0x20;
    UnkProbeVec_l6a01f8 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkProbeHit_l6a01f8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
    UnkProbeHit_l6a01f8& operator=(const UnkProbeHit_l6a01f8& o) {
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
static_assert(sizeof(UnkProbeHit_l6a01f8) == 0x48, "UnkProbeHit_l6a01f8 layout");

// The hit query the sweep fills.
struct UnkProbeQuery_l6a01f8 {
    void** vtable;
    UnkProbeHit_l6a01f8 hit;
    bool field_0x50;

    UnkProbeQuery_l6a01f8() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkProbeQuery_l6a01f8() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkProbeMovement_l6a01f8 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkProbeActor_l6a01f8 {
    u8 pad_0x0[0x218];
    UnkProbeMovement_l6a01f8* movement;  // 0x218
};

struct UnkScourgeAI_ovb0115;

struct UnkProbeAI_l6a01f8 {
    u8 pad_0x0[0x30];
    UnkProbeActor_l6a01f8* actor;  // 0x30
};

bool fn_710069fe28(UnkScourgeAI_ovb0115* self, f32 angle, f32 range, f32 width, const base::math::Vector3* pos,
                   const base::math::Vector3* forward, const base::math::Vector3* up, u32 mask,
                   UnkProbeQuery_l6a01f8* query, f32* distance, bool flag);

bool fn_71006a01f8(UnkScourgeAI_ovb0115* self, f32 angle, f32 range, f32 width, const base::math::Vector3* pos,
                   const base::math::Vector3* forward, const base::math::Vector3* up, f32* distance, bool flag) {
    *distance = 3.40282347e+38f;
    UnkProbeHit_l6a01f8 hit;
    UnkProbeMovement_l6a01f8* movement = reinterpret_cast<UnkProbeAI_l6a01f8*>(self)->actor->movement;
    if (!movement)
        return false;
    u32 mask = movement->mask;
    UnkProbeQuery_l6a01f8 query;
    bool found = false;
    if (fn_710069fe28(self, angle, range, width, pos, forward, up, mask, &query, distance, false)) {
        hit = query.hit;
        found = true;
    }
    return found;
}
