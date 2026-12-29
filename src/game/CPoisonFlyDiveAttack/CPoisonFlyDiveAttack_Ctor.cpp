// CPoisonFlyDiveAttack: two identical constructors (fn_71006311e8, fn_71006335bc). The attack base constructor fn_710036069c,
// the vtable, a cleared word at +0x28, three vectors at +0x30, +0x3c and +0x48 set to the zero vector
// g_unk_7101647790, cleared fields up to +0x6c and a member at +0x70 (vtable g_unk_7101a2aef8) with
// its fields cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAttack.h"
#include "game/CAutclastChargeAttack.h"
#include "types.h"

extern void* g_unk_7101a57f68[];

using base::math::Vector3;

struct UnkPoisonFlyDiveAttack {
    void** vtable;
    u8 pad_0x8[0x20];
    u64 field_0x28;
    Vector3 field_0x30;
    Vector3 field_0x3c;
    Vector3 field_0x48;
    u32 field_0x54;
    u8 pad_0x58[0x4];
    u32 field_0x5c;
    Vector3 field_0x60;
    u8 pad_0x6c[0x4];
    void** field_0x70;
    u64 field_0x78;
    u64 field_0x80;
    u64 field_0x88;
};

static inline void Construct(UnkPoisonFlyDiveAttack* self) {
    fn_710036069c(self);
    self->vtable = g_unk_7101a57f68 + 2;
    self->field_0x28 = 0;
    // Copied word by word; the third word is read after the first two are stored.
    const Vector3& zero = *reinterpret_cast<const Vector3*>(&g_unk_7101647790);
    self->field_0x30 = zero;
    self->field_0x3c = zero;
    self->field_0x48 = zero;
    self->field_0x54 = 0;
    self->field_0x5c = 0;
    self->field_0x60 = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x70 = g_unk_7101a2aef8 + 2;
    self->field_0x78 = 0;
    self->field_0x80 = 0;
    self->field_0x88 = 0;
}

void fn_71006311e8(UnkPoisonFlyDiveAttack* self) {
    Construct(self);
}

void fn_71006335bc(UnkPoisonFlyDiveAttack* self) {
    Construct(self);
}
