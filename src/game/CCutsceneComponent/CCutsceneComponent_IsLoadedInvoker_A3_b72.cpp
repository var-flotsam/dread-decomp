// CCutsceneComponent's unit (tools/tu_map.py): fn_71007ada28 is the reflected invoker of the component's
// "is loaded" query (src/game/CCutsceneComponent/CCutsceneComponent_IsLoaded_b53.cpp, inlined): it asks the
// cutscene manager (g_unk_7101d47330, fn_71011986e0) about the path id at +0x150 of the object the argument
// holds at +8 and returns the answer as a reflected bool.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

// As src/game/CCutsceneComponent/CCutsceneComponent_IsLoaded_b53.cpp declares them.

struct UnkCutsceneComponent_A3_b72 {
    u8 pad_0x0[0x150];
    CFilePathStrId path;  // 0x150
};

static inline bool IsLoaded_A3_b72(UnkCutsceneComponent_A3_b72* self) {
    void* manager = g_unk_7101d47330;
    CFilePathStrId path(self->path);
    return fn_71011986e0(manager, &path) != 0;
}

// A base::reflection::FunctionInvoker with no arguments.
UnkReflValue CCutsceneComponent_InvokeHasCutsceneBeenPlayed(void* data, void* object,
                                                            base::reflection::FunctionArguments* args) {
    bool value = IsLoaded_A3_b72(static_cast<UnkCutsceneComponent_A3_b72*>(static_cast<UnkReflTypedPtr*>(object)->ptr));
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}
