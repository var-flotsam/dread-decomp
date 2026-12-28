// CCharClassWaterPoolComponent (the name from reflection): the in-place constructor its reflection descriptor
// points to (fn_0x28). The object is value-initialised (cleared), then the char class base constructor
// (fn_71008fd5b0) runs; it sets the vtable, an empty file-path id at +0x80 and cleared fields after it, then makes
// the post-construction virtual call (slot 3). Defined under the `void()` symbol
// src/reflection/CCharClassWaterPoolComponent.cpp declares.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "types.h"

struct UnkCharClassBase_A5_b71;
void fn_71008fd5b0(UnkCharClassBase_A5_b71* self);
extern void* g_unk_7101a811a8[];

struct UnkCharClassLiquidPool_A5_b71 {
    void** vtable;
    u8 pad_0x8[0x78];

    UnkCharClassLiquidPool_A5_b71() {
        fn_71008fd5b0(reinterpret_cast<UnkCharClassBase_A5_b71*>(this));
        vtable = &g_unk_7101a811a8[2];
    }
};

struct UnkCharClassWaterPoolCtor_A5_b71 : UnkCharClassLiquidPool_A5_b71 {
    base::global::CFilePathStrId path;  // 0x80
    f32 fDamagePerTime = 0.0f;
    f32 fInBetweenDamageTime = 0.0f;
    f32 fInitTimeDamageIncrease = 0.0f;
    f32 fDamageIncreaseAmount = 0.0f;
    f32 fMaxDamage = 0.0f;
};
static_assert(sizeof(UnkCharClassWaterPoolCtor_A5_b71) == 0xa0, "layout");

void fn_710090bba4_A5_b71(UnkCharClassWaterPoolCtor_A5_b71* self) asm("_Z13fn_710090bba4v");
void fn_710090bba4_A5_b71(UnkCharClassWaterPoolCtor_A5_b71* self) {
    new (self) UnkCharClassWaterPoolCtor_A5_b71();
    reinterpret_cast<void (*)(UnkCharClassWaterPoolCtor_A5_b71*)>(self->vtable[3])(self);
}
