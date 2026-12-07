// CTunableMenuHelperClass's unit: the reflected function AddElement. It appends a default-constructed item
// to the helper's item array and returns the new item by reference. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

// An item (0x58 bytes): polymorphic, its type is vtable slot 0.
struct UnkTunableMenuItem_b0105 {
    void** vtable;
    u8 pad_0x8[0x50];
};
static_assert(sizeof(UnkTunableMenuItem_b0105) == 0x58, "item layout");

struct UnkMenuItemObject_ladeaf4 {
    virtual const CType* GetType();
};

struct UnkTunableMenuHelper_ladeaf4 {
    u8 pad_0x0[0x28];
    base::global::CRntVector<UnkTunableMenuItem_b0105> items;  // 0x28
    u8 pad_0x50;
    bool changed;  // 0x51
};

void fn_7100aded3c(base::global::CRntVector<UnkTunableMenuItem_b0105>* self, u32 n);
char* fn_7100ade6e8(char* item);  // the item's constructor

UnkReflValue fn_7100adeaf4(void* data, void* object, void* args) {
    auto* helper = *reinterpret_cast<UnkTunableMenuHelper_ladeaf4**>(static_cast<char*>(object) + 8);
    u32 n = helper->items.count + 1;
    helper->changed = true;
    fn_7100aded3c(&helper->items, n);
    for (u32 i = helper->items.count; i < n; ++i) {
        UnkTunableMenuItem_b0105* item = new (&helper->items.data[i]) UnkTunableMenuItem_b0105();
        fn_7100ade6e8(reinterpret_cast<char*>(item));
    }
    helper->items.count = n;
    UnkTunableMenuItem_b0105* end = helper->items.data + n;
    UnkTunableMenuItem_b0105* last = n ? end - 1 : end;
    const CType* type = reinterpret_cast<UnkMenuItemObject_ladeaf4*>(last)->GetType();
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.kind = 2;
    fn_71000a18d4(&r, type, last, true);
    return r;
}
