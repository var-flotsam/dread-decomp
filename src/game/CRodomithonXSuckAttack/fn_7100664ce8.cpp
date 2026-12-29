// Copies of fn_71003be300 (src/game/CAutomperAutomaticIrradiationAttack/fn_71003be300.cpp) in the
// CRodomithonXSuckAttack unit: the copy constructor of a layered class whose derived part has 20
// bytes (fn_7100664ce8 and an identical fn_7100664d2c), with this unit's vtable for that part.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRodomithonXSuckAttack.h"
#include "types.h"

extern void* g_unk_7101a5cfc0[];  // the derived part's vtable

static inline void CopyConstruct(char* self, const char* other) {
    auto* dst = reinterpret_cast<UnkRodomithonXSuckAttack*>(self);
    auto* src = reinterpret_cast<const UnkRodomithonXSuckAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*dst) = *src;
    *reinterpret_cast<void***>(self) = &g_unk_7101a5cfc0[2];
    dst->field_0x28 = src->field_0x28;
}

void fn_7100664ce8(char* self, const char* other) { CopyConstruct(self, other); }

void fn_7100664d2c(char* self, const char* other) { CopyConstruct(self, other); }
