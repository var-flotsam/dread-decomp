// CTunableMenuHelperClass's unit: the reflected function AddElement. It appends a default-constructed item
// to the helper's child items and returns the new item by reference.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CTunableMenuHelperClass.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;

// An item is polymorphic: its type is vtable slot 0.
struct UnkMenuItemObject_ladeaf4 {
    virtual const CType* GetType();
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
base::reflection::CTypedValue fn_7100adeaf4(void* data, void* object, base::reflection::FunctionArguments* args) {
    auto* helper = static_cast<UnkTunableMenuItem_b0105*>(static_cast<const UnkReflTypedPtr*>(object)->ptr);
    u32 n = helper->children.count + 1;
    helper->field_0x51 = true;
    fn_7100aded3c(&helper->children, n);
    for (u32 i = helper->children.count; i < n; ++i) {
        // A new item is zeroed before its constructor runs.
        UnkTunableMenuItem_b0105* item = &helper->children.data[i];
        __builtin_memset(static_cast<void*>(item), 0, sizeof(*item));
        fn_7100ade6e8(item);
    }
    helper->children.count = n;
    UnkTunableMenuItem_b0105* end = helper->children.data + n;
    UnkTunableMenuItem_b0105* last = n ? end - 1 : end;
    const CType* type = reinterpret_cast<UnkMenuItemObject_ladeaf4*>(last)->GetType();
    base::reflection::CTypedValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    fn_71000a18d4(&r, type, last, true);
    return r;
}
