// Constructor of a query-system parameter named "IN_MELEE_PATH": runs the base constructor, sets the vtable
// and names the parameter with the string id built from its tag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCharClassScorpiusPoisonousGasAttack.h"
#include "game/UnkQueryParam.h"
#include "game/querysystem/CFilter.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a39568[];

template <class Base, void (*BaseCtor)(Base*), void** Vtable, class Self>
static inline void Construct(Self* self, const char* name) {
    BaseCtor(reinterpret_cast<Base*>(self));
    self->vtable = &Vtable[2];
    self->field_0x8.ReleaseAndTake(CStrId(name, true));
}

void fn_710047785c(UnkQueryParam* self) { Construct<UnkQueryParam, CFilter_Construct, g_unk_7101a39568>(self, "IN_MELEE_PATH"); }

// Two constructors of an object named "PoisonousGas" in another unit, above their own base
// (fn_7100681a6c), with the name at 0xc8.
struct UnkNamed_71006807f8 {
    void** vtable;
    u8 pad_0x8[0xc0];
    CStrId field_0x8;  // at 0xc8
};

extern void* g_unk_7101a600a0[];

void fn_71006807f8(UnkNamed_71006807f8* self) { Construct<void, fn_7100681a6c, g_unk_7101a600a0>(self, "PoisonousGas"); }
void fn_710068097c(UnkNamed_71006807f8* self) { Construct<void, fn_7100681a6c, g_unk_7101a600a0>(self, "PoisonousGas"); }
