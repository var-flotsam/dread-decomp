// nn::atk-ish unit 2772: loads a sound item's file and, when asked, the wave or the referenced files it needs.
// Names and layouts are placeholders.
#include "game/UnkAtkInfo_b0150.h"
#include "game/UnkAtkLoader.h"
#include "game/UnkTU2772.h"
#include "types.h"

struct UnkAtkArchive_b0148;
struct UnkAtkEntryInfo_b0148 {
    u32 id;  // 0x0
    u32 field_0x4;
    u16 field_0x8;
    u8 pad_0xa[6];
};
bool fn_7101206ca0(UnkAtkArchive_b0148* archive, s32 key, UnkAtkEntryInfo_b0148* out);

struct UnkAtkBankView_b0148 {
    u8 storage[0x10];
};
void fn_71012304b4(UnkAtkBankView_b0148* view, void* data);

struct UnkAtkLookup_b0148 {
    u32 index;  // 0x0
    u32 field_0x4;
    u32 field_0x8;
    u8 field_0xc;
    u8 pad_0xd[0xb];
};
bool fn_7101230604(UnkAtkBankView_b0148* view, UnkAtkLookup_b0148* out, u32 id, u32 flags);

struct UnkAtkHeap_b0150 {
    virtual void vf_0x0() = 0;
    virtual void vf_0x8() = 0;
    virtual void* Alloc(u64 size) = 0;  // 0x10
};
bool fn_7101211e48(UnkAtkLoader* self, u32 id, u32 index, UnkAtkHeap_b0150* heap, void* arg);

struct UnkAtkRefs_b0150 {
    u32 count;
    u32 ids[1];  // 0x4
};
UnkAtkRefs_b0150* fn_7101207090(UnkAtkArchive* archive, u32 id);

bool fn_7101211880(UnkAtkLoader* self, u32 id, void* heap, u32 flags, void* arg, u32 refs_id) {
    u32 file_id = fn_71012069f8(self->archive, id);
    if (flags & 2) {
        if (!fn_7101211d30(self, file_id, heap, arg, 0))
            return false;
    }
    if (!(flags & 8))
        return true;
    void* data = self->Find(file_id);
    if (data) {
        u32 entry_id;
        {
            UnkAtkEntryInfo_b0148 entry;
            entry.field_0x4 = 0;
            entry.field_0x8 = 0;
            if (!fn_7101206ca0((UnkAtkArchive_b0148*)self->archive, id, &entry))
                return false;
            entry_id = entry.id;
        }
        UnkAtkBankView_b0148 view;
        fn_71012304b4(&view, data);
        u32 wave_id;
        u32 index;
        {
            UnkAtkLookup_b0148 lookup;
            lookup.field_0xc = 0;
            lookup.field_0x8 = 0;
            bool found = fn_7101230604(&view, &lookup, entry_id, 0);
            wave_id = found ? lookup.index : -1;
            if (!found)
                return false;
            index = lookup.field_0x4;
        }
        UnkAtkInfo_b0150 info;
        info.field_0x0 = -1;
        info.flag = 0;
        if (!fn_7101206ed4(self->archive, wave_id, &info))
            return false;
        if (info.flag) {
            if (!fn_7101211e48(self, wave_id, index, (UnkAtkHeap_b0150*)heap, arg))
                return false;
        } else {
            if (!fn_7101211d30(self, fn_71012069f8(self->archive, wave_id), heap, arg, 1))
                return false;
        }
        return true;
    }
    UnkAtkRefs_b0150* refs = fn_7101207090(self->archive, refs_id == (u32)-1 ? id : refs_id);
    for (u64 i = 0; i < refs->count; i++) {
        if (!fn_7101211d30(self, fn_71012069f8(self->archive, refs->ids[i]), heap, arg, 1))
            return false;
    }
    return true;
}
