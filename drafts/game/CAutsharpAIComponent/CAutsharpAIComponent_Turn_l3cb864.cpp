// CAutsharpAIComponent unit (tools/tu_map.py unit 572): probes the ground ahead of the owner (a segment along
// its up axis, twice its radius long); on a hit, resets the walk and turns round (state 3) or flags the stop.
// Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAutsharpAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAutsharpAI_b61a2;
void fn_71003cbd2c(UnkAutsharpAI_b61a2* self, bool on);

// The owner's movement sink: a flag at +0x1c10.
struct UnkOwnerSink_l3cb864 {
    u8 pad_0x0[0x1c10];
    bool field_0x1c10;
};

struct UnkAutsharpOwner_b0117 {
    void** vtable;
    u8 pad_0x8[0x38 - 0x8];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    void* field_0x1f0;
    u8 pad_0x1f8[0x218 - 0x1f8];
    void* field_0x218;
    void* field_0x220;
    void* field_0x228;
    u8 pad_0x230[0x298 - 0x230];
    void* field_0x298;
    u8 pad_0x2a0[0x37c - 0x2a0];
    f32 radius;  // 0x37c
    u8 pad_0x380[0x18];
    void* field_0x398;
};
static_assert(__builtin_offsetof(UnkAutsharpOwner_b0117, field_0x398) == 0x398, "owner layout");

// The tuning object at +0x146d0: its vf_0xb0 gives a speed for the owner.
struct UnkAutsharpTuning_b0117 {
    void** vtable;
    u8 pad_0x8[0x530 - 0x8];
    f32 field_0x530;
    f32 field_0x534;
    f32 field_0x538;
    f32 field_0x53c;
    f32 field_0x540;
    f32 field_0x544;
    f32 field_0x548;

    f32 GetSpeed(UnkAutsharpOwner_b0117* owner) {
        return reinterpret_cast<f32 (*)(UnkAutsharpTuning_b0117*, UnkAutsharpOwner_b0117*)>(vtable[0xb0 / 8])(this,
                                                                                                              owner);
    }
};

struct UnkPair_b0117 {
    u64 first;
    u64 second;
};

struct UnkAutsharpAI_b0117 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkAutsharpOwner_b0117* owner;  // 0x30
    u8 pad_0x38[0x30];
    CVector3D* points;  // 0x68
    u32 point_count;    // 0x70
    u8 pad_0x74[0x20];
    u8 open;  // 0x94
    u8 pad_0x95[0x146d0 - 0x95];
    UnkAutsharpTuning_b0117* tuning;  // 0x146d0
    s32 state;                        // 0x146d8
    u8 pad_0x146dc[4];
    UnkPair_b0117 field_0x146e0;
    u8 link[0x18];       // 0x146f0
    bool field_0x14708;
    bool field_0x14709;
    bool field_0x1470a;
    bool field_0x1470b;
    bool field_0x1470c;
    u8 pad_0x1470d[3];
    f32 field_0x14710;
    f32 timer;  // 0x14714
    u8 pad_0x14718[8];
    f32 field_0x14720;
    f32 field_0x14724;
    f32 field_0x14728;
    f32 field_0x1472c;
    f32 field_0x14730;
    u8 pad_0x14734[8];
    bool field_0x1473c;
    u8 pad_0x1473d[0xb];
    bool field_0x14748;
    u8 pad_0x14749[3];
    CVector2D field_0x1474c;
    CVector3D field_0x14754;
    base::math::Vector3 field_0x14760;
    CVector2D field_0x1476c;
    CVector2D field_0x14774;
    u32 field_0x1477c;
    bool field_0x14780;
    u8 pad_0x14781[4];
    bool field_0x14785;
    u8 pad_0x14786[2];
    f32 field_0x14788;
    base::math::Vector3 field_0x1478c;
    u8 pad_0x14798[0x11];
    bool field_0x147a9;
    bool field_0x147aa;
    bool field_0x147ab;
};
static_assert(__builtin_offsetof(UnkAutsharpAI_b0117, field_0x147ab) == 0x147ab, "layout");
static_assert(__builtin_offsetof(UnkAutsharpAI_b0117, field_0x14785) == 0x14785, "layout");

namespace {

struct UnkHitRef_l3cb864 {
    base::RefCounted* ptr;

    UnkHitRef_l3cb864() : ptr(nullptr) {}
    ~UnkHitRef_l3cb864() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l3cb864 {
    f32 x, y, z;
    UnkHitVec_l3cb864(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l3cb864 {
    UnkHitRef_l3cb864 object;
    UnkHitRef_l3cb864 field_0x8;
    s32 id;
    UnkHitVec_l3cb864 point;
    UnkHitVec_l3cb864 field_0x20;
    UnkHitVec_l3cb864 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l3cb864()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkSegmentHitQuery_l3cb864 {
    void** vtable;
    UnkCollisionHit_l3cb864 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l3cb864(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l3cb864() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkHitSegment_l3cb864 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l3cb864(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// The kind-5 block: all clear.
inline void SendKind5_l3cb864(UnkAutsharpAI_b0117* self) {
    UnkParams params;
    params.field_0x1c = 0;
    __builtin_memset(params.field_0x20, 0, 16);
    params.vtable = g_unk_7101a25b10 + 2;
    __builtin_memset(params.field_0x8, 0, 13);
    params.field_0x30 = 0;
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x3d = 0;
    params.field_0x34 = 5;
    fn_71006f4b0c(self->owner->field_0x298, &params, 0);
}

}  // namespace

struct UnkTree;
struct UnkBox;

void fn_71003cb864(UnkAutsharpAI_b0117* self) {
    UnkAutsharpOwner_b0117* owner = self->owner;
    CVector2D start = {owner->xform.m[0][3], owner->xform.m[1][3]};
    const base::math::Matrix44& m = owner->xform.GetMatrix();
    CVector2D up = {m.m[1], m.m[5]};
    f32 reach = self->owner->radius + self->owner->radius;
    CVector2D offset = {up.x * reach, up.y * reach};
    CVector2D end = start;
    end.x -= offset.x;
    end.y -= offset.y;
    UnkHitSegment_l3cb864 segment(start, end);
    owner = self->owner;
    UnkSegmentHitQuery_l3cb864 query(CVector3D{owner->xform.m[0][3], owner->xform.m[1][3], owner->xform.m[2][3]});
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        static_cast<UnkOwnerSink_l3cb864*>(self->owner->field_0x218)->field_0x1c10 = true;
        fn_71003cbd2c(reinterpret_cast<UnkAutsharpAI_b61a2*>(self), false);
        self->field_0x14709 = false;
        self->field_0x1470a = false;
        self->field_0x14748 = false;
        self->field_0x1473c = false;
        self->field_0x14785 = false;
        if (self->field_0x1470c)
            self->field_0x1470c = false;
        if (self->field_0x1470b) {
            self->field_0x14730 = 0.0f;
            self->field_0x1470b = false;
        }
        self->field_0x1472c = self->tuning->field_0x53c;
        if (fn_71003cb4f8(self)) {
            if (self->owner->field_0x218)
                SendKind5_l3cb864(self);
            if (self->state != 3)
                self->state = 3;
        } else {
            self->field_0x147ab = true;
        }
    }
}
