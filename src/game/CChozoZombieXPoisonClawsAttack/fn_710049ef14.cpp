// Copy constructor of a layered class with a refcounted pointer at +0x50.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CChozoZombieXPoisonClawsAttack.h"
#include "game/UnkRecord_49f0c8.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"
#include "types.h"

void fn_710049ef14(char* self, const char* other) {
    auto* attack = reinterpret_cast<CAttack*>(self);
    auto* source = reinterpret_cast<const CAttack*>(other);
    auto* copy = reinterpret_cast<UnkRecord_49f0c8*>(self);
    auto* original = reinterpret_cast<const UnkRecord_49f0c8*>(other);
    auto* listener = &copy->field_0x38;
    auto* source_listener = &original->field_0x38;
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *attack = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a3d4d0[2];
    __builtin_memcpy(self + 0x28, other + 0x28, 12);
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
    __builtin_memcpy(self + 0x58, other + 0x58, 12);
}
