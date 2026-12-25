// CAbilityShinespark's unit (tools/tu_map.py, unit 433): a contact while sparking (state 4). Hands the
// contact to one of three handlers by the spark's direction (vertical, horizontal or diagonal), then records
// whether the body moved under 50 units, unless a breakable tile among the contact points took the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityLayout.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkEnergyWaveFlags_ovb22.h"
#include "types.h"

UnkEnergyWaveFlags_ovb22 fn_710032b328(CAbility* entry, void* a, void* b);

// The tile's flags for the spark. fn_710032b328 doesn't read its last argument, and the original leaves it
// unloaded here.
inline UnkEnergyWaveFlags_ovb22 TileFlags(CAbility* self, UnkQueryObj* tile) {
    using FlagsFn = UnkEnergyWaveFlags_ovb22 (*)(CAbility*, void*, UnkNoArg);
    return reinterpret_cast<FlagsFn>(&fn_710032b328)(self, tile, UnkNoArg());
}

using base::math::Vector3;

inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector3 operator-(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline Vector3 operator*(const Vector3& a, f32 s) {
    return Vector3(a.x * s, a.y * s, a.z * s);
}

inline f32 Dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline f32 SpeedOf(const Vector3& velocity) {
    return sqrtf(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
}

inline bool Near(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

inline bool Near(const Vector3& a, const Vector3& b) {
    return a.x - 0.001f <= b.x && a.x + 0.001f >= b.x && a.y - 0.001f <= b.y && a.y + 0.001f >= b.y &&
           a.z - 0.001f <= b.z && a.z + 0.001f >= b.z;
}

struct UnkBox_l32a5ac {
    Vector3 min;
    Vector3 max;
};

// The body's shape: its bounds (virtual slot 0x28, given its transform at +0x8) and its centre (slot 0x68).
struct UnkShape_l32a5ac {
    void** vtable;
    u8 transform[1];  // 0x8

    UnkBox_l32a5ac Bounds() {
        return reinterpret_cast<UnkBox_l32a5ac (*)(UnkShape_l32a5ac*, void*)>(vtable[0x28 / 8])(this, transform);
    }
    Vector3 Center() {
        return reinterpret_cast<Vector3 (*)(UnkShape_l32a5ac*)>(vtable[0x68 / 8])(this);
    }
};

struct UnkBody_l32a5ac {
    u8 pad_0x0[0x158];
    UnkShape_l32a5ac* shape;  // 0x158
};

struct UnkColliderLink_l32a5ac {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* object;  // 0x10
};

struct UnkCollider_l32a5ac {
    u8 pad_0x0[0x10];
    UnkColliderLink_l32a5ac* link;  // 0x10
};

// One point of a contact (0x48 bytes, 4-aligned: an array of them starts at +0x5c of the contact).
struct __attribute__((packed, aligned(4))) UnkContactPoint_l32a5ac {
    UnkCollider_l32a5ac* collider;
    u8 pad_0x8[0xc];
    Vector3 pos;  // 0x14
    u8 pad_0x20[0xc];
    Vector3 normal;  // 0x2c
    u8 pad_0x38[0x10];
};
static_assert(sizeof(UnkContactPoint_l32a5ac) == 0x48, "UnkContactPoint_l32a5ac layout");

struct UnkContact_l32a5ac {
    u8 pad_0x0[0x8];
    UnkBody_l32a5ac* body;  // 0x8
    u8 pad_0x10[0x4];
    Vector3 velocity;  // 0x14
    u8 pad_0x20[0x18];
    Vector3 pos;  // 0x38
    u8 pad_0x44[0xc];
    f32 field_0x50;
    u8 pad_0x54[0x4];
    u32 count;  // 0x58
    alignas(4) u8 storage[8 * sizeof(UnkContactPoint_l32a5ac)];  // 0x5c (the real capacity is unknown)

    UnkContactPoint_l32a5ac* begin() { return reinterpret_cast<UnkContactPoint_l32a5ac*>(storage); }
    UnkContactPoint_l32a5ac* end() { return begin() + count; }
};
static_assert(__builtin_offsetof(UnkContact_l32a5ac, storage) == 0x5c, "UnkContact_l32a5ac layout");

struct UnkShinesparkOwner_l32a5ac {
    u8 pad_0x0[0x1f8];
    void* field_0x1f8;
};

struct UnkShinesparkState_l32a5ac {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkAbilityShinespark_l32a5ac : CAbility {
    u8 pad_0x390[0x3ac - 0x390];
    Vector3 direction;  // 0x3ac
    u8 pad_0x3b8[0x440 - 0x3b8];
    bool slow;  // 0x440
    u8 pad_0x441[0x6b0 - 0x441];
    UnkShinesparkState_l32a5ac* state;  // 0x6b0
};

// The contact as the two handlers see it: the motion and the point hit.
struct UnkShinesparkMotion;
struct UnkShinesparkInput;
void fn_710032aad8(void* owner, UnkShinesparkMotion* motion, const base::math::Vector3* front,
                   const base::math::Vector3* back, bool vertical, bool locked, const base::math::Vector3* base,
                   UnkShinesparkInput* input);
void fn_710032ac08(void* owner, UnkShinesparkMotion* motion, const base::math::Vector3* top,
                   const base::math::Vector3* bottom, bool vertical, bool locked, const base::math::Vector3* base,
                   UnkShinesparkInput* input);
struct UnkShinespark_l32ad30;
struct UnkShinesparkContact_l32ad30;
struct UnkShinesparkHit_l32ad30;
void fn_710032ad30(UnkShinespark_l32ad30* self, UnkShinesparkContact_l32ad30* contact, const Vector3* half,
                   bool along_y, bool along_x, const Vector3* center, const void* unused_box,
                   UnkShinesparkHit_l32ad30* hit);

inline bool IsTileGroup(base::reflection::ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100ca0484());
}

void fn_710032a5ac(UnkAbilityShinespark_l32a5ac* self, UnkContactPoint_l32a5ac* hit, void* unused_a,
                   void* unused_b, void* unused_c, UnkContact_l32a5ac* contact) {
    if (!self->state || self->state->kind != 4)
        return;
    if (contact->field_0x50 <= 0.0f)
        return;

    UnkShape_l32a5ac* shape = contact->body->shape;
    UnkBox_l32a5ac box = shape->Bounds();
    Vector3 half = (box.max - box.min) * 0.5f;
    Vector3 point = contact->pos + shape->Center();
    Vector3 delta = point - hit->pos;

    const Vector3& dir = self->direction;
    bool vertical = Near(dir, Vector3(0.0f, 1.0f, 0.0f)) || Near(dir, Vector3(0.0f, -1.0f, 0.0f));
    bool horizontal =
        Near(dir, Vector3(1.0f, 0.0f, 0.0f)) || Near(dir, Vector3(-1.0f, 0.0f, 0.0f));
    f32 up = Dot(hit->normal, Vector3(0.0f, 1.0f, 0.0f));
    f32 side = Dot(hit->normal, Vector3(1.0f, 0.0f, 0.0f));
    bool along_y = Near(fabsf(up), 1.0f);
    bool along_x = Near(fabsf(side), 1.0f);

    UnkShinesparkMotion* motion = reinterpret_cast<UnkShinesparkMotion*>(contact);
    UnkShinesparkInput* input = reinterpret_cast<UnkShinesparkInput*>(hit);
    if (vertical)
        fn_710032aad8(self, motion, &half, &delta, along_y, along_x, &point, input);
    else if (horizontal)
        fn_710032ac08(self, motion, &half, &delta, along_y, along_x, &point, input);
    else
        fn_710032ad30(reinterpret_cast<UnkShinespark_l32ad30*>(self),
                      reinterpret_cast<UnkShinesparkContact_l32ad30*>(contact), &half, along_y, along_x, &point, &box,
                      reinterpret_cast<UnkShinesparkHit_l32ad30*>(hit));

    bool slow = SpeedOf(contact->velocity) < 50.0f;
    if (!slow && static_cast<UnkShinesparkOwner_l32a5ac*>(self->component->field_0x30)->field_0x1f8) {
        base::reflection::ReflectedObject* object = hit->collider->link->object;
        if ((!object || !IsTileGroup(object)) && contact->count != 0) {
            for (UnkContactPoint_l32a5ac& p : *contact) {
                base::reflection::ReflectedObject* other = p.collider->link->object;
                if (!other || !IsTileGroup(other))
                    continue;
                UnkQueryObj* tile = fn_7100ca2048(other, &p.pos, 1);
                if (tile && (TileFlags(self, tile).bits & 1))
                    return;
            }
        }
    }
    self->slow = slow;
}
