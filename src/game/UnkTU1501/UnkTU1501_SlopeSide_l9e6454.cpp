// Unit 1501 (CSamusMovement): picks the contact to slide along (the current one, or the first of the contacts whose
// height lies in a band) and writes which side it goes to; a fast movement only slides on a 45-degree slope.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCountedArray.h"
#include "base/math/Vector3.h"
#include "types.h"

using base::math::Vector3;

struct UnkMovementOwner_b45a3;
bool fn_71010dca80(UnkMovementOwner_b45a3* self, const void* arg);
bool fn_710097e3f4(char* p0);
u32 fn_710099cbe8(char* p0);

struct UnkContactHandle_l9e6454 {
    u8 pad_0x0[0x10];
    void* target;
};

#pragma pack(push, 4)
struct UnkContact_l9e6454 {
    UnkContactHandle_l9e6454* handle;  // 0x0
    u8 pad_0x8[0xc];
    f32 x;  // 0x14
    u8 pad_0x18[8];
    Vector3 direction;  // 0x20
    Vector3 normal;     // 0x2c
    u8 pad_0x38[0x10];

    bool IsValid() const { return handle && handle->target; }
};
#pragma pack(pop)
static_assert(sizeof(UnkContact_l9e6454) == 0x48, "layout");

struct UnkContactSet_l9e6454 {
    u8 pad_0x0[0x14];
    f32 field_0x14;
    u8 pad_0x18[0xc];
    f32 speed;  // 0x24
    u8 pad_0x28[0x10];
    f32 x;  // 0x38
    u8 pad_0x3c[0x1c];
    base::UnkCountedArray<UnkContact_l9e6454, 0x20> contacts;  // 0x58
    u8 pad_0x95c[4];
    UnkContact_l9e6454 current;  // 0x960
};
static_assert(__builtin_offsetof(UnkContactSet_l9e6454, current) == 0x960, "layout");

struct UnkShape_l9e6454 {
    u8 pad_0x0[0x58];
    f32 height;
};

struct UnkState_l9e6454 {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkMovement_l9e6454 {
    u8 pad_0x0[0x2d08];
    UnkState_l9e6454* state;  // 0x2d08
    u8 pad_0x2d10[0x35d0 - 0x2d10];
    char field_0x35d0[0x3c30 - 0x35d0];
    char field_0x3c30[1];
};
static_assert(__builtin_offsetof(UnkMovement_l9e6454, field_0x3c30) == 0x3c30, "layout");

inline f32 UpOf(const Vector3& v) {
    return v.x * 0.0f + v.y * 1.0f + v.z * 0.0f;
}

inline bool IsNear(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

static inline s32 Sign(f32 value) {
    return (value > 0.0f) - (value < 0.0f);
}

bool fn_71009e6454(UnkMovement_l9e6454* self, const UnkShape_l9e6454* shape, UnkContactSet_l9e6454* set, bool flag,
                   f32* side) {
    if (self->state && self->state->kind == 5 && fn_710099cbe8(self->field_0x35d0) == 3 &&
        fn_710097e3f4(self->field_0x3c30))
        return false;
    if (fn_710099cbe8(self->field_0x35d0) == 2)
        return false;

    UnkContact_l9e6454* contact = nullptr;
    if (set->current.IsValid()) {
        contact = &set->current;
    } else {
        bool in_band = false;
        for (UnkContact_l9e6454 *it = set->contacts.begin(), *end = set->contacts.end(); !in_band && it != end; ++it) {
            f32 up = UpOf(it->direction);
            in_band = up > shape->height && up < shape->height * 0.5f;
            if (in_band)
                contact = it;
        }
    }
    if (!contact)
        return false;

    if (fn_71010dca80(reinterpret_cast<UnkMovementOwner_b45a3*>(self), contact) || flag)
        return false;
    if (set->field_0x14 != 0.0f)
        return false;
    if (!(set->speed <= 20.0f || IsNear(acosf(UpOf(contact->normal)), 0.78539816f)))
        return false;

    s32 sign = Sign(contact->normal.x);
    if (IsNear(contact->normal.x, 0.0f))
        sign = Sign(set->x - contact->x);
    *side = sign;
    return true;
}
