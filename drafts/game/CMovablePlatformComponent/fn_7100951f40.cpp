// CMovablePlatformComponent's unit (tools/tu_map.py unit 1431): the per-frame move. Runs the movement, adds
// the pending offset, and carries the player along when it stands on (or hangs from) the platform; a pending
// offset left over afterwards notifies the animation. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkShape.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkMovement3_ovb0048;

void fn_71010d1ca0();
void fn_71010d1e88(UnkMovement3_ovb0048* self, void* a, void* b, f32 t, void* c, void* d, void* e);
const base::reflection::CClass* fn_7100bf5e3c();  // CCharClassBorderUpTrack::refl_GetClass

__attribute__((visibility("hidden"))) extern const u8 g_unk_7172739df0[];

struct UnkVec3_l951f40 {
    f32 x, y, z;

    UnkVec3_l951f40() : x(0.0f), y(0.0f), z(0.0f) {}
    UnkVec3_l951f40(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
};

struct UnkMatrix44_l951f40 {
    f32 m[16];
};

// A shape or collision object as this function reads it: its top at +0x44 / +0x4c, a dirty flag at +0x60.
struct UnkBox_l951f40 {
    void** vtable;
    u8 pad_0x8[0x3c];
    f32 field_0x44;
    u8 pad_0x48[0x4];
    f32 field_0x4c;
    u8 pad_0x50[0x10];
    u8 field_0x60;

    void Refresh() { reinterpret_cast<void (*)(UnkBox_l951f40*)>(vtable[19])(this); }
};

struct UnkOwner_l951f40 {
    void** vtable;
    u8 pad_0x8[0x30];
    f32 transform[12];  // 0x38
    u8 pad_0x68[0x1b8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x78];
    UnkCollisionContainer* collision;  // 0x2a0

    void SetPosition(const UnkVec3_l951f40* pos, bool teleport) {
        reinterpret_cast<void (*)(UnkOwner_l951f40*, const UnkVec3_l951f40*, bool)>(vtable[26])(this, pos, teleport);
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
    UnkCollider_l951f40* object;  // 0x10
};

struct UnkRef_l951f40 {
    u8 pad_0x0[0x10];
    UnkHandle_l951f40* handle;  // 0x10
};

struct UnkMovement_l951f40 {
    u8 pad_0x0[0x128];
    UnkRef_l951f40* attached;  // 0x128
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

    bool vf_0x3b8() { return reinterpret_cast<bool (*)(UnkCharacter_l951f40*)>((*reinterpret_cast<void***>(this))[119])(this); }
};

struct UnkPlayerPlace_l951f40 {
    virtual bool vf_0x2c0(void* platform);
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

    void SetPosition(const UnkVec3_l951f40* pos, bool teleport) {
        reinterpret_cast<void (*)(UnkPlayer_l951f40*, const UnkVec3_l951f40*, bool)>(vtable[26])(this, pos, teleport);
    }
};

struct UnkPlatform_l951f40 {
    virtual void vf_0x0();
    u8 pad_0x8[0x28];
    UnkOwner_l951f40* owner;  // 0x30
    u8 pad_0x38[0x1f8];
    UnkNamed_l951f40* named;  // 0x230
    UnkVec3_l951f40 pending;  // 0x238
    UnkVec3_l951f40 moved;  // 0x244

    void vf_0x280() { reinterpret_cast<void (*)(UnkPlatform_l951f40*)>(Vtable()[80])(this); }
    bool vf_0x288(UnkVec3_l951f40* delta) {
        return reinterpret_cast<bool (*)(UnkPlatform_l951f40*, UnkVec3_l951f40*)>(Vtable()[81])(this, delta);
    }
    void vf_0x290(UnkVec3_l951f40* delta) {
        reinterpret_cast<void (*)(UnkPlatform_l951f40*, UnkVec3_l951f40*)>(Vtable()[82])(this, delta);
    }
    void** Vtable() { return *reinterpret_cast<void***>(this); }
};

bool fn_71009518d8(UnkPlatform_l951f40* self, UnkVec3_l951f40* delta, UnkVec3_l951f40* out);
bool fn_7100951bf4(UnkPlatform_l951f40* self, UnkVec3_l951f40* delta, UnkVec3_l951f40* out);

static const f32 kEpsilon_l951f40 = 0.001f;

inline bool IsNearZero(f32 v) {
    return v - kEpsilon_l951f40 <= 0.0f && v + kEpsilon_l951f40 >= 0.0f;
}

inline bool IsNearZero(const UnkVec3_l951f40& v) {
    return IsNearZero(v.x) && IsNearZero(v.y) && IsNearZero(v.z);
}

inline bool IsSet(UnkRef_l951f40* ref) {
    return ref && ref->handle;
}

void fn_7100951f40(UnkPlatform_l951f40* self, f32 dt) {
    fn_71010d1ca0();

    UnkOwner_l951f40* owner = self->owner;
    f32 startX = owner->transform[3];
    f32 startY = owner->transform[7];
    f32 startZ = owner->transform[11];

    UnkVec3_l951f40 extra;
    UnkVec3_l951f40 delta;
    UnkVec3_l951f40 velocity;
    UnkMatrix44_l951f40 rotation;
    for (s32 i = 0; i < 16; i++)
        rotation.m[i] = 0.0f;
    rotation.m[15] = 1.0f;
    rotation.m[10] = 1.0f;
    rotation.m[5] = 1.0f;
    rotation.m[0] = 1.0f;
    fn_71010d1e88(reinterpret_cast<UnkMovement3_ovb0048*>(self), owner->transform, &delta, dt, &velocity,
                  &rotation, &extra);

    delta.x = self->pending.x + delta.x;
    delta.y = self->pending.y + delta.y;
    delta.z = self->pending.z + delta.z;
    self->pending.x = 0.0f;
    self->pending.y = 0.0f;
    self->pending.z = 0.0f;
    self->vf_0x280();

    UnkPlayer_l951f40* player = reinterpret_cast<UnkPlayer_l951f40*>(fn_7100dec788(g_unk_7101d47310));
    bool resting = IsNearZero(delta);
    if (player && !resting && player->movement) {
        f32 playerX = player->x;
        f32 playerY = player->y;
        f32 playerZ = player->z;
        UnkVec3_l951f40 limited;
        if (fn_71009518d8(self, &delta, &limited)) {
            UnkRef_l951f40* ref = player->movement->attached;
            UnkCharacter_l951f40* character;
            if (!IsSet(ref)) {
                character = player->character;
                if (!character)
                    goto done;
                if (!IsSet(character->attached)) {
                    UnkState_l951f40* state = character->state;
                    if (!state || state->id != 13 || character->vf_0x3b8())
                        goto done;
                    UnkHandle_l951f40* platform = character->state->Params()->platform;
                    if ((platform ? platform->object : nullptr) !=
                        reinterpret_cast<UnkCollider_l951f40*>(self->owner))
                        goto done;
                    UnkVec3_l951f40 pos(playerX + delta.x, playerY + delta.y, playerZ + delta.z);
                    player->SetPosition(&pos, true);
                    goto done;
                }
            }
            {
                UnkRef_l951f40* use = IsSet(ref) ? ref : player->character->attached;
                UnkCollider_l951f40* collider = use->handle->object;
                if (!collider || !fn_710009d50c(collider->GetType(), fn_710085fc44()) ||
                    collider->owner != self->owner)
                    goto done;
                UnkVec3_l951f40 carried;
                UnkVec3_l951f40 pos;
                if (fn_7100951bf4(self, &delta, &carried))
                    pos = UnkVec3_l951f40(playerX + delta.x, playerY + delta.y, playerZ + delta.z);
                else
                    pos = UnkVec3_l951f40(playerX + carried.x, playerY + carried.y, playerZ + carried.z);
                player->SetPosition(&pos, true);
            }
        } else {
            if (self->vf_0x288(&delta))
                goto done;
            self->pending.y = delta.y - limited.y;
            self->pending.x = delta.x - limited.x;
            self->pending.z = delta.z - limited.z;
            delta.x = limited.x;
            delta.y = limited.y;
            delta.z = limited.z;
            UnkPlayerPlace_l951f40* place = player->place;
            if (!place || !place->vf_0x2c0(self))
                goto done;
            UnkVec3_l951f40 carried;
            if (fn_7100951bf4(self, &self->pending, &carried)) {
                f32 lift = 0.0f;
                if (self->pending.y > 0.0f) {
                    UnkCharacter_l951f40* character = player->character;
                    UnkAnimationComponent* animation = player->animation;
                    if (character && animation && fn_710117b348(animation, fn_7100bf5e3c())) {
                        UnkBox_l951f40* shape = reinterpret_cast<UnkBox_l951f40*>(
                            fn_7100976588(reinterpret_cast<UnkFlagged*>(character)));
                        if (shape->field_0x60)
                            shape->Refresh();
                        UnkCollisionContainer* collision = self->owner->collision;
                        UnkBox_l951f40* top = collision ? reinterpret_cast<UnkBox_l951f40*>(
                                                              fn_71008640a4(collision, &self->named->name))
                                                        : nullptr;
                        if (top->field_0x60)
                            top->Refresh();
                        lift = top->field_0x4c + delta.y - shape->field_0x44 + 0.0f;
                    }
                }
                UnkVec3_l951f40 pos(playerX + self->pending.x + 0.0f, lift + (playerY + self->pending.y),
                                    playerZ + self->pending.z + 0.0f);
                player->SetPosition(&pos, true);
                delta.x = self->pending.x + delta.x;
                delta.y = self->pending.y + delta.y;
                delta.z = self->pending.z + delta.z;
                self->pending.x = 0.0f;
                self->pending.y = 0.0f;
                self->pending.z = 0.0f;
            } else {
                f32 cx = carried.x;
                f32 cy = carried.y;
                f32 cz = carried.z;
                UnkVec3_l951f40 pos(playerX + cx, playerY + cy, playerZ + cz);
                player->SetPosition(&pos, true);
                delta.x = cx + delta.x;
                delta.y = cy + delta.y;
                delta.z = cz + delta.z;
                self->pending.x -= cx;
                self->pending.y -= cy;
                self->pending.z -= cz;
                self->vf_0x290(&delta);
            }
        }
    }
done:
    UnkOwner_l951f40* moved = self->owner;
    UnkVec3_l951f40 target(moved->transform[3] + delta.x, moved->transform[7] + delta.y,
                           moved->transform[11] + delta.z);
    moved->SetPosition(&target, true);
    self->moved.y = target.y - startY;
    self->moved.x = target.x - startX;
    self->moved.z = target.z - startZ;
    if (!IsNearZero(self->pending))
        fn_710117ab64(self->owner->animation, true, g_unk_7172739df0);
}
