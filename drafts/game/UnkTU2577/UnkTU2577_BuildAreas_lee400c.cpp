// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100ee400c builds the sub-area records from the scenario
// part that lists them: the record array is set to the part's count, and each record is set up from its entry
// and the ids every part of the manager has for it; the record of the entry with the main id becomes the
// manager's main sub-area. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "types.h"

using base::global::CRntVector;

struct UnkGeneratorRecord_ovb0120;
struct UnkSubAreaRecord_0x188;
struct UnkSubAreaRecord_0x188 {
    u8 data[0x188];
    UnkSubAreaRecord_0x188() { fn_7100fa99bc(reinterpret_cast<UnkGeneratorRecord_ovb0120*>(this)); }
    UnkSubAreaRecord_0x188(UnkSubAreaRecord_0x188&& other) {
        fn_7100fab18c(reinterpret_cast<UnkGeneratorRecord_ovb0120*>(this),
                      reinterpret_cast<UnkGeneratorRecord_ovb0120*>(&other));
    }
    ~UnkSubAreaRecord_0x188() { fn_7100faa3d8(this); }
};

struct UnkIdEntry_7100fb534c;
struct UnkIdEntries_7100fb534c;
UnkIdEntry_7100fb534c* fn_7100fb534c(UnkIdEntries_7100fb534c* self, const u64* id);
void fn_7100ef1d24(CRntVector<UnkSubAreaRecord_0x188>* self, u32 n);
void fn_7100fab4a0(UnkSubAreaRecord_0x188* record, const u64* id, CRntVector<UnkIdEntry_7100fb534c*>* ids);

// One entry of a part's list: an id at +0x10.
struct UnkPartEntry_lee400c {
    u8 pad_0x0[0x10];
    u64 id;
};

// A part of the manager: its kind, and (for the one that lists the sub-areas) the entries.
struct UnkPart_lee400c {
    void* vtable;
    base::global::CStrId kind;  // 0x8
    UnkPartEntry_lee400c** entries;  // 0x10
    u32 count;                       // 0x18
};

struct UnkMgr_lee400c {
    u8 pad_0x0[0x830];
    CRntVector<UnkPart_lee400c*> parts;  // 0x830
    UnkSubAreaRecord_0x188* field_0x858;
    CRntVector<UnkSubAreaRecord_0x188> areas;  // 0x860
};
static_assert(__builtin_offsetof(UnkMgr_lee400c, parts) == 0x830, "layout");
static_assert(__builtin_offsetof(UnkMgr_lee400c, field_0x858) == 0x858, "layout");
static_assert(__builtin_offsetof(UnkMgr_lee400c, areas) == 0x860, "layout");

// The record at `index`, the array grown to hold it (the growth step as CRntVector::GrowAt does, the new
// records made out of line).
static inline UnkSubAreaRecord_0x188& RecordAt(CRntVector<UnkSubAreaRecord_0x188>& v, u32 index) {
    if (v.grow_on_access && v.count <= index) {
        u32 cap = v.capacity;
        if (cap <= index && v.step != 0) {
            u32 grown = (index / v.step + 1) * v.step;
            if (cap < grown)
                v.Reserve(grown);
        }
        fn_7100ef1d24(&v, index + 1);
    }
    return v.data[index];
}

void fn_7100ee400c(UnkMgr_lee400c* self) {
    const base::global::CStrId& areas_kind = GameManagerIdTable().field_0xd80;
    UnkPart_lee400c* part = nullptr;
    for (u32 k = 0; k < self->parts.count; ++k) {
        UnkPart_lee400c* candidate = self->parts.data[k];
        if (candidate->kind == areas_kind) {
            part = candidate;
            break;
        }
    }
    if (!part)
        return;
    u32 n = part->count;
    if (self->areas.count < n)
        fn_7100ef1d24(&self->areas, n);
    else if (self->areas.count > n)
        self->areas.Truncate(n);
    if (n == 0)
        return;
    for (u32 i = 0; i < n; ++i) {
        UnkSubAreaRecord_0x188& record = RecordAt(self->areas, i);
        UnkPartEntry_lee400c* entry = part->entries[i];
        CRntVector<UnkIdEntry_7100fb534c*> ids(0xf);
        for (u32 j = 0; j < self->parts.count; ++j) {
            UnkIdEntry_7100fb534c* found =
                fn_7100fb534c(reinterpret_cast<UnkIdEntries_7100fb534c*>(self->parts.data[j]), &entry->id);
            if (found)
                ids.PushBack(found);
        }
        fn_7100fab4a0(&record, &entry->id, &ids);
        if (entry->id == reinterpret_cast<u64>(GameManagerIdTable().field_0x11a8.data))
            self->field_0x858 = &record;
        ids.Free();
    }
}
