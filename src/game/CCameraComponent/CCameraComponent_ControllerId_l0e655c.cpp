// CCameraComponent (unit 2691): script binding. Reads a logic camera's name, finds the logic
// camera the game manager has for it and stores its controller's id in the reflected value `out`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkLogicCamera_l0e655c {
    u8 pad_0x0[0x18];
    CStrId sControllerID;  // 0x18
};

s32 fn_71010e655c(void*, void* stream, UnkReflValue* out) {
    char name[0x80];
    CRntFile_ReadFormat(stream, "s", name);
    UnkGameManager* manager = g_unk_7101d47310;
    UnkLogicCamera_l0e655c* logic_camera;
    {
        CStrId id(name, true);
        logic_camera = reinterpret_cast<UnkLogicCamera_l0e655c*>(fn_7100df2404(manager, id));
    }
    if (logic_camera) {
        const CStrId* value = &logic_camera->sControllerID;
        const CType* t = base::reflection::ValueType<CStrId>();
        const CType* cur = out->type;
        if (cur && out->by_reference == 0 &&
            (cur == t ? *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(t) + 0x48) != nullptr
                      : fn_710009d52c(t, cur))) {
            fn_71000a1cc8(out, t, value);
        } else {
            fn_71000a1c60(out);
            fn_71000a18d4(out, t, value, false);
        }
    }
    return 0;
}
