// CBillboardCollisionComponent's unit (tools/tu_map.py): collects the keys of a billboard that touch a
// shape's circle (centred on the shape's position, its size as radius) against the billboard's margin circle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCircle2D.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3Result.h"
#include "game/malloc.h"
#include "types.h"

struct UnkStruct_71007455dc;

struct UnkBox_l724aa8 {
    base::math::Vector3 min;
    base::math::Vector3 max;
};

// A collision shape: its kind (vf_0x18), its bounds (vf_0x28), its offset (vf_0x68), and for kind 2 a radius.
struct UnkShape_l724aa8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
    virtual void vf_0x20();
    virtual UnkBox_l724aa8 GetBounds(const void* transform);
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual base::math::Vector3 GetOffset();
    u8 field_0x8[0xa0];
    f32 radius;  // 0xa8
};

struct UnkBillboardDef_l724aa8 {
    virtual const base::reflection::CType* GetClass();
    u8 pad_0x8[0x58];
    f32 margin;  // 0x60
};

struct UnkBillboardItem_l724aa8 {
    u8 pad_0x0[0xb8];
    UnkUnit2560Element** keys;  // 0xb8
    u32 keyCount;                // 0xc0
};

struct UnkBillboardSetData_l724aa8 {
    u8 pad_0x0[0x10];
    UnkBillboardDef_l724aa8* def;  // 0x10
};

struct UnkBillboardSet_l724aa8 {
    u8 pad_0x0[0x10];
    UnkBillboardSetData_l724aa8* data;  // 0x10
};

struct UnkBillboardCollision_l724aa8 {
    u8 pad_0x0[0x130];
    UnkBillboardSet_l724aa8* billboards;  // 0x130
};

// A 3x4 transform; the position is its last column.
struct UnkTransform_l724aa8 {
    f32 m[3][4];
};

// One contact point (0x2c bytes) and a buffer of two.
struct UnkContact_l724aa8 {
    f32 field_0x0[11];
};
struct UnkContacts_l724aa8 {
    u32 count;
    UnkContact_l724aa8 points[2];
};

base::global::CRntVector<UnkUnit2560Element*> fn_7100724aa8(UnkBillboardCollision_l724aa8* self,
                                                             UnkBillboardItem_l724aa8* item,
                                                             UnkShape_l724aa8* shape,
                                                             UnkTransform_l724aa8* transform, void* arg) {
    base::global::CRntVector<UnkUnit2560Element*> touching(0xf);
    if (!item)
        return touching;

    // The shape's size: a sphere's radius, else the larger half-side of its bounds.
    s32 kind = shape->GetKind();
    f32 size;
    if (shape && kind == 2) {
        size = shape->radius;
    } else {
        UnkBox_l724aa8 bounds = shape->GetBounds(shape->field_0x8);
        f32 hy = (bounds.max.y - bounds.min.y) * 0.5f;
        f32 hx = (bounds.max.x - bounds.min.x) * 0.5f;
        size = hx > hy ? hx : hy;
    }

    UnkCircle2D shapeCircle;
    {
        f32 px = transform->m[0][3];
        f32 py = transform->m[1][3];
        f32 pz = transform->m[2][3];
        base::math::CVector2D center2;
        {
            base::math::CVector3D center;
            base::math::Vector3 offset = shape->GetOffset();
            center.x = px + offset.x;
            center.y = py + offset.y;
            center.z = pz + offset.z;
            fn_710007b430(&center2, &center);
        }
        shapeCircle = {center2.x, center2.y, size};
    }
    UnkCircle2D keyCircle = {0.0f, 0.0f, 0.0f};

    UnkBillboardDef_l724aa8* def = self->billboards->data->def;
    UnkBillboardDef_l724aa8* billboard = fn_710009d50c(def->GetClass(), fn_710072be34()) ? def : nullptr;
    keyCircle.radius = billboard->margin;

    for (u64 i = 0; i < item->keyCount; ++i) {
        UnkUnit2560Element* key = item->keys[i];
        if (key && !fn_7100744e1c(key))
            continue;
        {
            UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(key));
            fn_710007b444(&keyCircle, reinterpret_cast<const UnkVec3*>(&pos));
        }
        UnkContacts_l724aa8 contacts;
        contacts.count = 0;
        if (fn_7100127720(&shapeCircle, keyCircle, reinterpret_cast<UnkContactBuffer<2>*>(&contacts), true)) {
            touching.PushBack(key);
        } else {
            UnkContact_l724aa8 point = {};
            if (fn_710012dd70(&shapeCircle, arg, keyCircle, reinterpret_cast<UnkContactPoint*>(&point)))
                touching.PushBack(key);
        }
    }
    return touching;
}
