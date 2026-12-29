// CAnimationComponent unit (tools/tu_map.py, the name from reflection): a reflected function that
// passes its first two arguments (null when an argument has no type; inline, or behind a pointer for
// values over 8 bytes or kind 1) to fn_710117b1c8 on the object at 8 and returns the int 1 as a
// reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAnimationComponent.h"
#include "types.h"

using base::reflection::UnkReflValue;

bool CAnimationComponent_ScriptTestPlayingTracksForClassName(char* self, void* a, void* b);
struct UnkStruct_710117af10;
struct UnkCls_710117af10;
bool CAnimationComponent_SendActionByIdPairToMainTrack(char* self, void* a, void* b);

static inline void* ArgPtr_b40a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_710117bc98(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    char* target = static_cast<char*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    void* p0 = ArgPtr_b40a3(&a[0]);
    void* p1 = ArgPtr_b40a3(&a[1]);
    CAnimationComponent_ScriptTestPlayingTracksForClassName(target, p0, p1);
    s32 one = 1;
    const base::reflection::CType* type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &one, false);
    return r;
}

static inline UnkReflValue ReturnBool_b40a3(bool& v) {
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &v, false);
    return r;
}

// The same with a bool second argument (never null), returning fn_710117af10's bool.
UnkReflValue fn_710117c05c(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    char* target = static_cast<char*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    void* p0 = ArgPtr_b40a3(&a[0]);
    bool skip = *base::reflection::refl_ArgValue<bool>(&a[1]);
    bool v = CAnimationComponent_IsPlayingActionNameContaining(reinterpret_cast<UnkStruct_710117af10*>(target), static_cast<UnkCls_710117af10**>(p0), skip);
    return ReturnBool_b40a3(v);
}

// Two nullable arguments to fn_7101177898, returning its bool.
UnkReflValue fn_710117c194(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    char* target = static_cast<char*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    void* p0 = ArgPtr_b40a3(&a[0]);
    void* p1 = ArgPtr_b40a3(&a[1]);
    bool v = CAnimationComponent_SendActionByIdPairToMainTrack(target, p0, p1);
    return ReturnBool_b40a3(v);
}
