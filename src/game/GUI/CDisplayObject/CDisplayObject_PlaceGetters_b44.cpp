// GUI::CDisplayObject unit (tools/tu_map.py, the name from reflection): the eight reflected getters
// matching the setters in CDisplayObject_PlaceSetters.cpp: each returns the x or y coordinate of the
// object's placement when it is measured by the given mode (0 to 3), NaN otherwise, as a float value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

// The placement: the two modes and the position.
struct UnkGuiPlacement_b44a3_b44 {
    u8 pad_0x0[0x78];
    u32 mode[2];
    f32 pos[2];
};

template <u32 Axis, u32 Mode>
static inline UnkReflValue GetPlace_b44a3(char* obj) {
    auto* p = static_cast<UnkGuiPlacement_b44a3_b44*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    f32 value = p->mode[Axis] == Mode ? p->pos[Axis] : __builtin_nanf("");
    const base::reflection::CType* type = base::reflection::ValueType<f32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}

UnkReflValue CDisplayObject_InvokeGetter_X(void*, char* obj) { return GetPlace_b44a3<0, 0>(obj); }
UnkReflValue CDisplayObject_InvokeGetter_CenterX(void*, char* obj) { return GetPlace_b44a3<0, 1>(obj); }
UnkReflValue CDisplayObject_InvokeGetter_LeftX(void*, char* obj) { return GetPlace_b44a3<0, 2>(obj); }
UnkReflValue CDisplayObject_InvokeGetter_RightX(void*, char* obj) { return GetPlace_b44a3<0, 3>(obj); }
UnkReflValue CDisplayObject_InvokeGetter_Y(void*, char* obj) { return GetPlace_b44a3<1, 0>(obj); }
UnkReflValue CDisplayObject_InvokeGetter_CenterY(void*, char* obj) { return GetPlace_b44a3<1, 1>(obj); }
UnkReflValue CDisplayObject_InvokeGetter_TopY(void*, char* obj) { return GetPlace_b44a3<1, 2>(obj); }
UnkReflValue CDisplayObject_InvokeGetter_BottomY(void*, char* obj) { return GetPlace_b44a3<1, 3>(obj); }
