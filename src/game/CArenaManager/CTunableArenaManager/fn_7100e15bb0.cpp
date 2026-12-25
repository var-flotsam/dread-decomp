// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "base/UnkPooledStrId.h"

using base::global::CStrId;

struct UnkArenaItemName_7100e15bb0 {
    u8 pad_0x0[0x30];
    CStrId field_0x30;  // 0x30
};

struct UnkArenaItemDef_7100e15bb0 {
    u8 pad_0x0[0x30];
    UnkArenaItemName_7100e15bb0* field_0x30;  // 0x30
};

// An intrusively refcounted object (count at +0x8), released through the virtual at +0x10.
struct Unk4_7100e15bb0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();

    int field_0x8;                           // 0x8
    UnkArenaItemDef_7100e15bb0* field_0x10;  // 0x10
};

struct Unk5_7100e15bb0 {
    Unk4_7100e15bb0* field_0x0;  // 0x0

    Unk5_7100e15bb0(const Unk5_7100e15bb0& other) : field_0x0(other.field_0x0) {
        if (field_0x0)
            ++field_0x0->field_0x8;
    }
    ~Unk5_7100e15bb0() {
        if (Unk4_7100e15bb0* p = field_0x0) {
            if (--p->field_0x8 == 0)
                p->vf_0x10();
        }
    }
};

// A forward iterator over the array's refcounted pointers.
struct UnkArenaIter_7100e15bb0 {
    Unk5_7100e15bb0* field_0x0;  // 0x0

    Unk5_7100e15bb0& operator*() const { return *field_0x0; }
    UnkArenaIter_7100e15bb0& operator++() {
        ++field_0x0;
        return *this;
    }
    bool operator!=(const UnkArenaIter_7100e15bb0& other) const { return field_0x0 != other.field_0x0; }
};

// std::find_if, written here because the file cannot include <algorithm>.
template <class Iter, class Pred>
static inline Iter FindIf_7100e15bb0(Iter first, Iter last, Pred pred) {
    for (; first != last; ++first)
        if (pred(*first))
            break;
    return first;
}

struct UnkArenaEntry_7100e15bb0 {
    u8 pad_0x0[8];
    Unk5_7100e15bb0* field_0x8;  // 0x8
    u32 field_0x10;                        // 0x10

    Unk5_7100e15bb0* begin() { return field_0x8; }
    Unk5_7100e15bb0* end() { return field_0x8 + field_0x10; }
    // The item named `key`, or end().
    Unk5_7100e15bb0* Find(const CStrId& key) {
        return FindIf_7100e15bb0(UnkArenaIter_7100e15bb0{begin()}, UnkArenaIter_7100e15bb0{end()},
                                 [key](const Unk5_7100e15bb0& e) {
                                     return e.field_0x0->field_0x10->field_0x30->field_0x30.data == key.data;
                                 })
            .field_0x0;
    }
};

// The entry and the item definition, as the caller names them (CTunableArenaManager_Entries_ovb0108.cpp).
struct UnkArenaEntry_ovb0108;
struct UnkArenaItemDef_ovb0108;

UnkArenaItemDef_ovb0108* fn_7100e15bb0(UnkArenaEntry_ovb0108* entry, const CStrId& name) {
    UnkArenaEntry_7100e15bb0* self = reinterpret_cast<UnkArenaEntry_7100e15bb0*>(entry);
    Unk5_7100e15bb0* it = self->Find(name);
    if (it == self->end())
        return nullptr;
    Unk5_7100e15bb0 ref(*it);
    if (!ref.field_0x0)
        return nullptr;
    return reinterpret_cast<UnkArenaItemDef_ovb0108*>(ref.field_0x0->field_0x10);
}
