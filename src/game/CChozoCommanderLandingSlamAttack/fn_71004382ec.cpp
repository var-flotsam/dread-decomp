// Copy constructor of a layered class with a refcounted pointer at +0x78.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAirAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderLandingSlamAttack.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderLandingSlamAttack.h"
#include "types.h"


void fn_71004382ec(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderLandingSlamAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderLandingSlamAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35018[2];
    attack->chozo_commander_air_char_class = source->chozo_commander_air_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35e48[2];
    __builtin_memcpy(&attack->field_0x50,
                     &source->field_0x50, 16);
    *reinterpret_cast<void***>(&attack->field_0x60) = &g_unk_7101a22d48[2];
    attack->field_0x60.context = source->field_0x60.context;
    attack->field_0x60.callback = source->field_0x60.callback;
    attack->field_0x60.component.handle = nullptr;
    WeakHandle* n = source->field_0x60.component.handle;
    if (n) {
        ++n->ref_count;
        WeakHandle* old = attack->field_0x60.component.handle;
        if (old) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        attack->field_0x60.component.handle = n;
    }
}
