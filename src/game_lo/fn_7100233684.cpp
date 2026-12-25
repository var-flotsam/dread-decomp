// Looks up the component registered under the id "MODELUPDATER" and returns it when it is a
// CModelUpdaterComponent, else null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneCalls.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ComponentKinds.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkTag_7100233684;

struct UnkStruct_7100233684 {
    u8 unk_0x0[0xa0];
    base::UnkKeyedArray<UnkTag_7100233684, StringPoolEntry*, ReflectedObject*> components;
};

ReflectedObject* fn_7100233684(UnkStruct_7100233684* self) {
    ReflectedObject** p = self->components.Find(Kind_MODELUPDATER().data);
    if (p == self->components.End())
        return nullptr;
    ReflectedObject* c = *p;
    if (!c)
        return nullptr;
    return fn_710009d50c(c->refl_GetDynamicClass(), fn_710116f89c()) ? c : nullptr;
}
