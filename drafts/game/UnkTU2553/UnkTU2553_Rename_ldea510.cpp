// Unit 2553 (CGameManager::CTunableGameManager): renames a registered object: takes it off the manager's
// object list, gives it a name no other object uses (made from `name`), then registers it again in the way
// it was before. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkActorDefFlags345;

bool fn_7100255268(const UnkActorDefFlags345* self);
void fn_7100232654(char* p0, char* p1);
void fn_7100dea304(UnkGameManager* self, void* entity);
void fn_7100de9c74(UnkGameManager* self, const char* name, CRntString* out);
void fn_7100de9f78(UnkGameManager* self, void* object);
void fn_7100dea774(UnkGameManager* self, void* object);

// A string with 0x100 bytes of inline storage (0x148 bytes), as in src/base/UnkLuaDoString_b50.cpp.
struct UnkInlineString_lde9c74 {
    u8 str[0x30];
    char* storage_vtable;  // +0x30
    u8 buffer[0x100];
    u64 field_0x138;
    u32 field_0x140;

    CRntString* Str() { return reinterpret_cast<CRntString*>(str); }
    UnkInlineString_lde9c74() {
        CRntString_InitWithAllocator(Str(), reinterpret_cast<base::IAllocator*>(&storage_vtable));
        field_0x138 = 0;
        storage_vtable = reinterpret_cast<char*>(g_inline_string_256_allocator_vtable + 2);
        field_0x140 = 0;
    }
    ~UnkInlineString_lde9c74() {
        CRntString_Clear(Str());
        CRntString_Destroy(Str());
    }
};

// The definition an object is made from: reflected, its class first in its vtable.
struct UnkObjectDef_ldea510 {
    virtual const base::reflection::CType* GetClass() const;
};

struct UnkNamedObject_ldea510 {
    u8 pad_0x0[0x28];
    UnkObjectDef_ldea510* def;
    CStrId name;
};

// The node `map` holds under `id`, or null.
static inline UnkGameManagerNode* MapFind(const UnkGameManagerHashMap& map, const CStrId& id) {
    if (map.count) {
        const UnkGameManagerKey* key = reinterpret_cast<const UnkGameManagerKey*>(id.data);
        u32 index = id.Hash() % map.capacity;
        UnkGameManagerNode** bucket = map.buckets + index;
        if (bucket) {
            UnkGameManagerNode* n = *bucket;
            while (n && n->key != key)
                n = n->next;
            if (n)
                return n;
        }
    }
    return nullptr;
}

void fn_7100dea510(UnkGameManager* self, UnkNamedObject_ldea510* object, const CStrId& name) {
    if (object->name == name)
        return;

    UnkGameManagerListNode* listed = self->field_0x2698;
    while (listed && listed->object != object)
        listed = listed->next;

    UnkObjectDef_ldea510* def = object->def;
    if (def && !fn_710009d50c(def->GetClass(), reinterpret_cast<const base::reflection::CType*>(fn_7100254b14())))
        def = nullptr;
    bool mapped;
    if (fn_7100255268(reinterpret_cast<const UnkActorDefFlags345*>(def)))
        mapped = MapFind(self->field_0x2650, object->name) != nullptr;
    else
        mapped = MapFind(self->field_0x2608, object->name) != nullptr;

    // Taken off the list while it is renamed; put back afterwards.
    bool remap = false;
    if (listed) {
        fn_7100dea304(self, object);
        remap = mapped;
    }

    UnkInlineString_lde9c74 unique;
    fn_7100de9c74(self, name.Text(), unique.Str());
    {
        CStrId id(*unique.Str(), true);
        fn_7100232654(reinterpret_cast<char*>(object), reinterpret_cast<char*>(&id));
    }

    if (remap)
        fn_7100de9f78(self, object);
    else if (listed)
        fn_7100dea774(self, object);
}
