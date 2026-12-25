// GUI::CDisplayObjectDef's unit (tools/tu_map.py): the constructor and destructor of a definition
// over the base fn_7100023838 builds (vtable g_unk_7101a9a488 + 0x10): a name string (+0x8) and two
// arrays of owned objects, children deleted through fn_7100b0b96c (+0x38) and polymorphic objects
// (+0x60, 20 reserved), and a cleared word at +0x88. Also adding an item unless one has its name
// (fn_7100b0704c) and the case-insensitive search of the tree for a name (fn_7100b0694c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntVector.h"
#include "base/core/CBaseObject.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "game/UnkTU57.h"
#include "types.h"

#include "../../../game_aca57c/UnkBufferString.h"

extern char g_unk_7101a9a488[];

struct UnkDisplayChild_ovb0108 {
    ~UnkDisplayChild_ovb0108() asm("fn_7100b0b96c");
};

struct UnkDisplayItem_ovb0108 {
    virtual void vf_0x0();
    virtual ~UnkDisplayItem_ovb0108();
    base::global::CRntString name;  // 0x8
};

struct UnkCompared_0x30;

struct UnkDisplayObjectDef_ovb0108 {
    void* vtable;
    base::global::CRntString name;                         // 0x8
    base::global::CRntVector<UnkDisplayChild_ovb0108*> children;    // 0x38
    base::global::CRntVector<UnkDisplayItem_ovb0108*> items;        // 0x60
    void* field_0x88;
};
static_assert(sizeof(UnkDisplayObjectDef_ovb0108) == 0x90, "UnkDisplayObjectDef_ovb0108 layout");

void fn_7100b064bc(UnkDisplayObjectDef_ovb0108* self) {
    fn_7100023838(self);
    self->vtable = g_unk_7101a9a488 + 0x10;
    CRntString_ConstructFromCString(reinterpret_cast<base::UnkNamedEntry*>(&self->name), g_empty_text);
    new (&self->children) base::global::CRntVector<UnkDisplayChild_ovb0108*>(0xf);
    new (&self->items) base::global::CRntVector<UnkDisplayItem_ovb0108*>(0xc);
    self->items.Reserve(20);
    self->field_0x88 = nullptr;
}

template <class T>
static inline void DeleteAll(base::global::CRntVector<T*>& v) {
    for (T** it = v.data; it != v.data + v.count; ++it) {
        if (*it) {
            delete *it;
            *it = nullptr;
        }
    }
    v.count = 0;
}

void fn_7100b065a8(UnkDisplayObjectDef_ovb0108* self) {
    self->vtable = g_unk_7101a9a488 + 0x10;
    DeleteAll(self->items);
    self->field_0x88 = nullptr;
    DeleteAll(self->children);
    self->items.Free();
    self->children.Free();
    CRntString_Destroy(&self->name);
    fn_710002384c(self);
}

// Adds an item unless one with the same name is there; whether it was added.
bool CDisplayObjectDef_AddChildIfNameUnique(UnkDisplayObjectDef_ovb0108* self, UnkDisplayItem_ovb0108* item) {
    base::global::CRntVector<UnkDisplayItem_ovb0108*>& items = self->items;
    bool found = false;
    for (UnkDisplayItem_ovb0108** it = items.data; it != items.data + items.count;) {
        if (found)
            return false;
        UnkDisplayItem_ovb0108* other = *it++;
        found = fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&other->name),
                              reinterpret_cast<const UnkCompared_0x30*>(&item->name));
    }
    if (found)
        return false;
    items.PushBack(item);
    return true;
}

using UnkDisplayName_ovb0108 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// Copies `src` lower-cased (ASCII) into `dst`.
static inline void ToLower(char* dst, const char* src) {
    dst[0] = '\0';
    u32 length = __builtin_strlen(src);
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = src[i];
            dst[i] = (u8)(c - 'A') < 26 ? c + ('a' - 'A') : c;
        }
        dst[length] = '\0';
    }
}

// The item named `name` (ignoring case) in the tree under this one, this one included.
UnkDisplayItem_ovb0108* CDisplayObjectDef_FindDescendantByIdIgnoreCase(UnkDisplayItem_ovb0108* self, const base::global::CRntString& name) {
    bool equal;
    {
        char buffer[0x100];
        ToLower(buffer, self->name.data);
        UnkDisplayName_ovb0108 a(buffer);
        ToLower(buffer, name.data);
        UnkDisplayName_ovb0108 b(buffer);
        equal = fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(a.Str()),
                              reinterpret_cast<const UnkCompared_0x30*>(b.Str()));
    }
    if (equal)
        return self;
    base::global::CRntVector<UnkDisplayItem_ovb0108*>& items = reinterpret_cast<UnkDisplayObjectDef_ovb0108*>(self)->items;
    for (UnkDisplayItem_ovb0108** it = items.data; it != items.data + items.count; ++it) {
        if (UnkDisplayItem_ovb0108* found = CDisplayObjectDef_FindDescendantByIdIgnoreCase(*it, name))
            return found;
    }
    return nullptr;
}
