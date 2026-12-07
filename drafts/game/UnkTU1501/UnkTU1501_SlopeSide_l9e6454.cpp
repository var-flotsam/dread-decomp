// Unit 1501 (CSamusMovement): picks the contact to slide along (the current one, or the first of the
// contacts whose height lies in a band) and, when it is a 45-degree slope, writes which side it goes to.
// Names and layouts are placeholders.
#include "types.h"

extern "C" float acosf(float);

struct UnkMovementOwner_b45a3;
bool fn_71010dca80(UnkMovementOwner_b45a3* self, const void* arg);
bool fn_710097e3f4(char* p0);
u32 fn_710099cbe8(char* p0);

struct UnkVec3_l9e6454 {
    f32 x, y, z;
};

// One contact of the list (0x48 bytes).
struct UnkContact_l9e6454 {
    u8 pad_0x0[0x14];
    f32 field_0x14;
    u8 pad_0x18[8];
    UnkVec3_l9e6454 direction;  // 0x20
    UnkVec3_l9e6454 normal;     // 0x2c
    u8 pad_0x38[0x10];
};
static_assert(sizeof(UnkContact_l9e6454) == 0x48, "UnkContact_l9e6454 size");

struct UnkHandle_l9e6454 {
    u8 pad_0x0[0x10];
    void* target;
};

// The current contact, at +0x960 of the contact set: valid when its handle points at something.
struct UnkCurrentContact_l9e6454 {
    UnkHandle_l9e6454* handle;

    bool IsValid() const { return handle && handle->target; }
};

struct UnkContactSet_l9e6454 {
    u8 pad_0x0[0x14];
    f32 field_0x14;
    u8 pad_0x18[0xc];
    f32 speed;  // 0x24
    u8 pad_0x28[0x10];
    f32 field_0x38;
    u8 pad_0x3c[0x1c];
    u32 count;                          // 0x58
    UnkContact_l9e6454 contacts[0x20];  // 0x5c
    u8 pad_0x95c[4];
    UnkCurrentContact_l9e6454 current;  // 0x960
};
static_assert(__builtin_offsetof(UnkContactSet_l9e6454, current) == 0x960, "UnkContactSet_l9e6454 layout");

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
static_assert(__builtin_offsetof(UnkMovement_l9e6454, field_0x3c30) == 0x3c30, "UnkMovement_l9e6454 layout");

static inline f32 UpDot(const UnkVec3_l9e6454& v) {
    return v.x * 0.0f + v.y * 1.0f + v.z * 0.0f;
}

static inline bool NearlyEqual(f32 a, f32 b) {
    const f32 eps = 0.001f;
    return a + eps >= b && a - eps <= b;
}

// The first contact whose direction points up by more than `height` and less than half of it.
static inline UnkContact_l9e6454* FindInBand(UnkContact_l9e6454* begin, UnkContact_l9e6454* end, f32 height) {
    UnkContact_l9e6454* found = nullptr;
    for (UnkContact_l9e6454* it = begin; it != end; ++it) {
        f32 up = UpDot(it->direction);
        bool in_band = (up > height) & (up < height * 0.5f);
        if (in_band) {
            found = it;
            break;
        }
    }
    return found;
}

static inline s32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

bool fn_71009e6454(UnkMovement_l9e6454* self, const UnkShape_l9e6454* shape, UnkContactSet_l9e6454* set,
                   bool flag, f32* side) {
    if (self->state && self->state->kind == 5 && fn_710099cbe8(self->field_0x35d0) == 3 &&
        fn_710097e3f4(self->field_0x3c30))
        return false;
    if (fn_710099cbe8(self->field_0x35d0) == 2)
        return false;

    UnkContact_l9e6454* contact;
    if (set->current.IsValid()) {
        contact = reinterpret_cast<UnkContact_l9e6454*>(&set->current);
    } else {
        contact = FindInBand(set->contacts, &set->contacts[set->count], shape->height);
        if (!contact)
            return false;
    }

    if (fn_71010dca80(reinterpret_cast<UnkMovementOwner_b45a3*>(self), contact))
        return false;
    if (flag)
        return false;
    if (set->field_0x14 != 0.0f)
        return false;
    if (set->speed > 20.0f && !NearlyEqual(acosf(UpDot(contact->normal)), 0.78539819f))
        return false;

    s32 sign = Sign(contact->normal.x);
    if (NearlyEqual(contact->normal.x, 0.0f))
        sign = Sign(set->field_0x38 - contact->field_0x14);
    *side = sign;
    return true;
}
