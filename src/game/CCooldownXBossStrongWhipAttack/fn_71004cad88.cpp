// Copy constructor of a three-level class whose last level also holds a refcounted pointer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/CCooldownXBossStrongWhipAttack.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"
#include "types.h"

void fn_71004cad88(char* self, const char* other) {
    auto* attack = reinterpret_cast<CAttack*>(self);
    auto* source = reinterpret_cast<const CAttack*>(other);
    auto* listener = reinterpret_cast<AnimationListener*>(self + 0x78);
    auto* source_listener = reinterpret_cast<const AnimationListener*>(other + 0x78);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 0x20);
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e3a8[2];
    *reinterpret_cast<u64*>(self + 0x28) = *reinterpret_cast<const u64*>(other + 0x28);
    for (u32 off = 0x30; off <= 0x54; off += 4)
        *reinterpret_cast<u32*>(self + off) = *reinterpret_cast<const u32*>(other + off);
    __builtin_memcpy(self + 0x58, other + 0x58, 9);
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e9c0[2];
    __builtin_memcpy(self + 0x68, other + 0x68, 12);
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
