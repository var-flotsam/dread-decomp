// Unit 2563 (minimap data): rebuilds the outline of every central unit's room record (points moved by the
// linked object's position and flattened to one height, then their 2D bounds), then the bounds of all records.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkRecord60_7100e5493c;
UnkRecord60_7100e5493c* fn_7100e44f58(void* self, const u64* key);
struct UnkBoundsRec_b0223;
void fn_7100131020(void* shape, UnkBoundsRec_b0223* rec, void* v, bool flag);

struct UnkMinimapPlace_le4074c {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
    u8 pad_0x38[0xc];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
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

struct UnkMinimapBounds_le4074c {
    CVector2D min;
    CVector2D max;

    void Reset() {
        min.x = __FLT_MAX__;
        min.y = __FLT_MAX__;
        max = {-__FLT_MAX__, -__FLT_MAX__};
    }

    void Add(const CVector2D& v) {
        min.x = min.x < v.x ? min.x : v.x;
        min.y = min.y < v.y ? min.y : v.y;
        max.x = max.x > v.x ? max.x : v.x;
        max.y = max.y > v.y ? max.y : v.y;
    }
};

struct UnkMinimapRecord_le4074c {
    CVector3D* points;  // 0x0
    u32 count;          // 0x8
    u8 pad_0xc[0x1c];
    u8 field_0x28[0x28];
    UnkMinimapBounds_le4074c bounds;  // 0x50
};
static_assert(sizeof(UnkMinimapRecord_le4074c) == 0x60, "record size");

struct UnkMinimapData_le4074c {
    u8 pad_0x0[0x6028];
    UnkMinimapRecord_le4074c* records;  // 0x6028
    u8 pad_0x6030[0x8];
    u32 recordCount;  // 0x6038
    u8 pad_0x603c[0x30c];
    UnkMinimapBounds_le4074c bounds;  // 0x6348
};

struct UnkCentralUnitComp_le4074c : base::reflection::ReflectedObject {
    u8 pad_0x8[0x10];
    UnkMinimapPlace_le4074c* owner;  // 0x18
    u8 pad_0x20[0x588];
    u8 field_0x5a8[8];
};

void fn_7100e4074c(UnkMinimapData_le4074c* self) {
    UnkCentralUnitList* list = fn_7100772c98();
    for (UnkCentralUnitEntry **it = list->data, **end = list->data + list->count; it != end; ++it) {
        UnkCentralUnitEntry* entry = *it;
        if (!entry)
            continue;
        base::reflection::ReflectedObject* object = entry->object;
        if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_710076cf58()))
            continue;
        UnkCentralUnitComp_le4074c* comp = static_cast<UnkCentralUnitComp_le4074c*>(object);
        UnkMinimapRecord_le4074c* rec = reinterpret_cast<UnkMinimapRecord_le4074c*>(
            fn_7100e44f58(&self->records, &comp->owner->id));

        UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(comp->field_0x5a8));
        UnkMinimapPlace_le4074c* place =
            target ? static_cast<UnkMinimapPlace_le4074c*>(target->field_0x10) : nullptr;
        UnkMinimapShape_le4074c* shape = reinterpret_cast<UnkMinimapTracker_le4074c*>(fn_710028aca8(place))->shape;
        if (shape && shape->vf_0x18() == 0x10)
            fn_7100131020(shape->field_0xa8, reinterpret_cast<UnkBoundsRec_b0223*>(rec), rec->field_0x28, true);

        if (rec->count != 0) {
            f32 px = place->x, py = place->y, pz = place->z;
            for (CVector3D *v = rec->points, *e = v + rec->count; v != e; ++v) {
                if (fn_7100deabe4(g_unk_7101d47310)) {
                    v->x += px;
                    v->y += py;
                    v->z += pz;
                }
                v->z = 150.0f;
            }
        }

        UnkMinimapBounds_le4074c& b = rec->bounds;
        b.Reset();
        for (CVector3D *q = rec->points, *e = q + rec->count; q != e; ++q) {
            CVector2D v;
            fn_710007b430(&v, q);
            b.Add(v);
        }
    }

    UnkMinimapBounds_le4074c& all = self->bounds;
    all.Reset();
    for (UnkMinimapRecord_le4074c *r = self->records, *re = r + self->recordCount; r != re; ++r) {
        for (CVector3D *q = r->points, *e = q + r->count; q != e; ++q) {
            CVector2D v;
            fn_710007b430(&v, q);
            all.Add(v);
        }
    }
}
