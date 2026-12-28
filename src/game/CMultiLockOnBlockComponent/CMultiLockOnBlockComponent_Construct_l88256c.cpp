// CMultiLockOnBlockComponent's unit: the constructor. Sets up the base component, the listener, the
// sub-object at +0x70, an empty array at +0xa8 and the dictionary at +0xd0 with 11 buckets.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "game/CComponent.h"
#include "game/CMultiLockOnBlockComponent.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "types.h"

struct UnkMultiLockSub_l88256c;
void fn_7100883a68(UnkMultiLockSub_l88256c* self);

struct UnkMultiLockValue_l88256c {
    u64 words[4];
};

struct UnkMultiLockComponent_l88256c {
    char* vtable;
    u8 pad_0x8[0x35];
    u8 field_0x3d;
    u8 field_0x3e;
    u8 pad_0x3f;
    u64 field_0x40;
    u32 field_0x48;
    u8 pad_0x4c[4];
    void** listener_vtable;  // 0x50
    u64 field_0x58;
    u64 field_0x60;
    u64 field_0x68;
    u8 sub[0x38];  // 0x70
    base::global::CRntVector<void*> entries;  // 0xa8
    base::global::CRntDictionary<u64, UnkMultiLockValue_l88256c> dict;  // 0xd0
};
static_assert(__builtin_offsetof(UnkMultiLockComponent_l88256c, entries) == 0xa8, "layout");
static_assert(__builtin_offsetof(UnkMultiLockComponent_l88256c, dict) == 0xd0, "layout");

void fn_710088256c(UnkMultiLockComponent_l88256c* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->field_0x3d = 0;
    self->field_0x3e = 0;
    self->field_0x40 = 0;
    self->field_0x48 = 0;
    self->vtable = g_unk_7101a7b9c8 + 0x10;
    self->field_0x58 = 0;
    self->listener_vtable = &g_unk_7101a77000[2];
    self->field_0x68 = self->field_0x60 = 0;
    fn_7100883a68(reinterpret_cast<UnkMultiLockSub_l88256c*>(self->sub));
    new (&self->entries) base::global::CRntVector<void*>(0xf);
    new (&self->dict) base::global::CRntDictionary<u64, UnkMultiLockValue_l88256c>(0xe);
    self->dict.ResizeBuckets(11);
}
