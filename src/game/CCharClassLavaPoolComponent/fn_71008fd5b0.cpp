// CCharClassLavaPoolComponent's unit (tools/tu_map.py unit 1393): the constructor. On the char-class
// component base (fn_71011acd10): a flag set, the vtable and four empty file paths.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "game/CCharClassComponent.h"
#include "types.h"

using base::global::CFilePathStrId;

extern void* g_unk_7101a80a98[];

// The paths' names are those of CCharClassLiquidPoolComponent (reflected/CCharClassLiquidPoolComponent.h).
struct UnkCharClassBase_A5_b71 {
    void** vtable;
    u8 pad_0x8[0x58 - 0x8];
    bool field_0x58;
    CFilePathStrId sLiquidMaterial0;  // 0x60
    CFilePathStrId sLiquidMaterial1;
    CFilePathStrId sSolidMaterial0;
    CFilePathStrId sSolidMaterial1;
};
static_assert(__builtin_offsetof(UnkCharClassBase_A5_b71, sLiquidMaterial0) == 0x60, "layout");

void fn_71008fd5b0(UnkCharClassBase_A5_b71* self) {
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->field_0x58 = true;
    self->vtable = g_unk_7101a80a98 + 2;
    new (&self->sLiquidMaterial0) CFilePathStrId();
    new (&self->sLiquidMaterial1) CFilePathStrId();
    new (&self->sSolidMaterial0) CFilePathStrId();
    new (&self->sSolidMaterial1) CFilePathStrId();
}
