// Copy constructor of a layered class with a refcounted pointer at +0xa0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAirAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderBeamBurstAttack.h"
#include "game/UnkRecord_42a63c.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderBeamBurstAttack.h"
#include "types.h"

void fn_710042a4b4(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderBeamBurstAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderBeamBurstAttack*>(other);
    auto* copy = reinterpret_cast<UnkRecord_42a63c*>(self);
    auto* original = reinterpret_cast<const UnkRecord_42a63c*>(other);
    auto* listener = &copy->field_0x88;
    auto* source_listener = &original->field_0x88;
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35018[2];
    attack->chozo_commander_air_char_class = source->chozo_commander_air_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35498[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 52);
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
    *reinterpret_cast<u64*>(self + 0xa8) = *reinterpret_cast<const u64*>(other + 0xa8);
}
