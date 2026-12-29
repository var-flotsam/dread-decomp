// Copy constructor of a layered class with a refcounted pointer at +0x80.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAirAttack.h"
#include "game/CChozoCommanderAirChargeAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/UnkRecord_426234.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderAirChargeAttack.h"
#include "types.h"

void fn_71004260c0(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderAirChargeAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderAirChargeAttack*>(other);
    auto* record = reinterpret_cast<UnkRecord_426234*>(self);
    auto* source_record = reinterpret_cast<const UnkRecord_426234*>(other);
    auto* listener = &record->field_0x68;
    auto* source_listener = &source_record->field_0x68;
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35018[2];
    attack->chozo_commander_air_char_class = source->chozo_commander_air_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35130[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 12);
    attack->field_0x5c = source->field_0x5c;
    *reinterpret_cast<void***>(listener) = &g_unk_7101a22d48[2];
    listener->context = source_listener->context;
    listener->callback = source_listener->callback;
    listener->component.handle = nullptr;
    WeakHandle* n = source_listener->component.handle;
    if (n) {
        ++n->ref_count;
        WeakHandle* old = listener->component.handle;
        if (old) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        listener->component.handle = n;
    }
}
