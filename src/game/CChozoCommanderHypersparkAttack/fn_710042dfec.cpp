// Copy constructor of a layered class with a refcounted pointer at +0x90.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CChozoCommanderHypersparkAttack.h"
#include "game/UnkRecord_42e158.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderHypersparkAttack.h"
#include "types.h"

void fn_710042dfec(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderHypersparkAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderHypersparkAttack*>(other);
    auto* copy = reinterpret_cast<UnkRecord_42e158*>(self);
    auto* original = reinterpret_cast<const UnkRecord_42e158*>(other);
    auto* listener = &copy->field_0x78;
    auto* source_listener = &original->field_0x78;
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a356c8[2];
    attack->chozo_commander_ground_char_class = source->chozo_commander_ground_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a358f8[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 36);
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
