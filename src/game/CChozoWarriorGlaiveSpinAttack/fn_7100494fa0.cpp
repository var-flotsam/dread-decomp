// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoWarriorAttack.h"
#include "game/CChozoWarriorGlaiveSpinAttack.h"
#include "game/UnkChozoWarriorGlaiveSpinAttack.h"
#include "game/UnkRefObj.h"
#include "types.h"


void fn_7100494fa0(char* self, const char* other) {
    auto* attack = reinterpret_cast<UnkChozoWarriorGlaiveSpinAttack*>(self);
    auto* source = reinterpret_cast<const UnkChozoWarriorGlaiveSpinAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a3c6c8[2];
    attack->field_0x28 = source->field_0x28;
    attack->field_0x30.x = source->field_0x30.x;
    attack->field_0x30.y = source->field_0x30.y;
    attack->field_0x30.z = source->field_0x30.z;
    *reinterpret_cast<void***>(self) = &g_unk_7101a3c8b8[2];
    attack->field_0x40 = source->field_0x40;
}
