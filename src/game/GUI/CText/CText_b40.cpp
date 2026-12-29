// GUI::CText unit (tools/tu_map.py, the name from reflection): a reflected setter of the text's font
// (a string id argument, null when it has no type): when fn_7100b879a0 knows the name, its text is
// copied to +0x1c0 and the index stored at +0x1b8, and the object is marked dirty (+0x184, virtual at
// 0xa0) once. Each read of the name bumps its use count. Returns the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkStrIdText_b40a3.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

s32 fn_7100b879a0(const CRntString* name);

struct UnkText_b40a3 {
    void** vtable;
    u8 pad_0x8[0x17c];
    bool dirty;  // 0x184
    u8 pad_0x185[0x33];
    s32 font;  // 0x1b8
    u8 pad_0x1bc[4];
    CRntString font_name;  // 0x1c0
};

static inline void* ArgPtr_b40a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

static inline UnkStrIdText_b40a3* Text_b40a3(const CStrId* id) {
    ++reinterpret_cast<UnkStrIdText_b40a3*>(id->data)->field_0x44;
    return reinterpret_cast<UnkStrIdText_b40a3*>(id->data);
}

// The argument's value, null when the argument has no type.
template <class T>
static inline const T* ArgValueOrNull_b40a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    return base::reflection::refl_ArgValue<T>(arg);
}

UnkReflValue fn_7100b873b0(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    auto* target = static_cast<UnkText_b40a3*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    const CStrId* id = ArgValueOrNull_b40a3<CStrId>(a);
    s32 font = fn_7100b879a0(&Text_b40a3(id)->str);
    if (font != 0x7fffffff) {
        CRntString_Assign(&target->font_name, &Text_b40a3(id)->str);
        target->font = font;
        if (!target->dirty) {
            target->dirty = true;
            reinterpret_cast<void (*)(UnkText_b40a3*)>(target->vtable[0xa0 / 8])(target);
        }
    }
    return base::reflection::refl_EmptyValue();
}
