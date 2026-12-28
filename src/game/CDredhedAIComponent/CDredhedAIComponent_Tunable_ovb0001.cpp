// CDredhedAIComponent unit (tools/tu_map.py): one of two tuning values, picked by whether the character class's word at +0x600 is zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassBlockableWarningRadius.h"
#include "game/UnkAITunablesValue_ovb0001.h"
#include "game/UnkAITunables_ovb0001.h"
#include "types.h"

struct UnkDredhedCharClass_ovb0001 {
    u8 pad_0x0[0x600];
    s32 field_0x600;
};

struct UnkDredhedAI_ovb0001 {
    u8 pad_0x0[0x14730];
    UnkDredhedCharClass_ovb0001* charClass;  // 0x14730
};

f32 CDredhedAIComponent_GetTunableFloatForSubspecies(UnkDredhedAI_ovb0001* self) {
    return self->charClass->field_0x600 == 0 ? g_tunable_char_class_blockable_warning_radius.field_0x40.value : g_tunable_char_class_blockable_warning_radius.field_0x58;
}
