// Unit 2744 (gui/scripts/guimanager.lua): builds a string, looks its key up in the registry
// (g_unk_7101d4b5a0, created on first use) and, when found, hands the key to fn_71011ba714.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkRegistry.h"
#include "base/global/CRntVector.h"
#include "base/animation/CAnimationResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CRntString.h"
#include "game/UnkPathPairTemp_b45a1.h"
#include "types.h"

struct UnkTextTemp_l1ba660 {
    u64 words[41];
    ~UnkTextTemp_l1ba660() {
        CRntString_Clear(reinterpret_cast<base::global::CRntString*>(this));
        CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(this));
    }
};
struct UnkEntry_0x30;
struct UnkStrPair_0x10;
struct UnkKeyTemp_l1ba660;
UnkTextTemp_l1ba660 fn_71011ba4fc(void* unused, const char* const* name);
void fn_71011ba714(void* self, UnkKeyTemp_l1ba660* key);

void fn_71011ba660(void* self, const char* const* name) {
    UnkTextTemp_l1ba660 text = fn_71011ba4fc(self, name);
    UnkRegistry_0x70* reg = g_unk_7101d4b5a0;
    if (!reg) {
        reg = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(reg);
        g_unk_7101d4b5a0 = reg;
    }
    bool found;
    {
        UnkPathPairTemp_b45a1 key;
        fn_710008d4c0(reinterpret_cast<UnkStrPair_0x10*>(&key), reinterpret_cast<const UnkEntry_0x30*>(&text));
        found = fn_7100087850(reg, reinterpret_cast<const UnkStrPair_0x10*>(&key));
    }
    if (found) {
        UnkPathPairTemp_b45a1 key;
        fn_710008d4c0(reinterpret_cast<UnkStrPair_0x10*>(&key), reinterpret_cast<const UnkEntry_0x30*>(&text));
        fn_71011ba714(self, reinterpret_cast<UnkKeyTemp_l1ba660*>(&key));
    }
}
