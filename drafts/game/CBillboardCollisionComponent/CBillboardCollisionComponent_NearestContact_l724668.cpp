// CBillboardCollisionComponent's unit (tools/tu_map.py): finds, among the keys of the billboard the query
// names, the contact of the shape's circle with the key's circle that lies nearest a reference point.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCircle2D.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU357.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "game/UnkVec3Result.h"
#include "game/malloc.h"
#include "types.h"

struct UnkStruct_71007455dc;

// The query's outcome: 1 found, 2 not.
struct UnkQueryResult_l724668 {
    s32 value;
    UnkQueryResult_l724668(s32 v) : value(v) {}
    UnkQueryResult_l724668(const UnkQueryResult_l724668& o) : value(o.value) {}
};

struct UnkBox_l724668 {
    base::math::Vector3 min;
    base::math::Vector3 max;
};

// A collision shape: its kind (vf_0x18), its bounds (vf_0x28), its centre offset (vf_0x68), and for
// kind 2 a radius at +0xa8.
struct UnkShape_l724668 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
    virtual void vf_0x20();
    virtual UnkBox_l724668 GetBounds(const void* transform);
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual UnkVec3Result GetCenterOffset();
    u8 field_0x8[0xa0];
    f32 radius;  // 0xa8
};

struct UnkBillboardDef_l724668 {
    virtual const base::reflection::CType* GetClass();
    u8 pad_0x8[0x58];
    f32 margin;  // 0x60
};

struct UnkBillboardItem_l724668 {
    u8 pad_0x0[0xb8];
    UnkSwarmMember_ovb6** keys;  // 0xb8
    u32 keyCount;                // 0xc0
    u8 pad_0xc4[0x84];
};
static_assert(sizeof(UnkBillboardItem_l724668) == 0x148, "UnkBillboardItem_l724668 layout");

struct UnkBillboardSetData_l724668 {
    u8 pad_0x0[0x10];
    UnkBillboardDef_l724668* def;  // 0x10
    u8 pad_0x18[0x38];
    UnkBillboardItem_l724668* items;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;  // 0x110
};

struct UnkBillboardSet_l724668 {
    u8 pad_0x0[0x10];
    UnkBillboardSetData_l724668* data;  // 0x10
};

struct UnkBillboardCollision_l724668 {
    u8 pad_0x0[0x130];
    UnkBillboardSet_l724668* billboards;  // 0x130
};

struct UnkQuery_l724668 {
    u8 pad_0x0[0x88];
    s32 billboard;  // 0x88
};

// A 3x4 transform; the position is its last column.
struct UnkTransform_l724668 {
    f32 m[3][4];
};

// A contact: where it is, the rest of its data, and its flags (bit 3: valid).
struct UnkContactPoint {
    f32 x, y, z;
    u32 data[7];
    u32 flags;
};

template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPoint points[N];
};

static inline f32 DistanceSq3D(const UnkContactPoint& c, const UnkVec3* origin, const UnkContactPoint* ref) {
    f32 dx = c.x - origin->x - ref->x;
    f32 dy = c.y - origin->y - ref->y;
    f32 dz = c.z - origin->z - ref->z;
    return dx * dx + dy * dy + dz * dz;
}

UnkQueryResult_l724668 fn_7100724668(UnkBillboardCollision_l724668* self, UnkQuery_l724668* query, const void*,
                                     UnkShape_l724668* shape, UnkTransform_l724668* transform,
                                     UnkContactPoint* out, void* arg, const UnkVec3* origin) {
    s32 index = query->billboard;
    if (index == -1)
        return 2;

    // The shape's size: a sphere's radius, else the larger half-side of its bounds.
    s32 kind = shape->GetKind();
    f32 size;
    if (shape && kind == 2) {
        size = shape->radius;
    } else {
        UnkBox_l724668 bounds = shape->GetBounds(shape->field_0x8);
        f32 hy = (bounds.max.y - bounds.min.y) * 0.5f;
        f32 hx = (bounds.max.x - bounds.min.x) * 0.5f;
        size = hx > hy ? hx : hy;
    }

    UnkBillboardSetData_l724668* data = self->billboards->data;
    UnkBillboardDef_l724668* def = data->def;
    f32 margin;
    UnkCircle2D shapeCircle;
    UnkCircle2D keyCircle;
    {
        f32 tx = transform->m[0][3];
        f32 ty = transform->m[1][3];
        f32 tz = transform->m[2][3];
        UnkVec3Result offset = shape->GetCenterOffset();
        UnkVec3Result at(tx + offset.x, ty + offset.y, tz + offset.z);
        base::math::CVector2D at2;
        fn_710007b430(&at2, reinterpret_cast<const base::math::CVector3D*>(&at));
        shapeCircle.x = at2.x;
        shapeCircle.y = at2.y;
        shapeCircle.radius = size;
    }
    keyCircle.x = 0.0f;
    keyCircle.y = 0.0f;
    keyCircle.radius = 0.0f;
    UnkBillboardDef_l724668* billboard = fn_710009d50c(def->GetClass(), fn_710072be34()) ? def : nullptr;
    keyCircle.radius = billboard->margin;

    UnkBillboardItem_l724668* item;
    if (data->count > index)
        item = data->items ? &data->items[index] : nullptr;
    else
        item = nullptr;
    if (item->keyCount == 0)
        return 2;

    f32 bestDist = 3.4028235e38f;
    UnkContactPoint best = {};
    for (u64 i = 0; i < item->keyCount; ++i) {
        UnkSwarmMember_ovb6* key = item->keys[i];
        if (key && !fn_7100744e1c(key))
            continue;
        UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(key));
        fn_710007b444(&keyCircle, reinterpret_cast<const UnkVec3*>(&pos));

        UnkContactBuffer<2> buffer;
        buffer.count = 0;
        UnkContactPoint hit = {};
        if (fn_7100127720(&shapeCircle, keyCircle, &buffer, true)) {
            for (u32 j = 0; j < buffer.count; ++j) {
                const UnkContactPoint& c = buffer.points[j];
                if (!(c.flags & 8))
                    continue;
                f32 d = DistanceSq3D(c, origin, out);
                if (d < bestDist) {
                    bestDist = d;
                    best = c;
                }
            }
        }
        if (fn_710012dd70(&shapeCircle, arg, keyCircle, &hit) && (hit.flags & 8)) {
            f32 d = DistanceSq3D(hit, origin, out);
            if (d < bestDist) {
                bestDist = d;
                best = hit;
            }
        }
    }

    if (!(bestDist < 3.4028235e38f))
        return 2;
    out->x = best.x - origin->x;
    out->y = best.y - origin->y;
    out->z = best.z - origin->z;
    for (u32 k = 0; k < 7; ++k)
        out->data[k] = best.data[k];
    out->flags = best.flags | 8;
    return 1;
}
