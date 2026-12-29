// CFakePhysicsMovement unit: constructor of a movement over the character movement base: sets its vtable, empties
// the list at 0x238, sets its fields (one to a random value up to 3.14), then calls its slot 0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CGooplotAIComponent.h"
#include "game/CMovementComponent.h"
#include "types.h"

using base::math::Vector3;

extern void* g_unk_7101cb0740[];

struct UnkFakeNode_l0d00d0 {
    u64 field_0x0;
    u64 field_0x8;
    UnkFakeNode_l0d00d0* next;
};

struct UnkFlags_l0d00d0 {
    bool a;
    bool b;
    bool c;
    bool d;
};

struct UnkPair_l0d00d0 {
    f32 first;
    u32 second;
};

struct UnkFakePhysicsMovement_l0d00d0 {
    void** vtable;
    u8 pad_0x8[0x228];
    bool field_0x230;
    bool field_0x231;
    u8 pad_0x232[0x2];
    u32 field_0x234;
    base::UnkVtableList<UnkFakeNode_l0d00d0> list;  // 0x238
    f32 field_0x268;
    base::math::CVector2D field_0x26c;
    f32 field_0x274;
    bool field_0x278;
    u8 pad_0x279[0x3];
    f32 field_0x27c;
    base::math::CVector2D field_0x280;
    base::math::CVector2D field_0x288;
    base::math::CVector2D field_0x290;
    f32 field_0x298;
    UnkPair_l0d00d0 field_0x29c;
    f32 field_0x2a4;
    UnkFlags_l0d00d0 field_0x2a8;
    f32 field_0x2ac;
    base::math::CVector2D field_0x2b0;
    bool field_0x2b8;
    u8 pad_0x2b9[0x3];
    base::math::CVector2D field_0x2bc;
    f32 field_0x2c4;
    Vector3 field_0x2c8;
    Vector3 field_0x2d4;
    Vector3 field_0x2e0;
    bool field_0x2ec;
    bool field_0x2ed;
    u8 pad_0x2ee[0x2];
    u32 field_0x2f0;
    u32 field_0x2f4;
    bool field_0x2f8;
    u8 pad_0x2f9[0x3];
    u32 field_0x2fc;
};
static_assert(__builtin_offsetof(UnkFakePhysicsMovement_l0d00d0, field_0x2bc) == 0x2bc, "layout");
static_assert(__builtin_offsetof(UnkFakePhysicsMovement_l0d00d0, field_0x2fc) == 0x2fc, "layout");

// Values the constructor copies in.
static const base::math::CVector2D kZero = {0.0f, 0.0f};
static const base::math::CVector2D kVector = {0.0f, -1500.0f};
static const UnkFlags_l0d00d0 kFlags = {true, true, true, true};
static const base::math::CVector2D kVector_0x2b0 = {0.0f, -1.57f};
static const UnkPair_l0d00d0 kPair = {0.5f, 5};

// A random value in [lo, hi].
static inline f32 RandomRange(f32 lo, f32 hi) {
    f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
    return r * (hi - lo) + lo;
}

void fn_71010d00d0(UnkCharacterMovementFull_ovb0021* base) {
    fn_71010d0754(base);
    UnkFakePhysicsMovement_l0d00d0* self = reinterpret_cast<UnkFakePhysicsMovement_l0d00d0*>(base);
    self->vtable = &g_unk_7101cb0740[2];
    self->field_0x230 = false;
    self->field_0x231 = true;
    self->field_0x234 = 0;
    self->list.vtable = &g_unk_7101a4d8b8[2];
    self->list.count = 0;
    self->list.head = nullptr;
    self->list.tail = nullptr;
    self->list.allocator = GetDefaultAllocator();
    self->list.flags = 0x13;
    self->field_0x26c = kZero;
    self->field_0x278 = true;
    self->field_0x280 = kVector;
    self->field_0x288 = kZero;
    self->field_0x290 = kZero;
    self->field_0x298 = -1.0f;
    self->field_0x2a4 = 0.0f;
    self->field_0x2f4 = 0;
    self->field_0x2bc = kZero;
    self->field_0x2f8 = false;
    self->field_0x2c4 = 0.0f;
    self->field_0x2c8 = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x2d4 = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x2e0 = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x2fc = 7;

    self->field_0x26c = kVector;
    self->field_0x268 = 1.0f;
    self->field_0x27c = 50.0f;
    self->field_0x274 = 0.0f;
    self->field_0x2a8 = kFlags;
    const f32 random = RandomRange(0.0f, 3.14f);
    self->field_0x2ec = false;
    self->field_0x2ed = true;
    self->field_0x2ac = random;
    self->field_0x2b0 = kVector_0x2b0;
    self->field_0x2b8 = false;
    self->field_0x2bc = kZero;
    self->field_0x2c4 = 0.0f;
    self->field_0x29c = kPair;
    self->field_0x2f0 = 0;

    reinterpret_cast<void (*)(UnkFakePhysicsMovement_l0d00d0*)>(self->vtable[3])(self);
}
