// CFakePhysicsMovement unit: constructor of a movement over the character movement base: sets its
// vtable, builds the node list at 0x238, fills the tuning fields (one random angle), then calls its
// virtual reset. Inferred names, layouts and comments are unchecked unless marked.
#include <stdlib.h>

#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/CGooplotAIComponent.h"
#include "game/CMovementComponent.h"
#include "types.h"

extern void* g_unk_7101cb0740[];

struct UnkFakeNode_l0d00d0 {
    u64 field_0x0;
    u64 field_0x8;
    UnkFakeNode_l0d00d0* next;
};

struct UnkVec2_l0d00d0 {
    f32 x;
    f32 y;
};

struct UnkVec3_l0d00d0 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkBlock_l0d00d0 {
    UnkVec3_l0d00d0 pos;  // 0x0
    UnkVec3_l0d00d0 a;    // 0xc
    UnkVec3_l0d00d0 b;    // 0x18
    UnkVec3_l0d00d0 c;    // 0x24
};

struct UnkFlags_l0d00d0 {
    bool a;
    bool b;
    bool c;
    bool d;
};

struct UnkTiming_l0d00d0 {
    f32 time;
    u32 count;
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
    UnkVec2_l0d00d0 field_0x26c;
    u32 field_0x274;
    bool field_0x278;
    u8 pad_0x279[0x3];
    f32 field_0x27c;
    UnkVec2_l0d00d0 field_0x280;
    u64 field_0x288;
    u64 field_0x290;
    f32 field_0x298;
    UnkTiming_l0d00d0 field_0x29c;
    f32 field_0x2a4;
    UnkFlags_l0d00d0 field_0x2a8;
    f32 field_0x2ac;
    UnkVec2_l0d00d0 field_0x2b0;
    bool field_0x2b8;
    u8 pad_0x2b9[0x3];
    UnkBlock_l0d00d0 block;  // 0x2bc
    bool field_0x2ec;
    bool field_0x2ed;
    u8 pad_0x2ee[0x2];
    u32 field_0x2f0;
    u32 field_0x2f4;
    bool field_0x2f8;
    u8 pad_0x2f9[0x3];
    u32 field_0x2fc;
};
static_assert(__builtin_offsetof(UnkFakePhysicsMovement_l0d00d0, block) == 0x2bc, "layout");
static_assert(__builtin_offsetof(UnkFakePhysicsMovement_l0d00d0, field_0x2fc) == 0x2fc, "layout");

// Default values the constructor copies in.
static const UnkVec2_l0d00d0 kDefaultRange = {0.0f, -1500.0f};
static const UnkFlags_l0d00d0 kDefaultFlags = {true, true, true, true};
static const UnkVec2_l0d00d0 kDefaultAngles = {0.0f, -1.57f};
static const UnkVec3_l0d00d0 kZero = {0.0f, 0.0f, 0.0f};
static const UnkTiming_l0d00d0 kDefaultTiming = {0.5f, 5};

// A random value in [lo, hi].
static inline f32 RandomRange(f32 lo, f32 hi) {
    f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
    return r * (hi - lo) + lo;
}

void fn_71010d00d0(UnkFakePhysicsMovement_l0d00d0* self) {
    fn_71010d0754(reinterpret_cast<UnkCharacterMovementFull_ovb0021*>(self));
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
    self->field_0x278 = true;
    self->field_0x298 = -1.0f;
    self->field_0x280 = kDefaultRange;
    self->field_0x288 = 0;
    self->field_0x290 = 0;
    self->field_0x2a4 = 0.0f;
    self->field_0x2f4 = 0;
    self->field_0x2f8 = false;
    self->block = UnkBlock_l0d00d0();
    self->field_0x2fc = 7;
    self->field_0x26c = kDefaultRange;
    self->field_0x268 = 1.0f;
    self->field_0x27c = 50.0f;
    self->field_0x274 = 0;
    self->field_0x2a8 = kDefaultFlags;

    self->field_0x2ac = RandomRange(0.0f, 3.14f);
    self->field_0x2b0 = kDefaultAngles;
    self->field_0x2b8 = false;
    self->block.pos = kZero;
    self->field_0x29c = kDefaultTiming;
    self->field_0x2ec = false;
    self->field_0x2ed = true;
    self->field_0x2f0 = 0;

    reinterpret_cast<void (*)(UnkFakePhysicsMovement_l0d00d0*)>(self->vtable[3])(self);
}
