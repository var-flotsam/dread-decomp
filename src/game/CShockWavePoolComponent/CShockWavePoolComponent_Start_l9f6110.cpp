// CShockWavePoolComponent unit. fn_71009f6110: starts the pool from its parameters: drops the start
// point onto the floor below, offsets it along the segment's normal, places the owner there, and loads
// the pool's model turned to the floor's slope with its two extents set as shader parameters; on a
// floor too steep (or a refused start) it hides the model instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/UnkSegment2D.h"
#include "game/CSpittailMagmaBallMovementComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkShockWavePoolMember.h"
#include "game/UnkTU108.h"
#include "game/UnkTU127.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU341.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::CVector4D;

// The pool's parameters (the member at +0x40 of the component).
struct UnkShockWavePoolParams_l9f6110 {
    u8 pad_0x0[0x10c];
    base::math::Vector3 start;  // 0x10c
    bool drop_to_floor;  // 0x118
    u8 pad_0x119[0x3];
    f32 field_0x11c;
    f32 normal_offset;  // 0x120
    u8 pad_0x124[0x4];
    f32 field_0x128;
    u8 pad_0x12c[0x150 - 0x12c];
    base::global::CFilePathStrId model_path;  // 0x150
    u8 pad_0x158[0x20c - 0x158];
    bool check_slope;  // 0x20c
    u8 pad_0x20d[0x3];
    UnkSegment2D segment;  // 0x210
};
static_assert(sizeof(UnkShockWavePoolParams_l9f6110) == 0x228, "params layout");

// A reference-counted object a hit holds.
struct UnkShockWavePoolRef_l9f6110 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Release();
    u32 ref_count;
};

struct UnkShockWavePoolRefSlot_l9f6110 {
    UnkShockWavePoolRef_l9f6110* ptr;
    UnkShockWavePoolRefSlot_l9f6110() : ptr(nullptr) {}
    ~UnkShockWavePoolRefSlot_l9f6110() {
        UnkShockWavePoolRef_l9f6110* held = ptr;
        if (held && --held->ref_count == 0)
            held->Release();
    }
};

// A floor query's hit: two references, an id, then the point and the rest of the contact.
struct UnkShockWavePoolHit_l9f6110 {
    UnkShockWavePoolRefSlot_l9f6110 slot_a;
    UnkShockWavePoolRefSlot_l9f6110 slot_b;
    u32 id;
    base::math::Vector3 point;
    u32 field_0x20[9];

    UnkShockWavePoolHit_l9f6110() : id(0xffffffff), point(0.0f, 0.0f, 0.0f) {
        for (u32 i = 0; i < 9; i++)
            field_0x20[i] = 0;
    }
};

struct UnkShockWavePoolParam_l9f6110 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

struct UnkShockWavePoolMaterial_l9f6110 {
    u8 pad_0x0[0x14c];
    CVector4D field_0x14c;
    u8 pad_0x15c[0x17c - 0x15c];
    CVector4D field_0x17c;
    u8 pad_0x18c[0x1f0 - 0x18c];
    UnkShockWavePoolParam_l9f6110* field_0x1f0;
    u8 pad_0x1f8[0x208 - 0x1f8];
    UnkShockWavePoolParam_l9f6110* field_0x208;
    u8 pad_0x210[0x240 - 0x210];
    CVector4D field_0x240;
    u8 pad_0x250[0x270 - 0x250];
    CVector4D field_0x270;
    u8 pad_0x280[0x2e0 - 0x280];
    UnkShockWavePoolParam_l9f6110* field_0x2e0;
    u8 pad_0x2e8[0x2f8 - 0x2e8];
    UnkShockWavePoolParam_l9f6110* field_0x2f8;
};

struct UnkShockWavePoolShader_l9f6110 {
    u8 pad_0x0[0x48];
    UnkShockWavePoolMaterial_l9f6110** material;  // 0x48
};

struct UnkShockWavePoolModelData_l9f6110 {
    u8 pad_0x0[0x78];
    UnkShockWavePoolShader_l9f6110* shader;  // 0x78
};

struct UnkShockWavePoolModel_l9f6110 {
    void* vtable;
    u8 node[0x30];  // 0x8, the scene node the render manager takes
    Transform xform;  // 0x38
    u8 pad_0x94[0x138 - 0x94];
    UnkShockWavePoolModelData_l9f6110* data;  // 0x138
};

struct UnkShockWavePoolOwner_l9f6110;
struct UnkShockWavePoolOwnerVtable_l9f6110 {
    u8 pad_0x0[0xd0];
    void (*vf_0xd0)(UnkShockWavePoolOwner_l9f6110* self, const base::math::Vector3* position, bool flag);
};
struct UnkShockWavePoolOwner_l9f6110 {
    const UnkShockWavePoolOwnerVtable_l9f6110* vtable;
};

// The pool's outline, which fn_7100118b94 adds points to.
struct UnkShockWavePoolOutline_l9f6110 {
    u8 pad_0x0[0x8];
    u32 field_0x8;
    u8 pad_0xc[0x28 - 0xc];
    u32 field_0x28;
};

struct UnkShockWavePoolStart_l9f6110 {
    u8 pad_0x0[0x30];
    UnkShockWavePoolOwner_l9f6110* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkShockWavePoolParams_l9f6110 params;  // 0x40
    u8 pad_0x268[0x2a0 - 0x268];
    f32 field_0x2a0;
    u8 pad_0x2a4[0x4];
    UnkShockWavePoolOutline_l9f6110 outline;  // 0x2a8
    bool field_0x2d4;
    bool field_0x2d5;
    u8 pad_0x2d6[0x2f0 - 0x2d6];
    CVector2D position_2d;  // 0x2f0
    u8 pad_0x2f8[0x310 - 0x2f8];
    bool field_0x310;
    bool field_0x311;
    u8 pad_0x312[0x2];
    u32 field_0x314;
    UnkModel_ovb0032* model;  // 0x318
    u8 pad_0x320[0x4];
    bool field_0x324;
};
static_assert(__builtin_offsetof(UnkShockWavePoolStart_l9f6110, field_0x324) == 0x324, "layout");

void fn_71009f6750(UnkShockWavePoolStart_l9f6110* self, const CVector2D* position, const CVector2D* start,
                   const UnkVec2Result* normal, bool* ok);

// How upright a normal is: its dot product with the up axis.
static inline f32 Upness_71009f6110(const UnkVec2Result& n) {
    return n.x * 0.0f + n.y * 1.0f;
}

static inline f32 SafeAcos_71009f6110(f32 c) {
    if (c >= 1.0f)
        return 0.0f;
    if (c <= -1.0f)
        return 3.14159274f;
    return acosf(c);
}
// The point's position in the plane.
static inline void Flatten_71009f6110(CVector2D* out, const base::math::Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(&v));
}

struct UnkFlatPoint_l9f6110 : CVector2D {
    explicit UnkFlatPoint_l9f6110(const base::math::Vector3& v) { Flatten_71009f6110(this, v); }
};

// Copies a point in the plane coordinate by coordinate.
static inline void Copy2D_71009f6110(CVector2D* to, const CVector2D& from) {
    to->x = from.x;
    to->y = from.y;
}

// Adds a point of the plane to the pool's outline.
static inline void AddOutlinePoint_71009f6110(void* outline, const CVector2D& p) {
    base::math::Vector3 point(p.x, p.y, 0.0f);
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

// The segment's slope: the angle between its normal and the up axis.
static inline f32 SlopeAngle_71009f6110(const UnkSegment2D* segment) {
    UnkVec2Result n = fn_7100125e78(segment);
    base::math::Vector3 n3(n.x, n.y, 0.0f);
    return SafeAcos_71009f6110(Dot(n3, base::math::Vector3(0.0f, 1.0f, 0.0f)) / Length(n3));
}

static inline f32 Distance2D_71009f6110(const CVector2D& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}


static inline UnkShockWavePoolModel_l9f6110* Fields_71009f6110(UnkModel_ovb0032* model) {
    return reinterpret_cast<UnkShockWavePoolModel_l9f6110*>(model);
}

static inline UnkShockWavePoolMaterial_l9f6110* Material_71009f6110(UnkModel_ovb0032* model) {
    return *Fields_71009f6110(model)->data->shader->material;
}

static inline void SetParam_71009f6110(CVector4D& field,
                                         UnkShockWavePoolParam_l9f6110* const& param, const CVector4D& value) {
    fn_710007b518(&field, &value);
    if (param)
        *param->value = value;
}

static inline UnkSceneNode* Node_71009f6110(UnkModel* model) {
    return model ? reinterpret_cast<UnkSceneNode*>(reinterpret_cast<UnkShockWavePoolModel_l9f6110*>(model)->node) : nullptr;
}

static inline UnkItemBase_71011a91c4* Item_71009f6110(UnkModel_ovb0032* model) {
    return model ? reinterpret_cast<UnkItemBase_71011a91c4*>(Fields_71009f6110(model)->node) : nullptr;
}

static inline void Hide_71009f6110(UnkShockWavePoolStart_l9f6110* self) {
    if (self->model) {
        fn_71001436a0(reinterpret_cast<UnkModel*>(self->model), 0);
        fn_710014364c(reinterpret_cast<UnkModel*>(self->model), 0);
        fn_71002199d8(g_unk_7101d47300, Item_71009f6110(self->model), 0);
        self->model = nullptr;
    }
    fn_7100232c68(self->owner);
}

// Places the pool and its model; false when the floor is too steep or the start is refused.
static inline bool Place_71009f6110(UnkShockWavePoolStart_l9f6110* self) {
    if (self->params.check_slope && Upness_71009f6110(fn_7100125e78(&self->params.segment)) < 0.7f) {
        return false;
    }
    self->field_0x2a0 = 0.0f;
    if (self->params.field_0x128 != 0.0f)
        self->field_0x2a0 = self->params.field_0x11c / self->params.field_0x128;
    self->field_0x2d4 = false;
    self->field_0x2d5 = true;
    self->outline.field_0x8 = 0;
    self->outline.field_0x28 = 0;
    void* outline = &self->outline;

    CVector2D start;
    base::math::Vector3 pos = self->params.start;
    if (self->params.drop_to_floor) {
        void* floors = g_unk_7101d47310->field_0x608->field_0x820;
        UnkShockWavePoolHit_l9f6110 hit;
        base::math::Vector3 below(pos.x, pos.y - 1500.0f, pos.z);
        if (fn_7100d5b714(floors, 1, &pos, &below,
                          reinterpret_cast<UnkFloorRef_ovb0048*>(&hit), true, false, 0.1f))
            pos = hit.point;
    }
    Flatten_71009f6110(&start, pos);
    if (self->params.normal_offset > 0.0f && Upness_71009f6110(fn_7100125e78(&self->params.segment)) > 0.7f) {
        UnkVec2Result n = fn_7100125e78(&self->params.segment);
        pos = base::math::Vector3(n.x, n.y, 0.0f) * self->params.normal_offset + pos;
    }
    Copy2D_71009f6110(&self->position_2d, UnkFlatPoint_l9f6110(pos));
    self->owner->vtable->vf_0xd0(self->owner, &pos, true);

    CVector2D near_end;
    Flatten_71009f6110(&near_end, pos);
    CVector2D far_end;
    Flatten_71009f6110(&far_end, pos);
    AddOutlinePoint_71009f6110(outline, near_end);
    AddOutlinePoint_71009f6110(outline, far_end);
    self->field_0x310 = false;
    self->field_0x311 = false;

    bool ok = true;
    {
        CVector2D position;
        Copy2D_71009f6110(&position, self->position_2d);
        UnkVec2Result normal = fn_7100125e78(&self->params.segment);
        fn_71009f6750(self, &position, &start, &normal, &ok);
    }
    if (!ok) {
        return false;
    }
    self->field_0x314 = 0;
    if (self->params.model_path.data != &g_file_path_pool->empty) {
        UnkRenderManager* manager = g_unk_7101d47300;
        {
            UnkModel* model = nullptr;
            fn_71006cae2c(manager->field_0x218, self->params.model_path, &model,
                          &g_empty_str_id);
            fn_7100219ae0(manager, Node_71009f6110(model), 0);
            self->model = reinterpret_cast<UnkModel_ovb0032*>(model);
        }

        f32 slope = SlopeAngle_71009f6110(&self->params.segment);
        if (fn_7100125e78(&self->params.segment).x < 0.0f)
            slope = -slope;
        base::math::Vector3 angle = Fields_71009f6110(self->model)->xform.GetAngle();
        angle.z -= slope;
        fn_7100143578(self->model, &pos);
        fn_71001435b4(self->model, &angle);

        CVector4D extent;
        {
            CVector2D now;
            Flatten_71009f6110(&now, pos);
            extent.x = Distance2D_71009f6110(far_end, now);
            Flatten_71009f6110(&now, pos);
            extent.y = -Distance2D_71009f6110(near_end, now);
        }
        extent.z = 0.0f;
        extent.w = 0.0f;
        const CVector4D& tint = Material_71009f6110(self->model)->field_0x270;
        CVector4D color;
        color.x = tint.x;
        color.y = tint.y;
        color.z = tint.z;
        color.w = 1.0f;
        UnkShockWavePoolMaterial_l9f6110* m = Material_71009f6110(self->model);
        SetParam_71009f6110(m->field_0x240, m->field_0x2e0, extent);
        m = Material_71009f6110(self->model);
        SetParam_71009f6110(m->field_0x14c, m->field_0x1f0, extent);
        m = Material_71009f6110(self->model);
        SetParam_71009f6110(m->field_0x270, m->field_0x2f8, color);
        m = Material_71009f6110(self->model);
        SetParam_71009f6110(m->field_0x17c, m->field_0x208, color);

        fn_71001436a0(reinterpret_cast<UnkModel*>(self->model), 1);
        fn_710014364c(reinterpret_cast<UnkModel*>(self->model), 1);
    }
    self->field_0x324 = false;
    return true;
}

void fn_71009f6110(UnkShockWavePoolStart_l9f6110* self, const UnkShockWavePoolParams_l9f6110* params) {
    fn_71009f5d50(reinterpret_cast<UnkShockWavePoolMember*>(&self->params),
                  reinterpret_cast<const UnkShockWavePoolMember*>(params));
    if (!Place_71009f6110(self))
        Hide_71009f6110(self);
}