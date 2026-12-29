// CCharClassLavaPoolComponent unit (tools/tu_map.py, the name from reflection): after the base step
// (fn_7100901144), clears the word at +0xbc0, copies the five values the class gave (+0xc90, see
// CCharClassLavaPoolComponent_Init_b50.cpp) to +0xbc4, and resets the damage request at +0xac0
// (fn_71008c1538) with 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCharClassDamageTrigger_b0119.h"
#include "game/UnkLavaPoolComponent_71008fbb64.h"
#include "game/UnkTU1370.h"
#include "types.h"

struct UnkRequest;
void fn_7100901144(char* self);

void CLavaPoolComponent_ResetDamage(char* self) {
    fn_7100901144(self);
    auto* pool = reinterpret_cast<UnkLavaPoolComponent_71008fbb64*>(self);
    pool->field_0xbc0 = 0;
    pool->field_0xbc4[0] = pool->field_0xc90[0];
    pool->field_0xbc4[1] = pool->field_0xc90[1];
    pool->field_0xbc4[2] = pool->field_0xc90[2];
    pool->field_0xbc4[3] = pool->field_0xc90[3];
    pool->field_0xbc4[4] = pool->field_0xc90[4];
    fn_71008c1538(reinterpret_cast<UnkRequest*>(&reinterpret_cast<UnkCharClassDamageTrigger_b0119*>(self)->request), 0.0f);
}
