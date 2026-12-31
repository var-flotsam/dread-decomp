// CMovableGrapplePointComponent's unit (1292): the pull. Moves the owner 100 units away from the puller's side,
// sets its mover going, spawns an effect on it and reports its position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CBlackboard.h"
#include "game/CFXComponent.h"
#include "game/CMovableGrapplePointComponent.h"
#include "game/CPullableGrapplePointComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU134.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

extern const u8 g_unk_71727249d8[] __attribute__((visibility("hidden")));  // the effect's path id

// The effect object the model manager hands out, as its virtual calls see it.
struct UnkPullFx_l82a87c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void SetPosition(const Vector3& v);  // 0x10
    virtual void SetRotation(const Vector3& v);  // 0x18
    virtual void SetScale(const Vector3& v);     // 0x20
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
    virtual void SetLoop(bool loop);    // 0x90
    virtual void SetSpeed(f32 speed);  // 0x98
};

struct UnkPullNameData_l82a87c {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

// What the owner's model shows (its bones are looked up in +0x138).
struct UnkPullModelData_l82a87c {
    u8 pad_0x0[0x138];
    char* resource;  // 0x138
};

struct UnkPullModel_l82a87c {
    u8 pad_0x0[0x50];
    UnkPullModelData_l82a87c* data;  // 0x50
};

// The owner's mover.
struct UnkPullMover_l82a87c {
    u8 pad_0x0[0x58];
    f32 field_0x58;
    u8 pad_0x5c[0x4];
    u32 field_0x60;
    u32 field_0x64;
    f32 field_0x68;
};

// A collision object of the owner, with its horizontal extent at +0x40/+0x48.
struct UnkPullCollision_l82a87c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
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

    u8 pad_0x8[0x38];
    f32 min_x;  // 0x40
    u8 pad_0x44[0x4];
    f32 max_x;  // 0x48
    u8 pad_0x4c[0x14];
    bool field_0x60;
};

struct UnkPullOwner_l82a87c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkPullModel_l82a87c* model;  // 0x228
    u8 pad_0x230[0x8];
    UnkPullMover_l82a87c* mover;  // 0x238
    u8 pad_0x240[0x40];
    void* fx;  // 0x280
    u8 pad_0x288[0x18];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[0x3b0 - 0x2a8];
    bool moved;  // 0x3b0

    void SetPosition(const Vector3& position) {
        xform.SetTranslation(position);
        moved = true;
    }
};
static_assert(__builtin_offsetof(UnkPullOwner_l82a87c, moved) == 0x3b0, "layout");

struct UnkPuller_l82a87c {
    u8 pad_0x0[0x44];
    f32 x;
};

struct UnkMovableGrapplePoint_A5_b70;

struct UnkMovablePull_l82a87c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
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
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0(CBlackboard* blackboard, Vector3 position);
    u8 pad_0x8[0x28];
    UnkPullOwner_l82a87c* owner;  // 0x30
    u8 pad_0x38[0x64];
    f32 field_0x9c;
};
static_assert(__builtin_offsetof(UnkMovablePull_l82a87c, field_0x9c) == 0x9c, "layout");

struct UnkActor;
struct UnkMovableGrapplePoint_l82ac54;
bool fn_710082ac54(UnkMovableGrapplePoint_l82ac54* self, UnkActor* other);

static inline Vector3 Add_l82a87c(const Vector3& a, Vector3 b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

// Starts `effect` on the FX component with an offset and a rotation.
static inline void StartEffect_l82a87c(void* component, UnkFxObject_ovb0041* effect, Vector3 offset, Vector3 rotation) {
    fn_710115217c(component, effect, 0, 4, &g_empty_str_id, reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(rotation), const_cast<char*>(g_empty_text));
}

static inline u64 PartHash_l82a87c(u64 offset) {
    return (*reinterpret_cast<UnkPullNameData_l82a87c**>(reinterpret_cast<char*>(&GameManagerIdTable()) + offset))->hash;
}

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline void SetIdentity(base::math::Matrix44* out) {
    for (s32 i = 0; i < 16; i++)
        out->m[i] = 0.0f;
    out->m[15] = 1.0f;
    out->m[10] = 1.0f;
    out->m[5] = 1.0f;
    out->m[0] = 1.0f;
}

// Makes the effect of `path` at a position, with its rotation and scale, switches it on and adds it to the manager.
static inline UnkFxObject_ovb0041* MakeEffect(UnkModelManager* manager, const u8* path, Vector3 position, Vector3 rotation,
                                              Vector3 scale) {
    UnkFxObject_ovb0041* effect = fn_71003b7db0(manager, path, false, true);
    if (!effect)
        return nullptr;
    UnkPullFx_l82a87c* fx = reinterpret_cast<UnkPullFx_l82a87c*>(effect);
    fx->SetPosition(position);
    fx->SetRotation(rotation);
    fx->SetScale(scale);
    fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
    fx->SetLoop(false);
    fx->SetSpeed(1.0f);
    fn_71011a9bb4(manager, effect);
    return effect;
}

void fn_710082a87c(UnkMovablePull_l82a87c* self, UnkPuller_l82a87c* puller, bool pulled) {
    fn_710082ccec(reinterpret_cast<UnkDoorGrapplePoint_A5_b66*>(self), puller, pulled);
    if (!pulled || !fn_710082ac54(reinterpret_cast<UnkMovableGrapplePoint_l82ac54*>(self),
                                  reinterpret_cast<UnkActor*>(puller)))
        return;
    Vector3 position = self->owner->xform.GetTranslation();
    f32 d = puller->x - position.x;
    s32 side = (d > 0.0f) - (d < 0.0f);
    f32 sidef = side;
    self->owner->SetPosition(Add_l82a87c(position, Vector3(sidef * 100.0f, 0.0f, 0.0f)));
    if (UnkPullMover_l82a87c* mover = self->owner->mover) {
        if (u32 delay = mover->field_0x60) {
            mover->field_0x60 = 0;
            mover->field_0x64 = delay;
            mover->field_0x58 = 0.8f;
        }
        mover->field_0x68 = 15.0f;
    }
    UnkPullModel_l82a87c* model = self->owner->model;
    base::math::Matrix44 bone;
    SetIdentity(&bone);
    if (model && model->data) {
        UnkPullModelData_l82a87c* data = model->data;
        {
            u64 name = PartHash_l82a87c(0xd20);
            fn_71001c1694(data->resource, &name, bone.m);
        }
        UnkFxObject_ovb0041* effect =
            MakeEffect(ModelManager(), g_unk_71727249d8, Vector3(bone.m[3], bone.m[7], bone.m[11]),
                       Vector3(0.0f, 0.0f, 0.0f), Vector3(1.0f, 1.0f, 1.0f));
        if (effect) {
            if (void* component = self->owner->fx) {
                Vector3 spin(0.0f, 0.0f, 0.0f);
                if (side < 0)
                    spin.y = 3.1415927f;
                Vector3 offset = reinterpret_cast<const Vector3&>(g_unk_710164779c);
                UnkCollisionContainer* collision = self->owner->collision;
                const base::global::CStrId* source = reinterpret_cast<const base::global::CStrId*>(
                    fn_710082a500(reinterpret_cast<UnkMovableGrapplePoint_A5_b70*>(self), sidef));
                if (UnkPullCollision_l82a87c* box =
                        reinterpret_cast<UnkPullCollision_l82a87c*>(fn_71008640a4(collision, source))) {
                    if (box->field_0x60)
                        box->vf_0x98();
                    offset.x = (box->min_x + box->max_x) * 0.5f - position.x;
                    offset.y = self->field_0x9c - position.y;
                    offset.z = 200.0f;
                }
                StartEffect_l82a87c(component, effect, offset,
                                    Add_l82a87c(fn_7100076acc(reinterpret_cast<const Transform*>(&bone)), spin));
            }
        }
    }
    self->vf_0x1b0(&g_unk_7101d47310->field_0x968, self->owner->xform.GetTranslation());
}
