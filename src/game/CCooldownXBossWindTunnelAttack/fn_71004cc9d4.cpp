// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/CCooldownXBossWindTunnelAttack.h"
#include "game/UnkRecord_71004ccb78.h"
#include "game/UnkRefObj.h"
#include "reflected/CAttack.h"
#include "types.h"

void fn_71004cc9d4(char* self, const char* other) {
    auto* attack = reinterpret_cast<CAttack*>(self);
    auto* source = reinterpret_cast<const CAttack*>(other);
    auto* record = reinterpret_cast<UnkRecord_71004ccb78*>(self);
    auto* source_record = reinterpret_cast<const UnkRecord_71004ccb78*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *attack = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e3a8[2];
    record->def = source_record->def;
    record->field_0x30.center.x = source_record->field_0x30.center.x;
    record->field_0x30.center.y = source_record->field_0x30.center.y;
    record->field_0x30.axis_x.x = source_record->field_0x30.axis_x.x;
    record->field_0x30.axis_x.y = source_record->field_0x30.axis_x.y;
    record->field_0x30.axis_y.x = source_record->field_0x30.axis_y.x;
    record->field_0x30.axis_y.y = source_record->field_0x30.axis_y.y;
    record->field_0x30.size.x = source_record->field_0x30.size.x;
    record->field_0x30.size.y = source_record->field_0x30.size.y;
    record->field_0x30.offset = source_record->field_0x30.offset;
    record->field_0x30.angle = source_record->field_0x30.angle;
    __builtin_memcpy(self + 0x58, other + 0x58, 9);
    *reinterpret_cast<void***>(self) = &g_unk_7101a3eae0[2];
    __builtin_memcpy(self + 0x68, other + 0x68, 44);
}
