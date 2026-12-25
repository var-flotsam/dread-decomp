// CTunableMenuHelperClass's unit (tools/tu_map.py): collects an item of the tunable menu into the table. A group
// adds its name to the path while its children are collected; an item that names a tunable's field gets a record
// with the path in brackets, its own name and the field's value as text.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "base/UnkCompared_0x30.h"
#include "base/UnkNoArg.h"
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "base/tunable/CTunableManager.h"
#include "base/tunable/UnkTunableRecords.h"
#include "game/CTunableMenuHelperClass.h"
#include "game/UnkTU57.h"
#include "game/UnkTunableMenuTable.h"
#include "game/UnkTunableReflValue.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkTunableMenuPathId_b0105;

// An object seen through its type: the descriptor and a pointer to the object.
struct UnkReflRef {
    const CType* type;
    void* data;
};

bool fn_7100add810(const CStrId* id, void* unused, CStrId* out);
UnkReflValue fn_7100addb40(const UnkReflRef* root, const CRntString* path);
UnkOwnedList* fn_7100133a94(UnkOwnedListMap* self, const CStrId* key);
UnkTunableRecord* fn_7100133380(UnkTunableRecords* self, const CStrId* name);
UnkTunableRecord* fn_71001331a8(UnkTunableRecords* self, const CStrId* name);
UnkTunableLine fn_710013a828(const UnkTunableReflValue* value);  // the value as text

static inline const CRntString* Addr(const CRntString& tmp) { return &tmp; }

// The id's string, counting the read.
static inline const CRntString& Read_laddec4(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// An id as a string, destroyed as one.
struct UnkIdText_laddec4 {
    alignas(8) u8 storage[sizeof(CRntString)];

    CRntString* Str() { return reinterpret_cast<CRntString*>(storage); }
    explicit UnkIdText_laddec4(const CStrId& id) {
        CRntString_ConstructFromStrId(Str(), reinterpret_cast<const UnkPooledStrId*>(&id));
    }
    ~UnkIdText_laddec4() { CRntString_Destroy(Str()); }
};

// The registered tunable of that name, or the end of the dictionary.
static inline base::tunable::CTunable** FindTunable_laddec4(base::tunable::CTunableManager* manager,
                                                            const CStrId& name) {
    const CRntString& text = Read_laddec4(name);
    return manager->hashTunables.FindIf([&text](const CRntString& key) {
        return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&key),
                             reinterpret_cast<const UnkCompared_0x30*>(&text));
    });
}

// The name of the tunable an item is about; the callee does not read its second parameter.
static inline bool TunableName_laddec4(const CStrId& id, CStrId* out) {
    using StripPrefix = bool (*)(const CStrId*, UnkNoArg, CStrId*);
    return reinterpret_cast<StripPrefix>(&fn_7100add810)(&id, UnkNoArg(), out);
}

static inline UnkReflRef RefTo_laddec4(base::tunable::CTunable* tunable) {
    const CType* type = reinterpret_cast<ReflectedObject*>(tunable)->refl_GetDynamicClass();
    type = reinterpret_cast<const CType*>(
        fn_710009dcd8(reinterpret_cast<char*>(const_cast<CType*>(type)), tunable));
    return UnkReflRef{type, tunable};
}

// The value `path` leads to from an object.
static inline UnkReflValue Resolve_laddec4(const UnkReflRef& root, CRntString path) {
    return fn_7100addb40(&root, &path);
}

// The table's records under `key`.
static inline UnkTunableRecords* RecordsOf_laddec4(UnkTunableMenuTable* table, CStrId key) {
    return reinterpret_cast<UnkTunableRecords*>(fn_7100133a94(reinterpret_cast<UnkOwnedListMap*>(table), &key));
}

void fn_7100addec4(UnkTunableMenuHelper_b0105* helper, UnkTunableMenuTable* out,
                   base::global::CRntVector<UnkTunableMenuPathId_b0105>* path_ids) {
    auto* self = reinterpret_cast<UnkTunableMenuItem_b0105*>(helper);
    auto* path = reinterpret_cast<base::UnkStrIdVec*>(path_ids);
    if (self->field_0x51) {
        if (self->field_0x10.data != &g_string_pool->empty)
            path->PushBack(self->field_0x10);
        for (UnkTunableMenuItem_b0105& child : self->children)
            fn_7100addec4(reinterpret_cast<UnkTunableMenuHelper_b0105*>(&child), out, path_ids);
        if (self->field_0x10.data != &g_string_pool->empty) {
            s32 last = path->count - 1;
            path->data[last].Reset();
            path->count = last;
        }
        return;
    }
    if (!self->field_0x50)
        return;

    CStrId prefix;
    CStrId name;
    if (!TunableName_laddec4(self->field_0x18, &name))
        return;
    base::tunable::CTunableManager* manager = base::tunable::TunableManager();
    base::tunable::CTunable** tunable = FindTunable_laddec4(manager, self->field_0x18);
    if (tunable == manager->hashTunables.End())
        return;
    UnkReflValue value = Resolve_laddec4(RefTo_laddec4(*tunable), Read_laddec4(self->field_0x20));
    if (value.type) {
        UnkTunableRecords* records = RecordsOf_laddec4(out, name);
        if (!fn_7100133380(records, &self->field_0x20)) {
            UnkTunableRecord* record = fn_71001331a8(records, &self->field_0x20);
            u32 count = path->count;
            if (count != 0) {
                const CStrId* names = path->data;
                UnkIdText_laddec4 text(names[0]);
                // The path's names in brackets: "[a] [b]".
                CRntString_Assign(text.Str(), Addr(CRntString_ConcatCString(
                                                 Addr(CRntString_ConcatCStringFirst("[", text.Str())), "]")));
                for (const CStrId *it = names + 1, *end = names + count; it != end; ++it) {
                    CRntString_AppendCString(text.Str(), " [");
                    CRntString_Append(text.Str(), Addr(CRntString_ConcatCString(&Read_laddec4(*it), "]")));
                }
                record->field_0x8.ReleaseAndTake(CStrId(text.Str()->data ? text.Str()->data : g_empty_text, true));
            }
            record->field_0x10 = self->field_0x10;
            record->line = fn_710013a828(reinterpret_cast<const UnkTunableReflValue*>(&value));
        }
    }
    fn_71000a1c60(&value);
}
