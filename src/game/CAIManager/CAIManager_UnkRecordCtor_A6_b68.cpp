// CAIManager::CTunableAIManager's unit: constructor of a record with its own vtable (g_unk_7101aa9328): two
// (0, -1) pairs, cleared fields and flags, and an embedded object at +0x68 built by fn_710002f4e4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAIManager/CTunableAIManager.h"
#include "game/UnkEmmyRegistry_b55.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkAIRecord_A6_b68;

void fn_7100dac280(UnkAIRecord_A6_b68* record) {
    auto* self = reinterpret_cast<UnkEmmyRegistry_b55*>(record);
    self->field_0x20.ref = nullptr;
    self->field_0x20.serial = -1;
    self->field_0x30.ref = nullptr;
    self->field_0x30.serial = -1;
    self->field_0x8.count = 0;
    self->field_0x64 = 0;
    self->vtable = reinterpret_cast<char*>(g_unk_7101aa9328) + 0x10;
    self->field_0x40 = 0;
    self->field_0x44 = 0;
    self->field_0x45 = false;
    self->field_0x46 = false;
    self->field_0x47 = false;
    self->field_0x48 = nullptr;
    self->field_0x60 = false;
    self->field_0x50 = nullptr;
    self->field_0x58 = nullptr;
    fn_710002f4e4(self->field_0x68);
    self->field_0x118 = nullptr;
    self->field_0x120 = 0.0f;
    self->field_0x124 = false;
    self->field_0x138 = 0.0f;
    self->field_0x128 = nullptr;
    self->field_0x130 = nullptr;
}
