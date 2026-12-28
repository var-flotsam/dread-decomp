// CAlternativeActionPlayerComponent: its constructor (fn_7100712448). The component base constructor
// fn_71010c4148, the vtable, 0.5 at +0x40, an empty array from +0x48 (step 10, flags 5, allocator),
// a listener at +0x70 (vtable g_unk_7101a22d48) with two callbacks bound to the component (+0x78:
// fn_7100712538, +0x98: fn_71007124d8), then the post-construction virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAlternativeActionPlayerComponent.h"
#include "game/CComponent.h"
#include "game/UnkAlternativeActionPlayer.h"

struct UnkStateObject;

struct UnkActionPlayerFields {
    u8 pad_0x0[0x40];
    f32 field_0x40;
    void* field_0x48;
    void* ids;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;
    void** field_0x70;
    UnkAlternativeActionPlayer* field_0x78;
    void (*field_0x80)(UnkAlternativeActionPlayer*);
    u64 field_0x88;
    u64 field_0x90;
    UnkAlternativeActionPlayer* field_0x98;
    void (*field_0xa0)(UnkAlternativeActionPlayer*);
};
static_assert(__builtin_offsetof(UnkActionPlayerFields, field_0xa0) == 0xa0, "layout");

void fn_7100712448(UnkAlternativeActionPlayer* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a6c0b8 + 2;
    UnkActionPlayerFields* fields = reinterpret_cast<UnkActionPlayerFields*>(self);
    fields->field_0x40 = 0.5f;
    fields->field_0x48 = nullptr;
    fields->ids = nullptr;
    fields->capacity = 0;
    fields->count = 0;
    fields->step = 10;
    fields->flags = 5;
    fields->allocator = GetDefaultAllocator();
    fields->field_0x70 = g_unk_7101a22d48 + 2;
    fields->field_0x98 = self;
    fields->field_0xa0 = reinterpret_cast<void (*)(UnkAlternativeActionPlayer*)>(&CAlternativeActionPlayerComponent_CopyEntryFirstPairsToSecondPairs);
    fields->field_0x88 = 0;
    fields->field_0x90 = 0;
    fields->field_0x78 = self;
    fields->field_0x80 = reinterpret_cast<void (*)(UnkAlternativeActionPlayer *)>(&CAlternativeActionPlayerComponent_ClearEntriesOnMessage);
    reinterpret_cast<void (*)(UnkAlternativeActionPlayer*)>(self->vtable[3])(self);
}
