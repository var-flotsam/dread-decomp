// UnkTU2611: takes a name and a list of sub-area entries, keeps the entry of the current sub-area, and gives each of
// its empty ids that has a default the default text followed by the name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkSubAreaRef_lfa6954;
void fn_7100fa6954(UnkSubAreaRef_lfa6954* self, const CStrId* area, const CStrId* first, const CStrId* second);
struct UnkNameSet_ovb0259;
extern const u32 g_unk_710164c28c[];
extern char g_unk_71729ee1b8[];

struct UnkEntry_lfab4a0 {
    u8 pad_0x0[0x18];
    CStrId field_0x18;
    u8 pad_0x20[0x10];
    CStrId field_0x30[9];

    void Set(u32 index, const CStrId& value) { field_0x30[index] = value; }
};

struct UnkSetup_lfab4a0 {
    CStrId field_0x0;
    UnkEntry_lfab4a0* field_0x8;
    CRntVector<UnkEntry_lfab4a0*> field_0x10;
    u8 field_0x38[0xd0];
};

// A string built from a string id out of line (fn_710007eb20) and destroyed as one.
struct UnkIdText_lfab4a0 {
    alignas(CRntString) u8 storage[sizeof(CRntString)];

    CRntString* Str() { return reinterpret_cast<CRntString*>(storage); }
    explicit UnkIdText_lfab4a0(const CStrId* id) {
        CRntString_ConstructFromStrId(Str(), reinterpret_cast<const UnkPooledStrId*>(id));
    }
    ~UnkIdText_lfab4a0() { CRntString_Destroy(Str()); }
};

static inline UnkEntry_lfab4a0* FindCurrent(const CRntVector<UnkEntry_lfab4a0*>& entries) {
    const CStrId& key = GameManagerIdTable().field_0xd80;
    for (UnkEntry_lfab4a0* entry : entries) {
        if (entry && entry->field_0x18 == key)
            return entry;
    }
    return nullptr;
}

void fn_7100fab4a0(UnkSetup_lfab4a0* self, const CStrId* name, const CRntVector<UnkEntry_lfab4a0*>* entries) {
    self->field_0x0 = *name;
    fn_7100fa6954(reinterpret_cast<UnkSubAreaRef_lfa6954*>(self->field_0x38), &g_empty_str_id, &self->field_0x0,
                  &GameManagerIdTable().field_0xd80);
    self->field_0x10 = *entries;
    self->field_0x8 = FindCurrent(self->field_0x10);
    const CStrId* defaults = reinterpret_cast<const CStrId*>(g_unk_71729ee1b8);
    for (u32 i = 0; i < 9; ++i) {
        u32 kind = g_unk_710164c28c[i];
        const CStrId& slot = self->field_0x8->field_0x30[kind];
        if (slot.data == &g_string_pool->empty && !(defaults[kind] == slot)) {
            UnkIdText_lfab4a0 text(&defaults[kind]);
            ++name->data->reads;
            CRntString_Append(text.Str(), &name->data->String());
            self->field_0x8->Set(kind, CStrId(*text.Str(), true));
        }
    }
    fn_7100fab880(reinterpret_cast<UnkNameSet_ovb0259*>(self), false);
}
