// CQuetzoaAIComponent's unit: the point of the owner's path that is nearest to a point. Copies the
// path, finds the nearest segment (fn_7101059fec) and takes its point (fn_71010596ac); with no path
// the point comes back as it came in. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/SLogicPathNode.h"
#include "game/UnkMinimapPathPoint.h"
#include "game_s2/UnkItem50.h"
#include "types.h"

using base::math::CVector3D;

struct UnkPathShapes;
void fn_7101059fec(UnkPathShapes* self, const CVector3D* p, s32* shape, s32* segment, f32* t, f32* distance);

// A point of a path (0x20 bytes, polymorphic).
struct UnkPathNode_l64b0b4 {
    virtual void vf_0x0();
    virtual ~UnkPathNode_l64b0b4();
    u8 pad_0x8[0x18];
};

// A copy of a path item that frees its points when it goes.
struct UnkPathCopy_l64b0b4 {
    void** vtable;
    UnkSub field_0x8;
    u8 field_0x30;
    u8 pad_0x31[3];
    u64_a4 field_0x34;
    u64_a4 field_0x3c;
    u64_a4 field_0x44;

    explicit UnkPathCopy_l64b0b4(const UnkItem& other) {
        vtable = g_unk_7101cac938 + 2;
        fn_71003c00b0(&field_0x8, &other.field_0x8);
        field_0x30 = other.field_0x30;
        field_0x34 = 0;
        field_0x3c = 0;
        field_0x44 = 0;
    }
    ~UnkPathCopy_l64b0b4() {
        vtable = g_unk_7101cac938 + 2;
        reinterpret_cast<base::global::CRntVector<UnkPathNode_l64b0b4>*>(&field_0x8)->Free();
    }
};

struct UnkPathOwner_l64b0b4 {
    u8 pad_0x0[0x30];
    u8 field_0x30[0x10];
    UnkItem* item;  // 0x40
};

struct UnkPathHandle_l64b0b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Load();
    u32 field_0x8;
    UnkPathOwner_l64b0b4* owner;  // 0x10
};

struct UnkQuetzoaAI_l64b0b4 {
    u8 pad_0x0[0x14ac0];
    UnkPathHandle_l64b0b4* path;  // 0x14ac0
};

UnkMinimapPathPoint fn_710064b0b4(UnkQuetzoaAI_l64b0b4* self, const CVector3D* point) {
    UnkMinimapPathPoint result;
    result.v.x = point->x;
    result.v.y = point->y;
    result.v.z = point->z;
    UnkPathHandle_l64b0b4* handle = self->path;
    if (!handle)
        return result;
    UnkPathOwner_l64b0b4* owner = handle->owner;
    if (handle->field_0x8 == 0)
        handle->Load();
    if (!owner)
        return result;
    UnkPathShapes* shapes = reinterpret_cast<UnkPathShapes*>(owner->field_0x30);
    UnkPathCopy_l64b0b4 copy(*owner->item);
    s32 segment;
    s32 shape;
    f32 t;
    f32 distance;
    fn_7101059fec(shapes, point, &shape, &segment, &t, &distance);
    result = fn_71010596ac(&copy, segment, t);
    return result;
}
