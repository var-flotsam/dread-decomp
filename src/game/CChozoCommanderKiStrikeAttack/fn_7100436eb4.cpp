// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CChozoCommanderKiStrikeAttack.h"
#include "game/CChozoCommanderKiStrikeAttackLayout.h"
#include "game/UnkRecord_437038.h"
#include "types.h"

void fn_7100436eb4(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderKiStrikeAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderKiStrikeAttack*>(other);
    auto* record = reinterpret_cast<UnkRecord_437038*>(self);
    auto* source_record = reinterpret_cast<const UnkRecord_437038*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a356c8[2];
    attack->chozo_commander_ground_char_class = source->chozo_commander_ground_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35d30[2];
    __builtin_memcpy(&attack->strike_char_class, &source->strike_char_class, 28);
    record->field_0x6c = source_record->field_0x6c;
    record->field_0x70 = source_record->field_0x70;
    record->field_0x74 = source_record->field_0x74;
    record->field_0x78 = source_record->field_0x78;
    record->field_0x7c = source_record->field_0x7c;
    record->field_0x80 = source_record->field_0x80;
    attack->active = source->active;
}
