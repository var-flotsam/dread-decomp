// Copy constructor of a layered class with a refcounted pointer at +0x50.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CBigFistAttack.h"
#include "game/UnkRecord_3e16b4.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

void fn_71003e14c0(char* self, const char* other) {
    auto* attack = reinterpret_cast<UnkRecord_3e16b4*>(self);
    auto* source = reinterpret_cast<const UnkRecord_3e16b4*>(other);
    auto* listener = &attack->field_0x38;
    auto* source_listener = &source->field_0x38;
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a2fa38[2];
    __builtin_memcpy(self + 0x28, other + 0x28, 16);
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
    attack->field_0x58 = source->field_0x58;
}
