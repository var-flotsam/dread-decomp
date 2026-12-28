// GUI::CSpriteGrid unit (tools/tu_map.py, the name from reflection): a reflected getter that returns
// the string id fn_71011fd7a0 makes for the grid at 8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

CStrId fn_71011fd7a0(char* self);

UnkReflValue CSpriteGrid_InvokeGetter_CellDefaultSpriteSheetItem(void*, char* obj) {
    CStrId value = fn_71011fd7a0(static_cast<char*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr));
    const base::reflection::CType* type = base::reflection::ValueType<CStrId>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}
