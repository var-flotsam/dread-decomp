// CFrozenPlatformComponent: its constructor (fn_71009d5ff8). The component base constructor
// fn_71010c4148, the vtable, a link at +0x40 (0, the component and the callback fn_71009d6098), a
// callback list at +0x58 (base vtable with an empty array of callables: step 10, flags 0xf; then the
// list's vtable and cleared fields), then the post-construction virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CComponent.h"
#include "game/CFrozenPlatformComponent.h"
#include "game/UnkTU341.h"

struct UnkStateObject;

struct UnkFrozenPlatform {
    void** vtable;
    u8 pad_0x8[0x38];
    u64 field_0x40;
    UnkFrozenPlatform* field_0x48;
    void (*field_0x50)(UnkFrozenPlatform*);
    char* field_0x58;
    u64 field_0x60;
    u64 field_0x68;
    u32 field_0x70;
    u8 field_0x74;
    u32 field_0x78;
    base::IAllocator* field_0x80;
    u32 field_0x88;
    u64 field_0x90;
};

void fn_71009d6098(UnkFrozenPlatform* self);

void fn_71009d5ff8(UnkFrozenPlatform* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a89908 + 2;
    self->field_0x40 = 0;
    self->field_0x48 = self;
    self->field_0x50 = fn_71009d6098;
    self->field_0x58 = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;
    self->field_0x60 = 0;
    self->field_0x68 = 0;
    self->field_0x70 = 10;
    self->field_0x74 = 1;
    self->field_0x78 = 0xf;
    self->field_0x80 = GetDefaultAllocator();
    self->field_0x88 = 0;
    self->field_0x58 = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
    self->field_0x90 = 0;
    reinterpret_cast<void (*)(UnkFrozenPlatform*)>(self->vtable[3])(self);
}
