// GUI::CLabel unit (tools/tu_map.py, the name from reflection): two reflected getters that return
// the names of the label's two layout values (+0x2b4 and +0x328, game/UnkGuiLabel.h) as reflected
// string ids, named by fn_7100b87ac0 and fn_7100b87b10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "reflected/GUI/CLabel.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

CStrId fn_7100b87ac0(u32 value);
CStrId fn_7100b87b10(u32 value);

template <auto Field, CStrId (*Name)(u32)>
static inline UnkReflValue GetValueName_b41a3(char* obj) {
    auto* target = static_cast<GUI::CLabel*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    CStrId name = Name(static_cast<u32>(target->*Field));
    const base::reflection::CType* type = base::reflection::ValueType<CStrId>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &name, false);
    return r;
}

UnkReflValue CLabel_InvokeGetter_TextAlignment(void*, char* obj) {
    return GetValueName_b41a3<&GUI::CLabel::text_alignment, fn_7100b87ac0>(obj);
}

UnkReflValue CLabel_InvokeGetter_TextVerticalAlignment(void*, char* obj) {
    return GetValueName_b41a3<&GUI::CLabel::text_vertical_alignment, fn_7100b87b10>(obj);
}
