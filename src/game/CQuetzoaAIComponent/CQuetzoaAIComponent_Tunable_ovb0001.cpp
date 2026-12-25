// CQuetzoaAIComponent unit (tools/tu_map.py): one of two tuning values, picked by whether the character class's word at +0x708 is zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassBlockableWarningRadius.h"
#include "game/UnkAITunablesValue_ovb0001.h"
#include "game/UnkAITunables_ovb0001.h"
#include "types.h"

struct UnkQuetzoaCharClass_ovb0001 {
    u8 pad_0x0[0x708];
    s32 field_0x708;
};

struct UnkQuetzoaAI_ovb0001 {
    u8 pad_0x0[0x14a28];
    UnkQuetzoaCharClass_ovb0001* charClass;  // 0x14a28
};

f32 CQuetzoaAIComponent_GetTunableBySubspecies(UnkQuetzoaAI_ovb0001* self) {
    return self->charClass->field_0x708 == 0 ? g_tunable_char_class_blockable_warning_radius.field_0x34 : g_tunable_char_class_blockable_warning_radius.field_0x60.value;
}
