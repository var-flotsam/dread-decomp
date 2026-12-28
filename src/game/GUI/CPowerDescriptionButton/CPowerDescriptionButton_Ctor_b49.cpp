// GUI::CPowerDescriptionButton's unit (tools/tu_map.py unit 1710, named by reflection): the
// constructor, on GUI::CButton's (fn_71011bf0ec): the vtable, two empty strings (+0x2a8, +0x2d8; the
// string's default constructor fn_710007e6c4), two empty string ids and three cleared words.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CPowerDescriptionButton.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CStrId;

struct UnkGuiButton;

// An empty id: the string id constructor for "" (the length folded) inlined.
static inline void InitEmptyId(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

struct UnkPowerDescriptionButton {
    char* vtable;
    u8 base_0x8[0x2a0];
    u8 sPowerName[0x30];  // strings (base::global::CRntString's layout)
    u8 sPowerDescription[0x30];
    CStrId field_0x308;
    CStrId sPowerImage;
    u64 field_0x318;
    u64 field_0x320;
    u64 field_0x328;
};
static_assert(__builtin_offsetof(UnkPowerDescriptionButton, field_0x328) == 0x328, "layout");

void fn_7100b626f0(UnkPowerDescriptionButton* self) {
    fn_71011bf0ec(reinterpret_cast<UnkGuiButton*>(self));
    self->vtable = g_unk_7101a9dcb0 + 0x10;
    fn_710007e6c4(self->sPowerName);
    fn_710007e6c4(self->sPowerDescription);
    InitEmptyId(&self->field_0x308);
    InitEmptyId(&self->sPowerImage);
    self->field_0x318 = 0;
    self->field_0x320 = 0;
    self->field_0x328 = 0;
}
