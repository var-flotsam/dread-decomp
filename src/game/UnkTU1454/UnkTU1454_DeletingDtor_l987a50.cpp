// Unit 1454: deleting destructor of an event-like object (the member at +0x268 of fn_710099a084's
// object): five callback slot arrays, two small records, its base, then frees it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObject_7101a86030.h"
#include "game/UnkTU1449.h"
#include "game/UnkTU1454.h"
#include "types.h"

struct UnkEvent_l987a50;

void fn_7100987a50(UnkEvent_l987a50* self_) {
    auto* self = reinterpret_cast<UnkObject_7101a86030*>(self_);
    self->vtable = g_unk_7101a86030 + 2;
    self->field_0x350.Destroy(g_unk_7101a86130);
    self->field_0x2e0.Destroy(g_unk_7101a86130);
    self->field_0x270.Destroy(g_unk_7101a861e0);
    self->field_0x200.Destroy(g_unk_7101a861e0);
    self->field_0x190.Destroy(g_unk_7101a861e0);
    self->field_0xe0.Destroy(g_unk_7101a86238);
    self->field_0x30.Destroy(g_unk_7101a86278);
    self->DestroyBase(g_unk_7101a85c80);
    __builtin_operator_delete(self);
}
