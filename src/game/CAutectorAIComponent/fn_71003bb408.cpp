// Looks up two entries by key in the owner's collision component (the object at +0x2a0 of the
// owner when it is of that class) and, when both exist, runs fn_7100d35a98 on the second with 0 and
// on the first with 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/CAutectorAIComponent.h"
#include "game/UnkCollisionRecord.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkSelf.h"
#include "types.h"

struct UnkOwner {
    u8 pad_0x0[0x2a0];
    base::reflection::ReflectedObject* field_0x2a0;
};

struct UnkEntry;

#include "game/UnkBehaviorTree.h"
#include "game/UnkBroadphaseObject.h"

void fn_71003bb408(UnkSelf* self) {
    fn_7100369650(reinterpret_cast<char*>(self));
    base::reflection::ReflectedObject* object = self->field_0x30->field_0x2a0;
    base::reflection::ReflectedObject* component = nullptr;
    if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710085fc44()))
        component = object;
    UnkEntry* first = reinterpret_cast<UnkEntry*>(fn_7100864194(
        reinterpret_cast<UnkCollisionContainer*>(component), reinterpret_cast<const base::global::CStrId*>(&g_unk_71726bd8d0[0])));
    UnkEntry* second = reinterpret_cast<UnkEntry*>(fn_7100864194(
        reinterpret_cast<UnkCollisionContainer*>(component), reinterpret_cast<const base::global::CStrId*>(&g_unk_71726bd8d0[1])));
    if (first && second) {
        fn_7100d35a98(second, 0);
        fn_7100d35a98(first, 1);
    }
}
