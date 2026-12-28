#pragma once

// CTunableMenuHelperClass: the tunable menu's item and functions of this translation unit that other files use
// (tools/tu_map.py unit 1637, 0x7100add18c-0x7100adefa0). One declaration per function: include this instead of
// declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

// An item: the base object (fn_7101043904 / fn_7101043934), three ids, the child items and two flags.
// The ids sit in a union so that the destructor below, which goes through the vtable, leaves them alone.
struct UnkTunableMenuItem_b0105 {
    void** vtable;
    u64 field_0x8;
    union {
        base::global::CStrId field_0x10;
    };
    union {
        base::global::CStrId field_0x18;
    };
    union {
        base::global::CStrId field_0x20;
    };
    union {
        base::global::CRntVector<UnkTunableMenuItem_b0105> children;  // 0x28
    };
    bool field_0x50;
    bool field_0x51;  // set when a child is added

    UnkTunableMenuItem_b0105(UnkTunableMenuItem_b0105&& o);
    // Destroys the item through its vtable (slot 1).
    ~UnkTunableMenuItem_b0105() {
        reinterpret_cast<void (*)(UnkTunableMenuItem_b0105*)>(vtable[1])(this);
    }
};
static_assert(sizeof(UnkTunableMenuItem_b0105) == 0x58, "UnkTunableMenuItem_b0105 layout");

void fn_7100ade6e8(UnkTunableMenuItem_b0105* self);  // The item's constructor.
void fn_7100ade944(UnkTunableMenuItem_b0105* self);  // The item's destructor body.
void fn_7100aded3c(base::global::CRntVector<UnkTunableMenuItem_b0105>* self, u32 n);  // Grows to at least n items.

// The invoker of the reflected function AddElement (base::reflection::FunctionInvoker).
base::reflection::CTypedValue fn_7100adeaf4(void* data, void* object, base::reflection::FunctionArguments* args);
