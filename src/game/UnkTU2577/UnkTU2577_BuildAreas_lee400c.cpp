// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100ee400c builds the sub-area records from the scenario
// part that lists them: the record array is set to the part's count, and each record is set up from its entry
// and what every part of the manager has under the entry's id; the record of the entry with the main id becomes
// the manager's main sub-area.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkSubAreaRecord_0x188.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkIdEntry_7100fb534c;
struct UnkIdEntries_7100fb534c;
struct UnkSetup_lfab4a0;
struct UnkEntry_lfab4a0;
UnkIdEntry_7100fb534c* fn_7100fb534c(UnkIdEntries_7100fb534c* self, const u64* id);
void fn_7100ef1d24(CRntVector<UnkSubAreaRecord_0x188>* self, u32 n);
void fn_7100fab4a0(UnkSetup_lfab4a0* self, const CStrId* name, const CRntVector<UnkEntry_lfab4a0*>* entries);

// One entry of a part's list.
struct UnkPartEntry_lee400c {
    u8 pad_0x0[0x10];
    CStrId id;  // 0x10
};

// A part of the scenario: its kind and its entries.
struct UnkPart_lee400c {
    void* vtable;
    CStrId kind;                     // 0x8
    UnkPartEntry_lee400c** entries;  // 0x10
    u32 count;                       // 0x18

    UnkEntry_lfab4a0* Find(const CStrId& id) {
        return reinterpret_cast<UnkEntry_lfab4a0*>(
            fn_7100fb534c(reinterpret_cast<UnkIdEntries_7100fb534c*>(this), reinterpret_cast<const u64*>(&id)));
    }
};

static inline const CRntVector<UnkPart_lee400c*>& Parts(const UnkSubAreaMgr_b190* self) {
    return reinterpret_cast<const CRntVector<UnkPart_lee400c*>&>(self->vSubareaSetups);
}

static inline UnkPart_lee400c* FindPart(const CRntVector<UnkPart_lee400c*>& parts, const CStrId& kind) {
    for (u32 i = 0; i < parts.count; ++i) {
        if (parts.data[i]->kind == kind)
            return parts.data[i];
    }
    return nullptr;
}

static inline CRntVector<UnkSubAreaRecord_0x188>& Records(UnkSubAreaMgr_b190* self) {
    return reinterpret_cast<CRntVector<UnkSubAreaRecord_0x188>&>(self->field_0x860);
}

// Sets the number of records (the new ones are made out of line).
static inline void Resize(CRntVector<UnkSubAreaRecord_0x188>& areas, u32 n) {
    if (areas.count < n)
        fn_7100ef1d24(&areas, n);
    else if (areas.count > n)
        areas.Truncate(n);
}

// The record at `index`, the array grown to hold it (CRntVector::GrowAt with the new records made out of line).
static inline UnkSubAreaRecord_0x188& RecordAt(CRntVector<UnkSubAreaRecord_0x188>& areas, u32 index) {
    if (areas.grow_on_access && areas.count <= index) {
        if (areas.capacity <= index && areas.step != 0)
            areas.Reserve(areas.GrownCapacity(index));
        fn_7100ef1d24(&areas, index + 1);
    }
    return areas.data[index];
}

void fn_7100ee400c(CSubAreaManager* manager) {
    auto* self = reinterpret_cast<UnkSubAreaMgr_b190*>(manager);
    UnkPart_lee400c* part = FindPart(Parts(self), GameManagerIdTable().field_0xd80);
    if (!part)
        return;
    u32 n = part->count;
    Resize(Records(self), n);
    for (u32 i = 0; i < n; ++i) {
        UnkSubAreaRecord_0x188& record = RecordAt(Records(self), i);
        const UnkPartEntry_lee400c* source = part->entries[i];
        CRntVector<UnkEntry_lfab4a0*> entries(0xf);
        const CStrId& id = source->id;
        for (u32 j = 0; j < Parts(self).count; ++j) {
            UnkEntry_lfab4a0* entry = Parts(self).data[j]->Find(id);
            if (entry)
                entries.PushBack(entry);
        }
        fn_7100fab4a0(reinterpret_cast<UnkSetup_lfab4a0*>(&record), &id, &entries);
        if (id == GameManagerIdTable().field_0x11a8)
            self->field_0x858 = reinterpret_cast<UnkSubArea*>(&record);
        entries.Free();
    }
}
