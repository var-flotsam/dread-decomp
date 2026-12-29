// Copy constructor of a layered class with a refcounted pointer at +0x50.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CBigkranXMagmaRainAttack.h"
#include "game/UnkRecord_3eb1f0.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CBigkranXMagmaRainAttack.h"
#include "types.h"


void fn_71003eb0c0(char* self, const char* other) {
    auto* attack = reinterpret_cast<CBigkranXMagmaRainAttack*>(self);
    auto* source = reinterpret_cast<const CBigkranXMagmaRainAttack*>(other);
    auto* record = reinterpret_cast<UnkRecord_3eb1f0*>(self);
    auto* source_record = reinterpret_cast<const UnkRecord_3eb1f0*>(other);
    auto* listener = &record->field_0x38;
    auto* source_listener = &source_record->field_0x38;
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a31160[2];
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
    *reinterpret_cast<u64*>(self + 0x58) = *reinterpret_cast<const u64*>(other + 0x58);
}
