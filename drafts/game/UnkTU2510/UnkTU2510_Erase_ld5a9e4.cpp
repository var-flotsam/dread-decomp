// Unit 2510: erases one record from the tracker's list and detaches the object it stood for, from the
// tracker's other tables too. Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "game/UnkTU2510.h"
#include "types.h"

struct UnkWeakTarget;
void fn_7100c787ec(void* self, UnkWeakTarget* target);

// As fn_7100d5abfc (src/game/UnkTU2510/fn_7100d5abfc.cpp) declares it; its views are cast to this file's.
struct UnkSet;
struct UnkTrackedEntry;

struct UnkTrackedObject_ld5a9e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 GetLayers();  // 0x58
    u8 pad_0x8[0x20];
    bool field_0x28;
    u8 pad_0x29[7];
    void* field_0x30;
    u32 field_0x38;
    u8 pad_0x3c[0x164 - 0x3c];
    u32 field_0x164;
};

struct UnkRecord_ld5a9e4 : base::RefCounted {
    UnkTrackedObject_ld5a9e4* object;  // 0x10
};

struct UnkLayerSlot_ld5a9e4 {
    u8 pad_0x0[8];
    u32 layers;  // 0x8
    u8 pad_0xc[0x84];
};
static_assert(sizeof(UnkLayerSlot_ld5a9e4) == 0x90);

struct UnkTracker_ld5a9e4 {
    void* vt;
    UnkRecord_ld5a9e4** records;  // 0x8
    u32 count;                    // 0x10
    u8 pad_0x14[0x58 - 0x14];
    bool deferred;  // 0x58
    u8 pad_0x59[0x88 - 0x59];
    bool dirty;  // 0x88
    u8 pad_0x89[7];
    UnkRecord_ld5a9e4** by_index;  // 0x90
    u32 by_index_count;            // 0x98
    u8 pad_0x9c[0xb8 - 0x9c];
    u32 slot_count;                   // 0xb8
    UnkLayerSlot_ld5a9e4 slots[1];    // 0xbc
};
static_assert(__builtin_offsetof(UnkTracker_ld5a9e4, slots) == 0xbc);

inline void Release(UnkRecord_ld5a9e4* record) {
    if (record && --record->ref_count == 0)
        record->Delete();
}

inline void Assign(UnkRecord_ld5a9e4*& dst, UnkRecord_ld5a9e4* src) {
    if (src)
        ++src->ref_count;
    Release(dst);
    dst = src;
}

// Drops the record at `index` and moves the ones after it down by one.
inline void EraseAt(UnkTracker_ld5a9e4* self, u32 index) {
    if (index >= self->count)
        return;
    Release(self->records[index]);
    while (index < self->count - 1) {
        UnkRecord_ld5a9e4** at = &self->records[index];
        UnkRecord_ld5a9e4* next = at[1];
        *at = nullptr;
        Assign(*at, next);
        index++;
        Release(self->records[index]);
    }
    self->count--;
}

void fn_7100d5a9e4(UnkSet* set, UnkTrackedEntry** it) {
    UnkTracker_ld5a9e4* self = reinterpret_cast<UnkTracker_ld5a9e4*>(set);
    UnkRecord_ld5a9e4** pos = reinterpret_cast<UnkRecord_ld5a9e4**>(it);
    UnkTrackedObject_ld5a9e4* object = *pos ? (*pos)->object : nullptr;

    EraseAt(self, pos - self->records);

    if (object->field_0x28) {
        self->dirty = true;
        if (self->deferred) {
            fn_7100d59dd8(reinterpret_cast<UnkScenarioSub*>(self));
        } else {
            u32 slot = object->field_0x38;
            if (slot < self->by_index_count) {
                UnkRecord_ld5a9e4*& record = self->by_index[slot];
                if ((record ? record->object : nullptr) == object && record) {
                    Release(record);
                    record = nullptr;
                }
            }
        }
    } else if (object->field_0x164 == 0) {
        for (UnkLayerSlot_ld5a9e4* slot = self->slots; slot != self->slots + self->slot_count; slot++) {
            if (slot->layers & object->GetLayers())
                fn_7100c787ec(slot, reinterpret_cast<UnkWeakTarget*>(object));
        }
    }
    object->field_0x30 = nullptr;
    object->field_0x38 = -1;
}
