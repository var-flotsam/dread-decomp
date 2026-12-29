// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoWarriorAttack.h"
#include "game/UnkChozoWarriorAttackFields.h"
#include "reflected/CAttack.h"
#include "types.h"

void fn_7100493cd8(char* self, const char* other) {
    auto* attack = reinterpret_cast<CAttack*>(self);
    auto* source = reinterpret_cast<const CAttack*>(other);
    auto* fields = reinterpret_cast<UnkChozoWarriorAttackFields*>(self);
    auto* source_fields = reinterpret_cast<const UnkChozoWarriorAttackFields*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *attack = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a3c6c8[2];
    fields->field_0x28 = source_fields->field_0x28;
    fields->field_0x30.x = source_fields->field_0x30.x;
    fields->field_0x30.y = source_fields->field_0x30.y;
    fields->field_0x30.z = source_fields->field_0x30.z;
}
