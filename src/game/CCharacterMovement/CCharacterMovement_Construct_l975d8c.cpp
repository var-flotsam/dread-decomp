// CCharacterMovement (unit 1445): the constructor. Runs the movement component's own constructor, then sets
// the vtable and every member to its start value. Names and layouts are placeholders.
#include "base/UnkInitRecord_0x5c.h"
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "game/CMovementComponent.h"
#include "game/UnkTU39.h"
#include "types.h"

extern void* g_unk_7101a854c8[];  // CCharacterMovement's vtable (reached through the GOT)

struct UnkRefObject;
struct WeakHandle;
struct UnkMoveTracker_ovb0021;
void fn_7100d4c17c(UnkMoveTracker_ovb0021* self);

struct UnkCharMoveVirtual_A5_b65;
void fn_710097a838(UnkCharMoveVirtual_A5_b65* self, void* a, void* b, void* c, void* d, void* e, void* f);
void fn_710097a844(UnkCharMoveVirtual_A5_b65* self, void* a, void* b, void* c, void* d, void* e);

struct UnkTimedEntry_l975d8c;

struct Vec3_l975d8c {
    f32 x, y, z;
    void SetZero() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct UnkContact_l975d8c {
    UnkRefObject* object;
    UnkRefObject* field_0x8;
    s32 id;
    Vec3_l975d8c point;
    Vec3_l975d8c field_0x20;
    Vec3_l975d8c normal;
    Vec3_l975d8c field_0x38;

    void Reset() {
        object = nullptr;
        field_0x8 = nullptr;
        id = -1;
        point.SetZero();
        field_0x20.SetZero();
        normal.SetZero();
        field_0x38.SetZero();
    }
};

// Zeroes the matrix, then sets its diagonal.
static void SetIdentity(base::math::Matrix44* t) {
    t->m[0] = 0.0f;
    t->m[1] = 0.0f;
    t->m[2] = 0.0f;
    t->m[3] = 0.0f;
    t->m[4] = 0.0f;
    t->m[5] = 0.0f;
    t->m[6] = 0.0f;
    t->m[7] = 0.0f;
    t->m[8] = 0.0f;
    t->m[9] = 0.0f;
    t->m[10] = 0.0f;
    t->m[11] = 0.0f;
    t->m[12] = 0.0f;
    t->m[13] = 0.0f;
    t->m[14] = 0.0f;
    t->m[15] = 0.0f;
    t->m[15] = 1.0f;
    t->m[10] = 1.0f;
    t->m[5] = 1.0f;
    t->m[0] = 1.0f;
}

// An object and one of its member functions, called back later.
template <class Fn>
struct UnkDelegate_l975d8c {
    void* object;
    Fn function;
};

struct UnkCharacterMovement_l975d8c {
    void** vtable;
    u8 unk_0x8[0x228];
    UnkContact_l975d8c contact;  // 0x230
    UnkRefObject* field_0x278;
    f32 field_0x280;
    u8 record_0x284[0x5c];
    Vec3_l975d8c field_0x2e0;
    Vec3_l975d8c field_0x2ec;
    base::math::Matrix44 transform;  // 0x2f8
    u8 record_0x338[0x5c];
    u8 unk_0x394[0x2];
    u8 field_0x396;
    u8 unk_0x397;
    WeakHandle* target;  // 0x398
    u64 field_0x3a0;
    u16 field_0x3a8;
    u8 field_0x3aa;
    u8 unk_0x3ab;
    u32 field_0x3ac;
    u8 tracker[0x8];  // 0x3b0
    u64 field_0x3b8;
    u64 field_0x3c0;
    u32 field_0x3c8;
    u32 field_0x3cc;
    u32 field_0x3d0;
    u8 unk_0x3d4[0x4];
    UnkDelegate_l975d8c<void (*)(UnkCharMoveVirtual_A5_b65*, void*, void*, void*, void*, void*, void*)> on_a;  // 0x3d8
    UnkDelegate_l975d8c<void (*)(UnkCharMoveVirtual_A5_b65*, void*, void*, void*, void*, void*)> on_b;  // 0x3e8
    base::global::CRntVector<UnkTimedEntry_l975d8c> timed;  // 0x3f8
    u16 cell;  // 0x420
    s32 cell_frame;  // 0x424
    u8 slot_0x428[0xb0];
    u8 slot_0x4d8[0xb0];
    u8 slot_0x588[0xb0];
    u8 slot_0x638[0xb0];
};
static_assert(__builtin_offsetof(UnkCharacterMovement_l975d8c, field_0x280) == 0x280, "layout");
static_assert(__builtin_offsetof(UnkCharacterMovement_l975d8c, record_0x338) == 0x338, "layout");
static_assert(__builtin_offsetof(UnkCharacterMovement_l975d8c, target) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkCharacterMovement_l975d8c, on_a) == 0x3d8, "layout");
static_assert(__builtin_offsetof(UnkCharacterMovement_l975d8c, timed) == 0x3f8, "layout");
static_assert(__builtin_offsetof(UnkCharacterMovement_l975d8c, slot_0x428) == 0x428, "layout");

void fn_7100975d8c(UnkCharacterMovement_l975d8c* self) {
    fn_71010d0754(reinterpret_cast<UnkCharacterMovementFull_ovb0021*>(self));
    self->vtable = &g_unk_7101a854c8[2];
    self->contact.Reset();
    self->field_0x278 = nullptr;
    self->field_0x280 = -1.0f;

    fn_7100025624(self->record_0x284);
    self->field_0x2e0.SetZero();
    self->field_0x2ec.SetZero();
    SetIdentity(&self->transform);

    fn_7100025624(self->record_0x338);
    self->field_0x396 = 0;
    self->target = nullptr;
    self->field_0x3a0 = 0;
    self->field_0x3a8 = 0;
    self->field_0x3aa = 0;
    self->field_0x3ac = 0;

    fn_7100d4c17c(reinterpret_cast<UnkMoveTracker_ovb0021*>(self->tracker));
    self->field_0x3b8 = 0;
    self->field_0x3c0 = 0;
    self->field_0x3c8 = 1;
    self->field_0x3cc = 1;
    self->field_0x3d0 = 1;
    self->on_a.object = nullptr;
    self->on_a.function = nullptr;
    self->on_b.object = nullptr;
    self->on_b.function = nullptr;
    self->timed.data = nullptr;
    self->timed.count = 0;
    self->timed.capacity = 0;
    self->timed.step = 10;
    self->timed.grow_on_access = true;
    self->timed.flags = 0xf;
    self->timed.allocator = GetDefaultAllocator();
    self->cell = 0xffff;
    self->cell_frame = -1;

    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(self->slot_0x428));
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(self->slot_0x4d8));
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(self->slot_0x588));
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(self->slot_0x638));

    self->on_a.object = self;
    self->on_a.function = fn_710097a838;
    self->on_b.object = self;
    self->on_b.function = fn_710097a844;
}
