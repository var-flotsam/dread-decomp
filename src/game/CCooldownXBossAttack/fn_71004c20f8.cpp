// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkCooldownXBossAttackData.h"
#include "game/UnkRefObj.h"
#include "types.h"

void fn_71004c20f8(char* self, const char* other) {
    auto* attack = reinterpret_cast<UnkCooldownXBossAttackData*>(self);
    auto* source = reinterpret_cast<const UnkCooldownXBossAttackData*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e3a8[2];
    attack->def = source->def;
    attack->field_0x30.center.x = source->field_0x30.center.x;
    attack->field_0x30.center.y = source->field_0x30.center.y;
    attack->field_0x30.axis_x.x = source->field_0x30.axis_x.x;
    attack->field_0x30.axis_x.y = source->field_0x30.axis_x.y;
    attack->field_0x30.axis_y.x = source->field_0x30.axis_y.x;
    attack->field_0x30.axis_y.y = source->field_0x30.axis_y.y;
    attack->field_0x30.size.x = source->field_0x30.size.x;
    attack->field_0x30.size.y = source->field_0x30.size.y;
    attack->field_0x30.offset = source->field_0x30.offset;
    attack->field_0x30.angle = source->field_0x30.angle;
    __builtin_memcpy(self + 0x58, other + 0x58, 9);
}
