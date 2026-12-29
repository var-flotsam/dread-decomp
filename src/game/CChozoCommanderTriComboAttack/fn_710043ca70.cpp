// Copy constructor of a layered class with a refcounted pointer at +0x78.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CChozoCommanderTriComboAttack.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderTriComboAttack.h"
#include "types.h"

void fn_710043ca70(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderTriComboAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderTriComboAttack*>(other);
    auto* listener = reinterpret_cast<AnimationListener*>(self + 0x60);
    auto* source_listener = reinterpret_cast<const AnimationListener*>(other + 0x60);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a356c8[2];
    __builtin_memcpy(&attack->chozo_commander_ground_char_class, &source->chozo_commander_ground_char_class, 8);
    *reinterpret_cast<void***>(self) = &g_unk_7101a36190[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 16);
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
