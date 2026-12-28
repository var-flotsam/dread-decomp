// CCharClassHeatableShieldEnhanceWeakSpotComponent: its constructor (fn_71007d48ac). Clears the object,
// runs the base constructor, sets the vtable and six invalid (all-ones) words.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CCharClassComponent.h"
#include "types.h"

struct UnkNode;
struct UnkStruct_71008bca30;
extern void* g_unk_7101a724b0[];

struct UnkHeatableShieldEnhanceWeakSpotComponent {
    void** vtable;
    u64 pad_0x8[10];
    u64 invalid_0x58[6];
};

void fn_71007d48ac(UnkHeatableShieldEnhanceWeakSpotComponent* self) {
    self->vtable = nullptr;
    for (u64& w : self->pad_0x8) {
        w = 0;
    }
    for (u64& w : self->invalid_0x58) {
        w = 0;
    }
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->invalid_0x58[0] = ~0ull;
    self->invalid_0x58[1] = ~0ull;
    self->invalid_0x58[2] = ~0ull;
    self->vtable = g_unk_7101a724b0 + 2;
    self->invalid_0x58[3] = ~0ull;
    self->invalid_0x58[4] = ~0ull;
    self->invalid_0x58[5] = ~0ull;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
