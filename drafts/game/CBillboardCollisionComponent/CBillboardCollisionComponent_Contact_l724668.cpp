// CBillboardCollisionComponent's unit (tools/tu_map.py): finds the contact between a shape's circle and the
// circles of the queried billboard's keys that lies nearest a reference point. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCircle2D.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU357.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "game/UnkVec3Result.h"
#include "game/UnkVec3fOps.h"
#include "game/malloc.h"
#include "types.h"
#include "base/UnkCountedArray.h"

struct UnkStruct_71007455dc;

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// The query's outcome: 1 found, 2 not.
struct UnkQueryResult_l724668 {
    s32 value;
    UnkQueryResult_l724668(s32 v) : value(v) {}
    UnkQueryResult_l724668(const UnkQueryResult_l724668& o) : value(o.value) {}
};

struct UnkBox_l724668 {
    Vector3 min;
    Vector3 max;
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

// A contact: where it is, two normals, and its flags (bit 3: valid).
struct UnkContactPoint {
    Vector3 point;
    Vector3 normal_a;
    Vector3 normal_b;
    u32 field_0x24;
    u32 flags;

    UnkContactPoint() = default;
    UnkContactPoint(const Vector3& p, const Vector3& a, const Vector3& b, u32 f24, u32 f)
        : point(p), normal_a(a), normal_b(b), field_0x24(f24), flags(f) {}
    UnkContactPoint& operator=(const UnkContactPoint& o) {
        point.x = o.point.x;
        point.y = o.point.y;
        point.z = o.point.z;
        normal_a = o.normal_a;
        normal_b = o.normal_b;
        field_0x24 = o.field_0x24;
        flags = o.flags;
        return *this;
    }
};
static_assert(sizeof(UnkContactPoint) == 0x2c, "UnkContactPoint layout");

static inline CVector3D Moved_l724668(const Vector3& position, const UnkVec3Result& offset) {
    return {position.x + offset.x, position.y + offset.y, position.z + offset.z};
}

UnkQueryResult_l724668 fn_7100724668(UnkBillboardCollision_l724668* self, UnkQuery_l724668* query, const void*,
                                     UnkShape_l724668* shape, UnkTransform_l724668* transform,
                                     UnkContactPoint& out, void* arg, const Vector3& origin) {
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

    const Vector3 position(transform->m[0][3], transform->m[1][3], transform->m[2][3]);
    UnkCircle2D shapeCircle;
    {
        CVector2D projected;
        fn_710007b430(&projected, &static_cast<const CVector3D&>(Moved_l724668(position, shape->GetCenterOffset())));
        shapeCircle.x = projected.x;
        shapeCircle.y = projected.y;
        shapeCircle.radius = size;
    }
    UnkCircle2D keyCircle = {0.0f, 0.0f, 0.0f};
    UnkBillboardDef_l724668* def = self->billboards->data->def;
    UnkBillboardDef_l724668* billboard = fn_710009d50c(def->GetClass(), fn_710072be34()) ? def : nullptr;
    keyCircle.radius = billboard->margin;

    UnkBillboardSetData_l724668* data = self->billboards->data;
    UnkBillboardItem_l724668* item = nullptr;
    if (data->count > index) {
        if (data->items)
            item = &data->items[index];
    }
    if (item->keyCount == 0)
        return 2;

    UnkContactPoint best = {Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), 0, 0};
    f32 bestDist = 3.4028235e38f;
    for (u64 i = 0; i < item->keyCount; ++i) {
        UnkSwarmMember_ovb6* key = item->keys[i];
        if (key && !fn_7100744e1c(key))
            continue;
        {
            UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(key));
            fn_710007b444(&keyCircle, reinterpret_cast<const UnkVec3*>(&pos));
        }

        UnkContactPoint hit = {Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), 0, 0};
        base::UnkCountedArray<UnkContactPoint, 2> buffer;
        buffer.count = 0;
        if (fn_7100127720(&shapeCircle, keyCircle, reinterpret_cast<UnkContactBuffer<2>*>(&buffer), true)) {
            for (const UnkContactPoint *contact = buffer.begin(), *end = buffer.end(); contact != end; ++contact) {
                if (contact->flags & 8) {
                    f32 dist = DistanceSq(contact->point - origin, out.point);
                    if (dist < bestDist) {
                        best = hit;  // as the original does: the swept contact, still empty here
                        bestDist = dist;
                    }
                }
            }
        }
        if (fn_710012dd70(&shapeCircle, arg, keyCircle, &hit) && (hit.flags & 8)) {
            f32 dist = DistanceSq(hit.point - origin, out.point);
            if (dist < bestDist) {
                bestDist = dist;
                best = hit;
            }
        }
    }

    if (bestDist < 3.4028235e38f) {
        best.point = best.point - origin;
        best.flags |= 8;
        out = best;
        return 1;
    }
    return 2;
}
