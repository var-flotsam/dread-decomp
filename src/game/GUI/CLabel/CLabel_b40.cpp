// GUI::CLabel unit (tools/tu_map.py, the name from reflection): reflected setters of the text
// (from the argument through fn_7100066c00, null when it has no type) and of the string id
// at +0x260 of the label at 8; when it changes, it clears the word at +0x298 and runs the virtual at
// 0x88. Returns the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGuiLabel.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkLabel_b40a3 {
    void** vtable;
    u8 pad_0x8[0x258];
    CStrId text;  // 0x260
    u8 pad_0x268[0x30];
    u64 field_0x298;
};

UnkReflValue fn_71011efb58(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    auto* target = static_cast<UnkLabel_b40a3*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    const CStrId& value = *base::reflection::refl_ArgValue<CStrId>(arg);
    if (value.data != target->text.data) {
        target->text = value;
        target->field_0x298 = 0;
        reinterpret_cast<void (*)(UnkLabel_b40a3*)>(target->vtable[0x88 / 8])(target);
    }
    return base::reflection::refl_EmptyValue();
}

void fn_7100066c00(void* self, const void* source);

static inline void* ArgPtr_b40a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71011efde0(void*, char* obj, UnkReflValue* const* args) {
    auto* target = static_cast<UnkGuiDisplayObject*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    UnkGuiText text;
    fn_7100066c00(&text, ArgPtr_b40a3(args[0]));
    fn_71011ec468(static_cast<UnkGuiLabel*>(target), text, false);
    fn_7100066e44(&text);
    return base::reflection::refl_EmptyValue();
}
