// CMovablePlatformComponent's unit (tools/tu_map.py unit 1431): the per-frame move. Runs the movement, adds
// the pending offset, and carries the player along when it stands on (or hangs from) the platform; a pending
// offset left over afterwards notifies the animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkShape.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkMovement3_ovb0048;

void fn_71010d1ca0();

__attribute__((visibility("hidden"))) extern const u8 g_unk_7172739df0[];

struct UnkMatrix44_l951f40 {
    f32 m[16];
};

// The least and the greatest corner of a shape.
struct UnkBounds_l951f40 {
    f32 min_x, min_y;
    f32 max_x, max_y;
};

// A shape or collision object as this function reads it: its bounds, brought up to date when they are old.
struct UnkBox_l951f40 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkBounds_l951f40 bounds;  // 0x40
    u8 pad_0x50[0x10];
    bool outdated;  // 0x60

    void Refresh() { reinterpret_cast<void (*)(UnkBox_l951f40*)>(vtable[19])(this); }
    const UnkBounds_l951f40& Bounds() {
        if (outdated)
            Refresh();
        return bounds;
    }
};

struct UnkOwner_l951f40 {
    void** vtable;
    u8 pad_0x8[0x30];
    f32 transform[12];  // 0x38
    u8 pad_0x68[0x1b8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x78];
    UnkCollisionContainer* collision;  // 0x2a0

    void SetPosition(const Vector3* pos, bool teleport) {
        reinterpret_cast<void (*)(UnkOwner_l951f40*, const Vector3*, bool)>(vtable[26])(this, pos, teleport);
    }
};

struct UnkNamed_l951f40 {
    u8 pad_0x0[0x68];
    base::global::CStrId name;  // 0x68
};

// A component of the player's collision: a reflected object whose owner is at +0x30.
struct UnkCollider_l951f40 {
    virtual const base::reflection::CType* GetType();
    u8 pad_0x8[0x28];
    UnkOwner_l951f40* owner;  // 0x30
};

struct UnkHandle_l951f40 {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

// The same, holding a component of the collision.
struct UnkColliderHandle_l951f40 {
    u8 pad_0x0[0x10];
    UnkCollider_l951f40* object;  // 0x10
};

struct UnkRef_l951f40 {
    u8 pad_0x0[0x10];
    UnkHandle_l951f40* handle;  // 0x10
};

struct UnkColliderRef_l951f40 {
    u8 pad_0x0[0x10];
    UnkColliderHandle_l951f40* handle;  // 0x10
};

struct UnkMovement_l951f40 {
    u8 pad_0x0[0x128];
    UnkColliderRef_l951f40* attached;  // 0x128
};

struct UnkParams_l951f40 {
    u8 pad_0x0[0x80];
    UnkHandle_l951f40* platform;  // 0x80
};

struct UnkTypeInfo_l951f40 {
    u8 pad_0x0[0x18];
    u64 size;  // 0x18
};

// The character's movement state: its id at +0x10 and its parameters held in place or behind a pointer.
struct UnkState_l951f40 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
    u8 pad_0x14[0x4];
    UnkParams_l951f40* storage;  // 0x18
    UnkTypeInfo_l951f40* type;  // 0x20
    u8 pad_0x28[0x4];
    s32 mode;  // 0x2c

    UnkParams_l951f40* Params() {
        UnkParams_l951f40* params = reinterpret_cast<UnkParams_l951f40*>(&storage);
        fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(type), fn_71009a4774());
        if (mode == 1 || type->size >= 9)
            params = storage;
        return params;
    }
};

struct UnkCharacter_l951f40 {
    virtual void vf_0x0();
    u8 pad_0x8[0x2d00];
    UnkState_l951f40* state;  // 0x2d08
    u8 pad_0x2d10[0x24c8];
    UnkRef_l951f40* attached;  // 0x51d8

    bool vf_0x3b8() {
        void** vtable = *reinterpret_cast<void***>(this);
        return reinterpret_cast<bool (*)(UnkCharacter_l951f40*)>(vtable[119])(this);
    }
};

struct UnkPlayerPlace_l951f40 {
    void** vtable;

    bool StandsOn(void* platform) {
        return reinterpret_cast<bool (*)(UnkPlayerPlace_l951f40*, void*)>(vtable[88])(this, platform);
    }
};

struct UnkPlayer_l951f40 {
    void** vtable;
    u8 pad_0x8[0x3c];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x190];
    UnkPlayerPlace_l951f40* place;  // 0x1f8
    UnkMovement_l951f40* movement;  // 0x200
    UnkCharacter_l951f40* character;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220

    Vector3 Position() const { return Vector3(x, y, z); }
    void SetPosition(const Vector3* pos, bool teleport) {
        reinterpret_cast<void (*)(UnkPlayer_l951f40*, const Vector3*, bool)>(vtable[26])(this, pos, teleport);
    }
};

struct UnkPlatform_l951f40 {
    virtual void vf_0x0();
    u8 pad_0x8[0x28];
    UnkOwner_l951f40* owner;  // 0x30
    u8 pad_0x38[0x1f8];
    UnkNamed_l951f40* named;  // 0x230
    Vector3 pending;  // 0x238
    Vector3 moved;  // 0x244

    void vf_0x280(Vector3* delta) {
        reinterpret_cast<void (*)(UnkPlatform_l951f40*, Vector3*)>(Vtable()[80])(this, delta);
    }
    bool vf_0x288(Vector3* delta) {
        return reinterpret_cast<bool (*)(UnkPlatform_l951f40*, Vector3*)>(Vtable()[81])(this, delta);
    }
    void vf_0x290(Vector3* delta) {
        reinterpret_cast<void (*)(UnkPlatform_l951f40*, Vector3*)>(Vtable()[82])(this, delta);
    }
    void** Vtable() { return *reinterpret_cast<void***>(this); }
};

struct UnkMovablePlatform_l9518d8;
bool fn_71009518d8(UnkMovablePlatform_l9518d8* self, const CVector3D* delta, CVector3D* out);
struct UnkMovablePlatform_l951bf4;
bool fn_7100951bf4(UnkMovablePlatform_l951bf4* self, const CVector3D* delta, CVector3D* out);

static inline bool LimitMove_7100951f40(UnkPlatform_l951f40* self, const Vector3& delta, Vector3& out) {
    return fn_71009518d8(reinterpret_cast<UnkMovablePlatform_l9518d8*>(self),
                         reinterpret_cast<const CVector3D*>(&delta), reinterpret_cast<CVector3D*>(&out));
}
static inline bool CanMove_7100951f40(UnkPlatform_l951f40* self, const Vector3& delta, Vector3& out) {
    return fn_7100951bf4(reinterpret_cast<UnkMovablePlatform_l951bf4*>(self),
                         reinterpret_cast<const CVector3D*>(&delta), reinterpret_cast<CVector3D*>(&out));
}

inline bool IsNearZero_7100951f40(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

inline bool IsNearZero_7100951f40(const Vector3& v) {
    return IsNearZero_7100951f40(v.x) && IsNearZero_7100951f40(v.y) && IsNearZero_7100951f40(v.z);
}

template <class Ref>
inline bool IsSet_7100951f40(Ref* ref) {
    return ref && ref->handle;
}

// Adds the pending offset to the frame's and clears it.
inline void TakePending_7100951f40(Vector3& delta, Vector3& pending) {
    delta.x = pending.x + delta.x;
    delta.y = pending.y + delta.y;
    delta.z = pending.z + delta.z;
    pending.x = 0.0f;
    pending.y = 0.0f;
    pending.z = 0.0f;
}

// The object the reference holds.
static inline UnkCollider_l951f40* ObjectOf_7100951f40(UnkRef_l951f40* ref) {
    return reinterpret_cast<UnkColliderHandle_l951f40*>(ref->handle)->object;
}

static inline bool IsCollision_7100951f40(UnkCollider_l951f40* object) {
    return fn_710009d50c(object->GetType(), fn_710085fc44());
}

struct UnkSpikePlatform;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100951f40(UnkSpikePlatform* platform, f32 dt) {
    UnkPlatform_l951f40* self = reinterpret_cast<UnkPlatform_l951f40*>(platform);
    fn_71010d1ca0();

    UnkOwner_l951f40* owner = self->owner;
    Vector3 start(owner->transform[3], owner->transform[7], owner->transform[11]);

    Vector3 extra(0.0f, 0.0f, 0.0f);
    Vector3 delta(0.0f, 0.0f, 0.0f);
    Vector3 velocity(0.0f, 0.0f, 0.0f);
    UnkMatrix44_l951f40 rotation;
    for (s32 i = 0; i < 16; i++)
        rotation.m[i] = 0.0f;
    rotation.m[15] = 1.0f;
    rotation.m[10] = 1.0f;
    rotation.m[5] = 1.0f;
    rotation.m[0] = 1.0f;
    fn_71010d1e88(reinterpret_cast<UnkMovement3_ovb0048*>(self), owner->transform, &delta, dt, &velocity,
                  &rotation, &extra);

    TakePending_7100951f40(delta, self->pending);
    self->vf_0x280(&delta);

    UnkPlayer_l951f40* player = reinterpret_cast<UnkPlayer_l951f40*>(fn_7100dec788(g_unk_7101d47310));
    u32 resting = IsNearZero_7100951f40(delta);
    if (player && resting == 0 && player->movement) {
        // The player moves with the platform it hangs from or stands on.
        Vector3 player_pos = player->Position();
        Vector3 limited(0.0f, 0.0f, 0.0f);
        if (LimitMove_7100951f40(self, delta, limited)) {
            if (IsSet_7100951f40(player->movement->attached) ||
                (player->character && IsSet_7100951f40(player->character->attached))) {
                UnkCollider_l951f40* collider = IsSet_7100951f40(player->movement->attached)
                                                    ? player->movement->attached->handle->object
                                                    : ObjectOf_7100951f40(player->character->attached);
                if (collider && IsCollision_7100951f40(collider) && collider->owner == self->owner) {
                    Vector3 carried(0.0f, 0.0f, 0.0f);
                    if (!CanMove_7100951f40(self, delta, carried)) {
                        Vector3 pos = player_pos + carried;
                        player->SetPosition(&pos, true);
                    } else {
                        Vector3 pos = player_pos + delta;
                        player->SetPosition(&pos, true);
                    }
                }
            } else if (UnkCharacter_l951f40* character = player->character) {
                if (character->state && character->state->id == 13 && !character->vf_0x3b8()) {
                    UnkParams_l951f40* params = character->state->Params();
                    UnkOwner_l951f40* platform_owner = self->owner;
                    if ((params->platform ? params->platform->object : nullptr) == platform_owner) {
                        Vector3 pos = player_pos + delta;
                        player->SetPosition(&pos, true);
                    }
                }
            }
        } else if (!self->vf_0x288(&delta)) {
            self->pending = delta - limited;
            delta = limited;
            if (player->place && player->place->StandsOn(self)) {
                Vector3 carried(0.0f, 0.0f, 0.0f);
                if (CanMove_7100951f40(self, self->pending, carried)) {
                    f32 lift = 0.0f;
                    if (self->pending.y > 0.0f) {
                        UnkCharacter_l951f40* character = player->character;
                        UnkAnimationComponent* animation = player->animation;
                        if (character && animation && fn_710117b348(animation, fn_7100bf5e3c())) {
                            const UnkBounds_l951f40& bounds =
                                reinterpret_cast<UnkBox_l951f40*>(
                                    fn_7100976588(reinterpret_cast<UnkFlagged*>(character)))
                                    ->Bounds();
                            UnkCollisionContainer* collision = self->owner->collision;
                            UnkBox_l951f40* top = collision ? reinterpret_cast<UnkBox_l951f40*>(
                                                                  fn_71008640a4(collision, &self->named->name))
                                                            : nullptr;
                            lift = top->Bounds().max_y + delta.y - bounds.min_y + 0.0f;
                        }
                    }
                    Vector3 pos = Vector3(0.0f, lift, 0.0f) + (player_pos + self->pending);
                    player->SetPosition(&pos, true);
                    TakePending_7100951f40(delta, self->pending);
                } else {
                    Vector3 pos = player_pos + carried;
                    Vector3 moved = carried;
                    player->SetPosition(&pos, true);
                    delta.x = moved.x + delta.x;
                    delta.y = moved.y + delta.y;
                    delta.z = moved.z + delta.z;
                    self->pending.x -= moved.x;
                    self->pending.y -= moved.y;
                    self->pending.z -= moved.z;
                    self->vf_0x290(&delta);
                }
            }
        }
    }

    UnkOwner_l951f40* moved = self->owner;
    Vector3 target = Vector3(moved->transform[3], moved->transform[7], moved->transform[11]) + delta;
    moved->SetPosition(&target, true);
    self->moved = target - start;
    if (!IsNearZero_7100951f40(self->pending))
        fn_710117ab64(self->owner->animation, true, g_unk_7172739df0);
}
