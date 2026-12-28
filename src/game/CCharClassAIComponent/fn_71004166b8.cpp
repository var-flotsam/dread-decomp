// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/CCharClassAIComponent.h"
#include "base/UnkPooledStrId.h"
#include "base/reflection/UnkReflValue.h"

using base::reflection::UnkReflValue;

struct UnkComponent_71004166b8 {
    u8 pad_0x0[0x440];
    base::UnkPooledStrId<g_string_pool> field_0x440;  // 0x440
    u8 pad_0x448[0x8];
    u32 field_0x450;  // 0x450
};

struct UnkObject_71004166b8 {
    u8 pad_0x0[0x8];
    UnkComponent_71004166b8* field_0x8;  // 0x8
};

// A reflected setter of the id at +0x440 of the object; the value fn_7100414070 reads from the id's text
// goes to +0x450. It returns the empty value.
UnkReflValue fn_71004166b8(void*, UnkObject_71004166b8* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    UnkComponent_71004166b8* target = obj->field_0x8;
    const base::UnkPooledStrId<g_string_pool>* value =
        arg->type ? base::reflection::refl_ArgValue<base::UnkPooledStrId<g_string_pool>>(arg) : nullptr;
    target->field_0x440 = *value;
    // The id's text, counting the read.
    ++value->data->reads;
    const char* text = value->data->string.data ? value->data->string.data : g_empty_text;
    target->field_0x450 = fn_7100414070(text);
    return base::reflection::refl_EmptyValue();
}
