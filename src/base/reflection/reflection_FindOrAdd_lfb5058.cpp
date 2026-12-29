// base::reflection unit (tools/tu_map.py unit 2613): fn_7100fb5058: finds the owned object of the array at
// +0x10 whose id (+0x10) is the given one, else builds a 0xd0-byte one, initialises it and appends it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkClone.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "types.h"

using base::global::CStrId;

struct UnkClone_fn_7100fa916c;
using UnkOwner_lfb5058 = UnkCloneOwner<UnkClone_fn_7100fa916c>;

// The element accessor is the shared out-of-line copy (src/clones/, fn_7100fa916c).
extern template UnkOwner_lfb5058& base::global::CRntVector<UnkOwner_lfb5058>::GrowAt(u32);

struct UnkObject_lfa45a4;

struct UnkNamedObject_lfb5058 {
    void** vtable;
    u8 pad_0x8[0x8];
    CStrId id;  // 0x10
};

struct UnkObjectSet_lfb5058 {
    u8 pad_0x0[0x8];
    CStrId id;  // 0x8
    base::global::CRntVector<UnkOwner_lfb5058> objects;  // 0x10
};
static_assert(__builtin_offsetof(UnkObjectSet_lfb5058, objects) == 0x10, "layout");

struct UnkSubAreaRef_lfa6954;
void fn_7100fa6954(UnkSubAreaRef_lfa6954* self, const CStrId* area, const CStrId* first, const CStrId* second);

UnkNamedObject_lfb5058* fn_7100fb5058(UnkObjectSet_lfb5058* self, const CStrId* area, const CStrId* id) {
    for (u32 i = 0; i < self->objects.count; ++i) {
        UnkNamedObject_lfb5058* o =
            reinterpret_cast<UnkNamedObject_lfb5058*>(self->objects.GrowAt(i).ptr);
        if (o->id.data == id->data)
            return o;
    }
    void* mem = AllocateObject(0xd0, 0x53);
    fn_7100fa45a4(static_cast<UnkObject_lfa45a4*>(mem));
    UnkNamedObject_lfb5058* o = static_cast<UnkNamedObject_lfb5058*>(mem);
    if (!o)
        return o;
    fn_7100fa6954(reinterpret_cast<UnkSubAreaRef_lfa6954*>(o), area, id, &self->id);
    UnkOwner_lfb5058 owner;
    owner.ptr = reinterpret_cast<UnkCloneObject*>(o);
    self->objects.EmplaceBack(static_cast<UnkOwner_lfb5058&&>(owner));
    return o;
}
