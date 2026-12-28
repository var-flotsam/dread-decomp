// UnkTU1501: whether Samus's movement may leave its current posture: rejects states, sweeps her shape
// downwards against the collision tree and checks the aim and energy unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityShinespark.h"
#include "game/CAutofocusAimCameraCtrlTunable.h"
#include "game/CCharacterMovement.h"
#include "game/CFrozenComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkShape.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector3D;

struct UnkHitRef_l9e9bb8 {
    base::RefCounted* ptr;

    UnkHitRef_l9e9bb8() : ptr(nullptr) {}
    ~UnkHitRef_l9e9bb8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l9e9bb8 {
    f32 x, y, z;
    UnkHitVec_l9e9bb8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkHit_l9e9bb8 {
    UnkHitRef_l9e9bb8 object;
    UnkHitRef_l9e9bb8 field_0x8;
    s32 id;
    UnkHitVec_l9e9bb8 point;
    UnkHitVec_l9e9bb8 field_0x20;
    UnkHitVec_l9e9bb8 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkHit_l9e9bb8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};

struct UnkHitQuery_l9e9bb8 {
    void** vtable;
    UnkHit_l9e9bb8 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkHitQuery_l9e9bb8(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkHitQuery_l9e9bb8() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkRow_l9e9bb8 {
    f32 x, y, z, w;

    UnkRow_l9e9bb8(const UnkRow_l9e9bb8& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct UnkMatrix_l9e9bb8 {
    UnkRow_l9e9bb8 row0, row1, row2, row3;
};

// What Samus holds on to; states 2 to 4 are the ones she hangs in.
struct UnkAttach_l9e9bb8 {
    u8 pad_0x0[0x10];
    u32 state;  // 0x10

    bool IsHanging() const { return state - 2 <= 2; }
    bool IsHangingIn(u32 which) const { return state == which && IsHanging(); }
};

struct UnkFloorState_l9e9bb8 {
    u8 pad_0x0[0x42c];
    u8 field_0x42c;
};

struct UnkFloorInfo_l9e9bb8 {
    u8 pad_0x0[0x1610];
    UnkFloorState_l9e9bb8* state;  // 0x1610
};

struct UnkFrost_l9e9bb8;
struct UnkFrostVtable_l9e9bb8 {
    void* slots[0x170 / 8];
    bool (*vf_0x170)(UnkFrost_l9e9bb8* self);
};
struct UnkFrost_l9e9bb8 {
    UnkFrostVtable_l9e9bb8* vtable;
};

struct UnkAim_l9e9bb8 {
    u8 pad_0x0[0x360];
    bool field_0x360;

    bool IsAiming() { return field_0x360 && !fn_710034f8dc(reinterpret_cast<UnkAimComponent_34f8dc*>(this)); }
};

struct UnkAimTunable_l9e9bb8 {
    u8 pad_0x0[0x21];
    u8 field_0x21;
};

struct UnkAbilityState_l9e9bb8 {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkShinespark_l9e9bb8 {
    u8 pad_0x0[0x20];
    UnkAbilityState_l9e9bb8* next;  // 0x20
    u8 pad_0x28[0xb4 - 0x28];
    s32 state;  // 0xb4

    s32 CurrentState() const {
        s32 current = state;
        if (current == 7 && next)
            current = next->state;
        return current;
    }
};

struct UnkOwner_l9e9bb8 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkFloorInfo_l9e9bb8* floor;  // 0x240
    u8 pad_0x248[0x270 - 0x248];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x2b0 - 0x278];
    UnkAim_l9e9bb8* aim;  // 0x2b0
    u8 pad_0x2b8[0x2c8 - 0x2b8];
    UnkFrost_l9e9bb8* frost;  // 0x2c8
    u8 pad_0x2d0[0x2e0 - 0x2d0];
    UnkAbilitySet* abilities;  // 0x2e0

    CVector3D Position() const {
        CVector3D position;
        position.x = x;
        position.y = y;
        position.z = z;
        return position;
    }
};

struct UnkCollider_l9e9bb8 {
    virtual const base::reflection::CClass* vf_0x0();
    u8 pad_0x8[0x30 - 0x8];
    UnkOwner_l9e9bb8* owner;  // 0x30
};

struct UnkContactBody_l9e9bb8 {
    u8 pad_0x0[0x10];
    UnkCollider_l9e9bb8* collider;  // 0x10
};

struct UnkContactObject_l9e9bb8 {
    u8 pad_0x0[0x10];
    UnkContactBody_l9e9bb8* body;  // 0x10
};

struct UnkContact_l9e9bb8 {
    UnkContactObject_l9e9bb8* object;
};

struct UnkMovement_l9e9bb8 {
    u8 pad_0x0[0x30];
    UnkOwner_l9e9bb8* owner;  // 0x30
    u8 pad_0x38[0x128 - 0x38];
    UnkContact_l9e9bb8 contact;  // 0x128
    u8 pad_0x130[0x3d0 - 0x130];
    u32 mask;  // 0x3d0
    u8 pad_0x3d4[0x2d08 - 0x3d4];
    UnkAttach_l9e9bb8* attach;  // 0x2d08

    UnkCollider_l9e9bb8* ContactCollider() const {
        if (contact.object && contact.object->body) {
            UnkCollider_l9e9bb8* collider = contact.object->body->collider;
            if (collider && fn_710009d50c(collider->vf_0x0(), fn_710085fc44()))
                return collider;
        }
        return nullptr;
    }
};

struct UnkMovementOwner_b45a3;
struct UnkStandState_ovb0103;
bool fn_71009b45a8(UnkStandState_ovb0103*, u32*, bool*, bool*);
bool fn_71010dca80(UnkMovementOwner_b45a3* self, const void* arg);
extern __attribute__((visibility("hidden"))) const u8 g_unk_710164b47c[];

// Whether nothing the movement collides with is five units below it.
static inline bool IsClearBelow(UnkMovement_l9e9bb8* self) {
    UnkShape* shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(self));
    UnkHitQuery_l9e9bb8 query(self->owner->Position());
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    typedef const UnkMatrix_l9e9bb8* (*MatrixFn)(UnkShape*);
    UnkMatrix_l9e9bb8 matrix = *reinterpret_cast<MatrixFn>(shape->vtable[0x70 / 8])(shape);
    matrix.row0.w += 0.0f;
    matrix.row1.w += -5.0f;
    matrix.row2.w += 0.0f;
    return !SweepShapeAgainstCollisionTree(tree, self->mask, reinterpret_cast<UnkShape*>(shape->field_0x158),
                                           reinterpret_cast<const UnkMtx44*>(&matrix),
                                           reinterpret_cast<const Vec2*>(g_unk_710164b47c), &query, false) ||
           fn_71010dca80(reinterpret_cast<UnkMovementOwner_b45a3*>(self), &query.hit);
}

bool fn_71009e9bb8(UnkSamusMovement_l9e13b4* movement) {
    UnkMovement_l9e9bb8* self = reinterpret_cast<UnkMovement_l9e9bb8*>(movement);
    if (self->owner->animation && fn_710117b348(self->owner->animation, fn_7100d0dbe8()))
        return false;
    if (self->contact.object && self->contact.object->body) {
        u64 out = 0;
        if (fn_71010d9638(reinterpret_cast<UnkMove_b152*>(self), reinterpret_cast<UnkHitInfo_b152*>(&self->contact),
                          &out))
            return false;
    }
    UnkCollider_l9e9bb8* floor = self->ContactCollider();
    if (floor && floor->owner->floor && !floor->owner->floor->state->field_0x42c) {
        UnkCollider_l9e9bb8* other = self->ContactCollider();
        if (!other)
            return false;
        UnkFrost_l9e9bb8* frost = other->owner->frost;
        if (!frost || !fn_71007f9f20(frost) ||
            fn_71007f9fd0(reinterpret_cast<UnkFrostbiteComponent*>(frost)) || frost->vtable->vf_0x170(frost))
            return false;
    }
    UnkShinespark_l9e9bb8* shinespark =
        reinterpret_cast<UnkShinespark_l9e9bb8*>(fn_71003012f8(self->owner->abilities, fn_7100327d14()));
    if (shinespark->CurrentState() == 6)
        return false;
    if (UnkAttach_l9e9bb8* attach = self->attach) {
        bool hanging = attach->IsHanging();
        if (attach->IsHangingIn(2)) {
            u32 a = 0;
            bool b = false;
            if (fn_71009b45a8(reinterpret_cast<UnkStandState_ovb0103*>(attach), &a, &b, &b))
                hanging = false;
        }
        if (hanging && !IsClearBelow(self))
            return false;
    }
    UnkAim_l9e9bb8* aim = self->owner->aim;
    UnkInventory* inventory = self->owner->inventory;
    if (!aim || !inventory)
        return true;
    bool aiming = aim->IsAiming();
    CGameBBPropID& item = ItemQualifiedId(g_unk_717275ac18);
    if (item.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&item, ItemSource(g_unk_717275ac18), base::global::CStrId::Empty());
    bool has = fn_71011428bc(inventory, item);
    bool forced = reinterpret_cast<const UnkAimTunable_l9e9bb8*>(&g_tunable_autofocus_aim_camera_ctrl)->field_0x21 != 0;
    return !(aiming & (has | forced));
}
