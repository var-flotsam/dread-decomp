// Per-frame update that records the current area name: unless the flag at +0x50c of the object at
// +0x14908 is set, passes the owner's actor (when it is a CCharClass) to fn_7100df5cec, then, when
// the owner's object at +0x1b8 has a usable child at +0x48 (running fn_710115fe20 to make one),
// stores fn_710112bf20's string id in the manager's name member at +0x2230.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CLifeComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2704.h"
#include "reflected/CCharClass.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;

struct UnkActor_3ad8e4 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkActor_3ad8e4*)>(vtable[0])(this); }
};

struct UnkFlagObject {
    u8 pad_0x0[0x50c];
    u8 field_0x50c;
};

struct UnkChild_3ad8e4 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

// A view of UnkLifeHolder (include/game/UnkLifeHolder.h): its weak handle at +0x48, whose +0x10 is the object.
struct UnkLifeHolderView_3ad8e4 {
    u8 pad_0x0[0x48];
    UnkChild_3ad8e4* field_0x48;
};

struct UnkOwner_71003ad8e4 {
    u8 pad_0x0[0x28];
    UnkActor_3ad8e4* field_0x28;
    u8 pad_0x30[0x188];
    UnkLifeHolderView_3ad8e4* field_0x1b8;
};

struct UnkSelf_71003ad8e4 {
    u8 pad_0x0[0x30];
    UnkOwner_71003ad8e4* field_0x30;
    u8 pad_0x38[0x148d0];
    UnkFlagObject* field_0x14908;
};

void fn_71003ad8e4(UnkSelf_71003ad8e4* self) {
    if (self->field_0x14908->field_0x50c)
        return;
    UnkActor_3ad8e4* actor = self->field_0x30->field_0x28;
    if (actor && fn_710009d50c(actor->vf_0x0(), fn_71011abbd4())) {
        UnkGameManager* manager = g_unk_7101d47310;
        UnkActor_3ad8e4* object = self->field_0x30->field_0x28;
        CCharClass* cast = nullptr;
        if (object && fn_710009d50c(object->vf_0x0(), fn_71011abbd4()))
            cast = reinterpret_cast<CCharClass*>(object);
        fn_7100df5cec(manager, &cast->name);
    }
    UnkLifeHolderView_3ad8e4* holder =self->field_0x30->field_0x1b8;
    if (!holder)
        return;
    if (!holder->field_0x48 || !holder->field_0x48->field_0x10) {
        fn_710115fe20(reinterpret_cast<UnkLifeHolder*>(holder));
        if (!holder->field_0x48 || !holder->field_0x48->field_0x10)
            return;
    }
    UnkGameManager* manager = g_unk_7101d47310;
    manager->field_0x2230 = *CSpawnPointComponent_GetField0x60TargetId(holder->field_0x48->field_0x10);
}
