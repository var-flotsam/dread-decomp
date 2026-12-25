// CLandmarkComponent unit (tools/tu_map.py), and its copy in CLogicCameraComponent: the component of
// this class that the game manager's list for the class id (fn_7100de94cc) holds for `key`
// (fn_710024e2e8), when it is of the class (fn_710009d50c against the type in the unit's TU data;
// the getter runs first so the type is registered), else null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorComponent.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;

// The ids and class types in the units' TU data (the type at +0x28 of the header g_unk_717272dea0 or
// g_unk_7172735888, src/game/CCameraRailComponent/CCameraRailComponent.cpp).
extern CStrId g_unk_717272dec0 __attribute__((visibility("hidden")));  // CLandmarkComponent's id
extern CType g_unk_717272dec8 __attribute__((visibility("hidden")));   // its type
extern CStrId g_unk_71727358a8 __attribute__((visibility("hidden")));  // CLogicCameraComponent's id
extern CType g_unk_71727358b0 __attribute__((visibility("hidden")));   // its type

#define FIND_COMPONENT(FN, ID, TYPE, GETCLASS)                                                \
    ReflectedObject* FN(void* key) {                                                          \
        UnkGameManagerIdList* list =                                                          \
            fn_7100de94cc(g_unk_7101d47310, reinterpret_cast<const u64*>(&ID));               \
        ReflectedObject* obj = fn_710024e2e8(list, key);                                      \
        if (obj == nullptr)                                                                   \
            return nullptr;                                                                   \
        const CType* type = obj->refl_GetDynamicClass();                                      \
        GETCLASS();                                                                           \
        return fn_710009d50c(type, &TYPE) ? obj : nullptr;                                    \
    }

FIND_COMPONENT(CLandmarkComponent_FindById, g_unk_717272dec0, g_unk_717272dec8, fn_71008a2d70)
FIND_COMPONENT(fn_71009108f8, g_unk_71727358a8, g_unk_71727358b0, fn_7100910320)
