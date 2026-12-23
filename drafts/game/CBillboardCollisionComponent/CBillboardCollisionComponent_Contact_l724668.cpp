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
};
static_assert(sizeof(UnkContactPoint) == 0x2c, "UnkContactPoint layout");

template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPoint points[N];
};

// Walks the valid contacts of a buffer.
struct UnkValidContact_l724668 {
    const UnkContactPoint* contact;
    const UnkContactPoint* end;

    UnkValidContact_l724668(const UnkContactPoint* first, const UnkContactPoint* last) : contact(first), end(last) {
        Skip();
    }
    void Skip() {
        while (contact != end && !(contact->flags & 8))
            ++contact;
    }
    void Next() {
        ++contact;
        Skip();
    }
};

static inline UnkCircle2D MakeCircle_l724668(const CVector3D& center, f32 radius) {
    CVector2D projected;
    fn_710007b430(&projected, &center);
    return {projected.x, projected.y, radius};
}

UnkQueryResult_l724668 fn_7100724668(UnkBillboardCollision_l724668* self, UnkQuery_l724668* query, const void*,
                                     UnkShape_l724668* shape, UnkTransform_l724668* transform,
                                     UnkContactPoint* out, void* arg, const Vector3* origin) {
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

    UnkCircle2D shapeCircle;
    UnkCircle2D keyCircle;
    {
        const CVector3D position = {transform->m[0][3], transform->m[1][3], transform->m[2][3]};
        const UnkVec3Result offset = shape->GetCenterOffset();
        const CVector3D center = {position.x + offset.x, position.y + offset.y, position.z + offset.z};
        shapeCircle = MakeCircle_l724668(center, size);
    }
    keyCircle = {0.0f, 0.0f, 0.0f};
    UnkBillboardDef_l724668* def = self->billboards->data->def;
    UnkBillboardDef_l724668* billboard = fn_710009d50c(def->GetClass(), fn_710072be34()) ? def : nullptr;
    keyCircle.radius = billboard->margin;

    UnkBillboardSetData_l724668* data = self->billboards->data;
    UnkBillboardItem_l724668* item;
    if (data->count > index)
        item = data->items ? &data->items[index] : nullptr;
    else
        item = nullptr;
    if (item->keyCount == 0)
        return 2;

    f32 bestDist = 3.4028235e38f;
    UnkContactPoint best = {Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), 0, 0};
    for (u64 i = 0; i < item->keyCount; ++i) {
        UnkSwarmMember_ovb6* key = item->keys[i];
        if (key && !fn_7100744e1c(key))
            continue;
        UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(key));
        fn_710007b444(&keyCircle, reinterpret_cast<const UnkVec3*>(&pos));

        UnkContactBuffer<2> buffer;
        buffer.count = 0;
        UnkContactPoint hit = {Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), 0,
                               0};
        if (fn_7100127720(&shapeCircle, keyCircle, &buffer, true)) {
            for (UnkValidContact_l724668 it(buffer.points, buffer.points + buffer.count); it.contact != it.end;
                 it.Next()) {
                f32 dist = DistanceSq(it.contact->point - *origin, out->point);
                if (dist < bestDist) {
                    bestDist = dist;
                    best = hit;
                }
            }
        }
        if (fn_710012dd70(&shapeCircle, arg, keyCircle, &hit) && (hit.flags & 8)) {
            f32 dist = DistanceSq(hit.point - *origin, out->point);
            if (dist < bestDist) {
                bestDist = dist;
                best = hit;
            }
        }
    }

    if (bestDist < 3.4028235e38f) {
        *out = best;
        out->point = best.point - *origin;
        out->flags |= 8;
        return 1;
    }
    return 2;
}
