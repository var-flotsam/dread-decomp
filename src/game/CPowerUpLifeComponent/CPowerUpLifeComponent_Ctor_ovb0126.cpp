// CPowerUpLifeComponent's unit (tools/tu_map.py): the constructor (fn_71008e4b24). The base constructor
// fn_71008e04e8, the vtable, the callback list at +0x388 (an empty array of callables with step 10 and flags
// 0xf from the default allocator, under the list's two vtables, as fn_7100892528 builds its entries), a
// cleared handle at +0x3c8, a string id built from "" (fn_71000003d4) at +0x3d0 and an empty string id at
// +0x3d8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CItemLifeComponent.h"
#include "game/CPowerUpLifeComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkLifeComponent_A5_b71;

struct UnkPowerUpLifeListBase_ovb0126_8e4b24 {
    char* vtable;
    OwnedErasedValueVector callables;
    u32 field_0x30;

    UnkPowerUpLifeListBase_ovb0126_8e4b24() : vtable(reinterpret_cast<char*>(g_unk_7101a20998) + 0x10), field_0x30(0) {}
};

struct UnkPowerUpLifeList_ovb0126_8e4b24 : UnkPowerUpLifeListBase_ovb0126_8e4b24 {
    void* owner;

    UnkPowerUpLifeList_ovb0126_8e4b24() {
        vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
        owner = nullptr;
    }
};

struct UnkPowerUpLife_ovb0126_8e4b24 {
    char* vtable;
    u8 pad_0x8[0x380];
    UnkPowerUpLifeList_ovb0126_8e4b24 list;  // 0x388
    void* handle;                     // 0x3c8
    base::global::CStrId name;        // 0x3d0
    UnkEmptyStrId id;  // 0x3d8
};
static_assert(__builtin_offsetof(UnkPowerUpLife_ovb0126_8e4b24, id) == 0x3d8, "layout");

void fn_71008e4b24(UnkPowerUpLife_ovb0126_8e4b24* self) {
    fn_71008e04e8(reinterpret_cast<UnkLifeComponent_A5_b71*>(self));
    self->vtable = g_unk_7101a7f4c0 + 0x10;
    new (&self->list) UnkPowerUpLifeList_ovb0126_8e4b24;
    self->handle = nullptr;
    new (&self->name) base::global::CStrId(g_empty_text, true);
    new (&self->id) UnkEmptyStrId;
}
