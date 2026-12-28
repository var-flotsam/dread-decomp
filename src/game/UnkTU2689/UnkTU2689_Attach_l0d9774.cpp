// UnkTU2689 (player movement unit): takes the collision object of a contact, keeps a weak reference to
// the user object found for it and lets that user handle the contact.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CElevatorUsableComponent.h"
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCollisionObj_l0d9774 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkSmartObjectActor* field_0x30;
};

struct UnkHolderArg_l0d9774 {
    u8 pad_0x0[0x10];
    UnkCollisionObj_l0d9774* field_0x10;
};

struct UnkUser_l0d9774;
struct UnkUserVtable_l0d9774 {
    void* pad_0x0[0x2e];
    bool (*vf_0x170)(UnkUser_l0d9774* self, UnkHolderArg_l0d9774* arg, bool flag);
};

struct UnkUser_l0d9774 {
    UnkUserVtable_l0d9774* vtable;
    u8 pad_0x8[0x28];
    UnkWeakTarget* field_0x30;
};

struct UnkRefHolder_l0d9774 {
    u8 pad_0x0[0x7e8];
    WeakHandle* handle;
};

bool fn_71010d9774(UnkRefHolder_l0d9774* self, UnkHolderArg_l0d9774* arg, bool flag) {
    UnkUser_l0d9774* user = nullptr;
    if (arg) {
        UnkCollisionObj_l0d9774* collision = arg->field_0x10;
        if (collision && fn_710009d50c(collision->refl_GetDynamicClass(), fn_710085fc44()))
            user = reinterpret_cast<UnkUser_l0d9774*>(fn_7100a81ed0(collision->field_0x30));
    }
    if (!user) {
        ResetRef(&self->handle);
    } else {
        if (user->field_0x30)
            AssignRef(&self->handle, fn_7100d78378(user->field_0x30));
        else
            ResetRef(&self->handle);
        if (user->vtable->vf_0x170(user, arg, flag))
            return true;
    }
    return false;
}
