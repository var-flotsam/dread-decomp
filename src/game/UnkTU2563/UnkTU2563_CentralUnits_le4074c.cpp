// Unit 2563 (minimap data): rebuilds the outline record of every central unit (points moved by the linked
// object's position and flattened to one height, then their 2D bounds), then the bounds of all of them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkGameManager.h"
#include "game/UnkMinMaxBox2D.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU365.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkBoundsRec_b0223;

struct UnkMinimapPlace_le4074c {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
    u8 pad_0x38[0xc];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64

    CVector3D Position() const { return {x, y, z}; }
};

struct UnkMinimapShape_le4074c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
    u8 pad_0x8[0xa0];
    u8 field_0xa8[1];
};

struct UnkMinimapTracker_le4074c {
    u8 pad_0x0[0x30];
    UnkMinimapShape_le4074c* shape;  // 0x30
};

inline CVector2D Min_le4074c(const CVector2D& a, const CVector2D& b) {
    return {a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y};
}

inline CVector2D Max_le4074c(const CVector2D& a, const CVector2D& b) {
    return {a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y};
}

inline void Splat_le4074c(CVector2D& out, const f32& value) {
    out.x = value;
    out.y = value;
}

static inline void Reset(UnkMinMaxBox2D& bounds) {
    Splat_le4074c(bounds.min, __FLT_MAX__);
    bounds.max = {-__FLT_MAX__, -__FLT_MAX__};
}

static inline void Add(UnkMinMaxBox2D& bounds, const CVector2D& v) {
    bounds.min = Min_le4074c(bounds.min, v);
    bounds.max = Max_le4074c(bounds.max, v);
}

struct UnkMinimapRecord_le4074c {
    CVector3D* points;  // 0x0
    u32 count;          // 0x8
    u8 pad_0xc[0x1c];
    u8 field_0x28[0x28];
    UnkMinMaxBox2D bounds;  // 0x50

    CVector3D* begin() const { return points; }
    CVector3D* end() const { return points + count; }
};
static_assert(sizeof(UnkMinimapRecord_le4074c) == 0x60, "record size");

struct UnkMinimapRecords_le4074c {
    UnkMinimapRecord_le4074c* data;  // 0x0
    u8 pad_0x8[0x8];
    u32 count;  // 0x10
    u8 pad_0x14[0x14];

    UnkMinimapRecord_le4074c* begin() const { return data; }
    UnkMinimapRecord_le4074c* end() const { return data + count; }
};

struct UnkMinimapData_le4074c {
    u8 pad_0x0[0x6028];
    UnkMinimapRecords_le4074c records;  // 0x6028
    u8 pad_0x6050[0x2f8];
    UnkMinMaxBox2D bounds;  // 0x6348
};
static_assert(__builtin_offsetof(UnkMinimapData_le4074c, bounds) == 0x6348, "layout");

struct UnkCentralUnitComp_le4074c : ReflectedObject {
    u8 pad_0x8[0x10];
    UnkMinimapPlace_le4074c* owner;  // 0x18
    u8 pad_0x20[0x588];
    u8 field_0x5a8[8];
};

inline void Rebuild(UnkMinimapRecord_le4074c* rec, UnkMinimapPlace_le4074c* place) {
    CVector3D* v = rec->points;
    CVector3D* e = v + rec->count;
    if (v != e) {
        CVector3D offset = place->Position();
        for (; v != e; ++v) {
            if (fn_7100deabe4(g_unk_7101d47310)) {
                v->x += offset.x;
                v->y += offset.y;
                v->z += offset.z;
            }
            v->z = 150.0f;
        }
    }
    Reset(rec->bounds);
    for (CVector3D& q : *rec) {
        CVector2D p;
        fn_710007b430(&p, &q);
        Add(rec->bounds, p);
    }
}

void fn_7100e4074c(UnkMinimapData_le4074c* self) {
    UnkCentralUnitList* units = fn_7100772c98();
    for (UnkCentralUnitEntry **it = units->data, **end = it + units->count; it != end; ++it) {
        UnkCentralUnitEntry* entry = *it;
        if (!entry)
            continue;
        ReflectedObject* object = entry->object;
        if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_710076cf58()))
            continue;
        UnkCentralUnitComp_le4074c* comp = static_cast<UnkCentralUnitComp_le4074c*>(object);
        UnkMinimapRecord_le4074c* rec =
            reinterpret_cast<UnkMinimapRecord_le4074c*>(fn_7100e44f58(&self->records, &comp->owner->id));

        UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(comp->field_0x5a8));
        UnkMinimapPlace_le4074c* place =
            target ? static_cast<UnkMinimapPlace_le4074c*>(target->field_0x10) : nullptr;
        UnkMinimapShape_le4074c* shape = reinterpret_cast<UnkMinimapTracker_le4074c*>(fn_710028aca8(place))->shape;
        if (shape && shape->vf_0x18() == 0x10)
            fn_7100131020(shape->field_0xa8, reinterpret_cast<UnkBoundsRec_b0223*>(rec), rec->field_0x28, true);
        Rebuild(rec, place);
    }

    Reset(self->bounds);
    for (const UnkMinimapRecord_le4074c& rec : self->records) {
        for (CVector3D& q : rec) {
            CVector2D p;
            fn_710007b430(&p, &q);
            Add(self->bounds, p);
        }
    }
}
