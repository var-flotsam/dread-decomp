// Copy constructor of a layered class with a refcounted pointer at +0x80.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAirAttack.h"
#include "game/CChozoCommanderAirChargeAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderAirChargeAttack.h"
#include "types.h"

void fn_71004260c0(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderAirChargeAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderAirChargeAttack*>(other);
    auto* listener = reinterpret_cast<AnimationListener*>(self + 0x68);
    auto* source_listener = reinterpret_cast<const AnimationListener*>(other + 0x68);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35018[2];
    attack->chozo_commander_air_char_class = source->chozo_commander_air_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35130[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 12);
    __builtin_memcpy(self + 0x5c, other + 0x5c, 4);
    __builtin_memcpy(self + 0x60, other + 0x60, 4);
    __builtin_memcpy(self + 0x64, other + 0x64, 4);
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
