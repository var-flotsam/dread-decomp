// CCharClassAttackComponent (unit 1185): a reflected setter of the id at +0x60 of the object; the mask
// fn_7100414070 reads from the id's text goes to +0x68. It returns the empty value. CCharClassAIComponent's
// fn_71004166b8 is the same setter for its own fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPooledStrId.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCharClassAIComponent.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkAttackComponent_l78d904 {
    u8 pad_0x0[0x60];
    base::UnkPooledStrId<g_string_pool> field_0x60;  // 0x60
    u32 field_0x68;  // 0x68
};

struct UnkAttackObject_l78d904 {
    u8 pad_0x0[0x8];
    UnkAttackComponent_l78d904* field_0x8;  // 0x8
};

UnkReflValue fn_710078d904(void*, UnkAttackObject_l78d904* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    UnkAttackComponent_l78d904* target = obj->field_0x8;
    const base::UnkPooledStrId<g_string_pool>* value =
        arg->type ? base::reflection::refl_ArgValue<base::UnkPooledStrId<g_string_pool>>(arg) : nullptr;
    target->field_0x60 = *value;
    // The id's text, counting the read.
    ++value->data->reads;
    const char* text = value->data->string.data ? value->data->string.data : g_empty_text;
    target->field_0x68 = fn_7100414070(text);
    return base::reflection::refl_EmptyValue();
}
