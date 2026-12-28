// Unit 818: draws an enemy's vision cone. When its owner can act and the cone is shown, casts 41 rays
// across the cone's arc against the collision tree (unless the owner's view ignores walls), builds a fan
// of triangles from where they stop and loads it into the two cone models; otherwise hides them. Then
// reports a change of the first model's visibility.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/Matrix44.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkColor_ovb0092.h"
#include "game/UnkGameManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU140.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU252.h"
#include "game/UnkTU365.h"
#include "game/UnkTU39.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

#include <math.h>

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::CVector4D;
using base::math::UnkVector4D;

void MakeZRotationMatrix(f32 angle, base::math::Matrix44* out);
void fn_7100149474(UnkSceneObject* object, const base::math::Vector3* angle);
struct UnkEmmyAI_b63a3;
bool fn_7100551ce4(UnkEmmyAI_b63a3* self);
// CVector4D's assignment on the element type of the colour list.
UnkVector4D& Assign_l573f30(UnkVector4D* self, const UnkVector4D* other) asm("fn_710007b518");

// As src/game/UnkTU437/UnkTU437_SegmentHit_l3523bc.cpp defines them: the segment query's hit, its
// callback object and the segment.
struct UnkHitRefA_ovb0198u {
    base::RefCounted* ptr;

    UnkHitRefA_ovb0198u() : ptr(nullptr) {}
    UnkHitRefA_ovb0198u(const UnkHitRefA_ovb0198u& other) : ptr(nullptr) { Set(other.ptr); }
    ~UnkHitRefA_ovb0198u() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRefA_ovb0198u& operator=(const UnkHitRefA_ovb0198u& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Set(base::RefCounted* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (base::RefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
};
struct UnkHitRefB_ovb0198u {
    base::RefCounted* ptr;

    UnkHitRefB_ovb0198u() : ptr(nullptr) {}
    UnkHitRefB_ovb0198u(const UnkHitRefB_ovb0198u& other) : ptr(nullptr) { Set(other.ptr); }
    ~UnkHitRefB_ovb0198u() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRefB_ovb0198u& operator=(const UnkHitRefB_ovb0198u& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Set(base::RefCounted* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (base::RefCounted* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
};

struct UnkHitVec_ovb0198u {
    f32 x, y, z;

    UnkHitVec_ovb0198u() {}
    UnkHitVec_ovb0198u(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_ovb0198u(const UnkHitVec_ovb0198u& o) : x(o.x), y(o.y), z(o.z) {}
    UnkHitVec_ovb0198u& operator=(const UnkHitVec_ovb0198u& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct UnkCollisionHit_ovb0198u {
    UnkHitRefA_ovb0198u object;
    UnkHitRefB_ovb0198u field_0x8;
    s32 id;
    UnkHitVec_ovb0198u point;
    UnkHitVec_ovb0198u field_0x20;
    UnkHitVec_ovb0198u normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_ovb0198u()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkSegmentHitQuery_ovb0198u {
    void** vtable;
    UnkCollisionHit_ovb0198u hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_ovb0198u(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_ovb0198u() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkHitSegment_ovb0198u {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_ovb0198u(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// The owner's AI; when it is an E.M.M.I.'s, the byte at +0x1fc of its vf_0xd8 says the view ignores walls.
struct UnkConeViewState_l573f30 {
    u8 pad_0x0[0x1fc];
    bool field_0x1fc;
};
struct UnkConeAI_l573f30 : base::reflection::ReflectedObject {
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual UnkConeViewState_l573f30* vf_0xd8();
};

struct UnkConeOwner_l573f30 {
    u8 pad_0x0[0x10];
    UnkConeAI_l573f30* ai;
};

struct UnkSceneMaterial_l573f30 {
    u8 pad_0x0[0x48];
    u32 field_0x48;
};
struct UnkSceneSubView_l573f30 {
    u8 pad_0x0[0xe8];
    UnkSceneMaterial_l573f30* material;
};

struct UnkVisionCone_l573f30 {
    u8 pad_0x0[0x8];
    UnkSceneObject* model;  // 0x8
    UnkSceneObject* edge;  // 0x10
    u32 modelLayer;  // 0x18
    u32 edgeLayer;  // 0x1c
    UnkConeOwner_l573f30* owner;  // 0x20
    u8 pad_0x28[0x1];
    bool field_0x29;
    u8 pad_0x2a[0x2];
    f32 red;  // 0x2c
    f32 green;  // 0x30
    f32 blue;  // 0x34
    u8 pad_0x38[0x4];
    f32 radius;  // 0x3c
    f32 arc;  // 0x40
    u8 pad_0x44[0x4];
    CVector2D center;  // 0x48
    CVector2D dir;  // 0x50
    u8 pad_0x58[0x8];
    bool field_0x60;
    u8 pad_0x61[0xf];
    CFilePathStrId edgePath;  // 0x70
    bool field_0x78;
    bool visible;  // 0x79
    u8 pad_0x7a[0x6];
    base::DeferredSet<base::DeferredCallback<bool>> onVisible;  // 0x80
};

inline const f32& Max_l573f30(const f32& a, const f32& b) {
    return a <= b ? b : a;
}

inline CVector2D Subtract_l573f30(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x - b.x, a.y - b.y};
}

inline const base::math::Vector3* Address_l573f30(const base::math::Vector3& v) {
    return &v;
}

// A colour with its negative components raised to zero.
inline CVector4D Clamped_l573f30(const CVector4D& c) {
    CVector4D clamped;
    clamped.x = Max_l573f30(c.x, 0.0f);
    clamped.y = Max_l573f30(c.y, 0.0f);
    clamped.z = Max_l573f30(c.z, 0.0f);
    clamped.w = Max_l573f30(c.w, 0.0f);
    return clamped;
}

inline void SetColor_l573f30(UnkSceneObject* model, u32 index, const CVector4D& value) {
    fn_71001bfea4(reinterpret_cast<UnkLockonModel_ovb0092*>(model->field_0x130), index,
                  reinterpret_cast<const UnkColor_ovb0092*>(&value));
}

// Creates the model at `path` in `slot`.
inline void CreateModel_l573f30(UnkSceneObject** slot, CFilePathStrId path) {
    fn_71001494f8(slot, 0x2a, 3, &path, 2);
}

inline void Hide_l573f30(UnkSceneObject*& model) {
    fn_71001be430(model->field_0x130, 0, false);
    fn_71001be430(model->field_0x130, 1, false);
    fn_7100149490(model, false);
}

void fn_7100573f30(UnkVisionCone_l573f30* self) {
    const bool shown = self->field_0x60 || self->field_0x29;
    if (!self->edge && self->edgePath.data != &g_file_path_pool->empty)
        CreateModel_l573f30(&self->edge, self->edgePath);
    if (fn_7100551ce4(reinterpret_cast<UnkEmmyAI_b63a3*>(self->owner)) && shown && self->field_0x78) {
        base::math::Matrix44 rotation = {{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                                 0.0f, 1.0f}};
        base::math::Vector3 position;
        CStrId head("C01_Head_SKN", true);
        const f32 angle = atan2f(self->dir.y, self->dir.x);
        MakeZRotationMatrix(-angle, &rotation);
        position.x = self->center.x;
        position.y = self->center.y;
        position.z = 0.0f;
        UnkVector4D color;
        color.x = self->red;
        color.y = self->green;
        color.z = self->blue;
        color.w = 0.1f;
        if (self->field_0x60) {
            UnkVector4D highlight(0.8f, 0.8f, 1.0f, 0.5f);
            Assign_l573f30(&color, &highlight);
        }
        const f32 start =
            fn_7100030dec(reinterpret_cast<UnkFloatList_b46a1*>(reinterpret_cast<u8*>(self->owner) + 0x2a448)) +
            (atan2f(self->dir.x, self->dir.y) - self->arc * 0.5f);
        const f32 step = self->arc / 40.0f;

        CRntVector<base::math::Vector3> vertices(0xf);
        vertices.Reserve(42);
        vertices.PushBackCopy(reinterpret_cast<const base::math::Vector3&>(g_unk_710164779c));
        UnkGameManagerSub_0x608* world = g_unk_7101d47310->field_0x608;
        UnkTree* tree = world ? static_cast<UnkTree*>(world->field_0x820) : nullptr;
        for (u32 i = 0; i <= 40; i++) {
            const f32 a = start + step * i;
            f32 dx = sinf(a) * self->radius;
            f32 dy = cosf(a) * self->radius;
            UnkHitSegment_ovb0198u segment(self->center, CVector2D{self->center.x + dx, self->center.y + dy});
            UnkConeAI_l573f30* ai = self->owner->ai;
            if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710051e010()) || !ai->vf_0xd8()->field_0x1fc) {
                UnkSegmentHitQuery_ovb0198u query(CVector3D{self->center.x, self->center.y, 0.0f});
                if (fn_7100d5c518(tree, 3, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
                    CVector2D hit;
                    fn_710007b430(&hit, reinterpret_cast<const CVector3D*>(&query.hit.point));
                    const CVector2D reach = Subtract_l573f30(hit, self->center);
                    dx = reach.x;
                    dy = reach.y;
                }
            }
            vertices.EmplaceBack(TransformPointByMatrixWithPerspectiveDivide(
                reinterpret_cast<const UnkMat4f*>(&rotation),
                Address_l573f30(base::math::Vector3(self->center.x + dx - position.x, self->center.y + dy - position.y,
                                                    0.0f - position.z))));
        }

        CRntVector<u16> indices(0xf);
        CRntVector<UnkVector4D> colors(0xf);
        colors.Reserve(42);
        for (u32 i = 0; i < 42; i++)
            Assign_l573f30(fn_7100149230(&colors, i), &color);
        indices.Reserve(120);
        for (u32 i = 1; i <= 40; i++) {
            const u16 triangle[3] = {0, static_cast<u16>(i), static_cast<u16>(i + 1)};
            for (u16 index : triangle)
                indices.PushBack(index);
        }

        // Load the triangles into the cone model and show it with the cone's colour.
        if (self->model) {
            fn_71001be430(self->model->field_0x130, 0, false);
            fn_71001be430(self->model->field_0x130, 1, false);
            self->modelLayer = self->modelLayer == 0;
            fn_7100148148(self->model, self->modelLayer, UnkSceneSpan{vertices.data, vertices.count}, UnkSceneSpan{colors.data, colors.count});
            fn_7100148178(self->model, self->modelLayer, UnkSceneSpan{indices.data, indices.count}, 1);
            reinterpret_cast<UnkSceneSubView_l573f30*>(self->model->field_0x130)->material->field_0x48 = 2;
            fn_71001beee4(self->model->field_0x130, color.w < 1.0f);
            SetColor_l573f30(self->model, 0, Clamped_l573f30(color));
            UnkColor_ovb0092 tint;
            fn_71001bff28(reinterpret_cast<UnkLockonModel_ovb0092*>(self->model->field_0x130), 1, &tint);
            tint.r = self->arc;
            tint.g = self->radius;
            fn_71001bfea4(reinterpret_cast<UnkLockonModel_ovb0092*>(self->model->field_0x130), 1, &tint);
            fn_7100149460(self->model, &position);
            fn_7100149474(self->model, Address_l573f30(base::math::Vector3(0.0f, 0.0f, angle)));
            fn_71001be430(self->model->field_0x130, self->modelLayer, true);
            fn_7100149490(self->model, true);
        }
        // The same for the edge model.
        if (self->edge) {
            fn_71001be430(self->edge->field_0x130, 0, false);
            fn_71001be430(self->edge->field_0x130, 1, false);
            self->edgeLayer = self->edgeLayer == 0;
            fn_7100148148(self->edge, self->edgeLayer, UnkSceneSpan{vertices.data, vertices.count}, UnkSceneSpan{colors.data, colors.count});
            fn_7100148178(self->edge, self->edgeLayer, UnkSceneSpan{indices.data, indices.count}, 1);
            reinterpret_cast<UnkSceneSubView_l573f30*>(self->edge->field_0x130)->material->field_0x48 = 2;
            fn_71001beee4(self->edge->field_0x130, color.w < 1.0f);
            SetColor_l573f30(self->edge, 0, Clamped_l573f30(color));
            UnkColor_ovb0092 tint;
            fn_71001bff28(reinterpret_cast<UnkLockonModel_ovb0092*>(self->edge->field_0x130), 1, &tint);
            tint.r = self->arc;
            tint.g = self->radius;
            fn_71001bfea4(reinterpret_cast<UnkLockonModel_ovb0092*>(self->edge->field_0x130), 1, &tint);
            fn_7100149460(self->edge, &position);
            fn_7100149474(self->edge, Address_l573f30(base::math::Vector3(0.0f, 0.0f, angle)));
            fn_71001be430(self->edge->field_0x130, self->edgeLayer, true);
            fn_7100149490(self->edge, true);
        }
        colors.Free();
        indices.Free();
        vertices.Free();
    } else {
        if (self->model)
            Hide_l573f30(self->model);
        if (self->edge)
            Hide_l573f30(self->edge);
    }
    const bool visible = self->model ? self->model->field_0x20[0xf8] != 0 : false;
    if (visible != self->visible) {
        self->visible = visible;
        fn_71000303c0(&self->onVisible, &self->visible);
    }
}
