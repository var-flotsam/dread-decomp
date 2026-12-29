// CEnvironmentData::SFogTransition unit (tools/tu_map.py, the name from reflection): a reflected getter that returns a copy of the
// CFilePathStrId at +0x8 of the object at 8 as a reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "reflected/CEnvironmentData/SFogTransition.h"
#include "types.h"

using base::reflection::UnkReflValue;

UnkReflValue fn_7100f6f874(void*, char* obj) {
    auto* target =
        static_cast<CEnvironmentData::SFogTransition*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    base::global::CFilePathStrId value =
        reinterpret_cast<base::global::CFilePathStrId&>(target->sPreset);
    const base::reflection::CType* type = base::reflection::ValueType<base::global::CFilePathStrId>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}
