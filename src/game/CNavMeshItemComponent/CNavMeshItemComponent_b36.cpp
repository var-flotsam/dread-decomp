// Functions in the CNavMeshItemComponent unit (tools/tu_map.py).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CNavMeshItemComponent.h"
#include "types.h"
#include "game/UnkComponent.h"

using base::reflection::ReflectedObject;

struct UnkSourceDesc;
struct UnkNavMeshItemOwner {
    u8 pad_0x0[0x10];
    ReflectedObject* object;  // 0x10
    u8 pad_0x18[0x1b0 - 0x18];
    ReflectedObject* item;  // 0x1b0, the object as a CCharClassNavMeshItemComponent
};

void fn_71009bf9a8(UnkNavMeshItemOwner* self, UnkSourceDesc** desc);

// Calls the base method, caches the object at +0x10 when it is a CCharClassNavMeshItemComponent,
// then passes the global descriptor to fn_71009bf9a8.
bool fn_71009bf928(UnkNavMeshItemOwner* self, void* arg) {
    bool result = fn_71010c41bc(reinterpret_cast<UnkBaseComponent*>(self), arg);
    ReflectedObject* object = self->object;
    self->item = object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71009bb690()) ? object : nullptr;
    fn_71009bf9a8(self, &g_unk_717273ee10);
    return result;
}
