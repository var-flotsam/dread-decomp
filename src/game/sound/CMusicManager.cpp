// The music manager's constructor (include/game/sound/CMusicManager.h): sets its vtable, sizes the
// request, slot and activity arrays from the sound manager's slot count, builds four chained maps
// and the channel, bank and track sub-objects, then gives every slot a list and a 0x10-byte data
// object and clears its activity flag. Also a request's flag setter (fn_7100fd63b0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>


#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"

struct UnkSoundMgr;
extern char g_unk_7101cac2d0[];  // the slot data object's vtable
void fn_7100fd37f0();            // stored in the slot data object

u32 fn_7100108b7c(UnkSoundMgr* mgr, u32 flag);
void fn_7100fcee0c(UnkMusicTrack_0x38* p, u32 kind);
void fn_7101007bbc(UnkMusicTrack_0x38* p, u32 kind);
void fn_7101007cbc(UnkMusicTrack_0x32* p, u32 kind);

// The slot at `index`; when growing is allowed, an index past the end grows the array to the step's next multiple
// and then to index + 1 slots, building the new ones.
static inline UnkMusicSlot_0x38& SlotAt(base::global::CRntVector<UnkMusicSlot_0x38>* self, u32 index) {
    if (self->grow_on_access && self->count <= index) {
        u32 cap = self->capacity;
        if (cap <= index && self->step != 0)
            cap = self->GrownCapacity(index);
        fn_7100fde040(self, cap);
        u32 n = index + 1;
        fn_7100fde040(self, n);
        for (u32 k = self->count; k < n; ++k)
            new (&self->data[k]) UnkMusicSlot_0x38();
        self->count = n;
    }
    return self->data[index];
}

static inline UnkMusicSlotData_0x10* NewSlotData() {
    UnkMusicSlotData_0x10* data = static_cast<UnkMusicSlotData_0x10*>(AllocateObject(0x10, 0xb));
    data->vtable = g_unk_7101cac2d0 + 0x10;
    data->field_0x8 = fn_7100fd37f0;
    return data;
}

// fn_7100fd3804 (its callers pass the raw block) on the manager's own type.
void fn_7100fd3804_typed(UnkMusicManager* self) asm("_Z13fn_7100fd3804Pv");

void fn_7100fd3804_typed(UnkMusicManager* self) {
    self->field_0x20 = 0;
    self->field_0x10 = 0;
    self->field_0x18 = 0;
    self->vtable = g_unk_7101cac1e0 + 0x10;
    self->field_0x8 = 0;
    self->field_0xa4 = 0x7fffffff;
    self->field_0xa8 = 0;
    u32 n = fn_7100108b7c(g_unk_7101d4d820, 1) >> 1;
    new (&self->entries) base::global::CRntVector<UnkMusicEntry_0x60>(0xb);
    fn_7100fddcb4(&self->entries, n);
    n = fn_7100108b7c(g_unk_7101d4d820, 1) >> 1;
    new (&self->slots) base::global::CRntVector<UnkMusicSlot_0x38>(0xb);
    fn_7100fde040(&self->slots, n);
    n = fn_7100108b7c(g_unk_7101d4d820, 1) >> 1;
    new (&self->slot_active) base::global::CRntVector<u8>(0xb);
    self->slot_active.Reserve(n);
    new (&self->map_0) UnkChainedMap();
    self->map_0.ResizeBucketsPtrFirst(11);
    new (&self->map_1) UnkChainedMap();
    self->map_1.ResizeBucketsPtrFirst(11);
    new (&self->map_2) UnkChainedMap();
    self->map_2.ResizeBucketsPtrFirst(11);
    new (&self->map_3) UnkChainedMap();
    self->map_3.ResizeBucketsPtrFirst(11);
    self->slot_count = fn_7100108b7c(g_unk_7101d4d820, 1) >> 1;
    fn_7100fe1028(&self->channel_1, 1);
    fn_7100fe1028(&self->channel_2, 2);
    ConstructMusicChannelWithEightEntries(&self->bank_3, 3);
    fn_7100fcee0c(&self->track_4, 4);
    fn_7100fcee0c(&self->track_5, 5);
    fn_7101007bbc(&self->track_6, 6);
    fn_7101007cbc(&self->track_7, 7);
    self->field_0xf0a = 0;
    self->field_0xf10 = 0;
    for (u32 i = 0; i < self->slot_count; ++i) {
        UnkMusicSlot_0x38& slot = SlotAt(&self->slots, i);
        slot.field_0x30 = NewSlotData();
        self->slot_active.GrowAt(i) = 0;
    }
}

// An entry of the request array (+0xb8) as the flag setter below reads it.
struct UnkMusicEntryView {
    u8 pad_0x0[0xc];
    f32 field_0xc;  // passed to the sound manager
    u8 pad_0x10[0x14];
    bool flag;  // 0x24
    u8 pad_0x25[0x3];
    u64 handle;  // 0x28
    s32 active;  // 0x30
    u8 pad_0x34[0x2c];
};
static_assert(sizeof(UnkMusicEntryView) == 0x60, "UnkMusicEntryView layout");

// Sets the flag of request `index` when it is active and the flag changes, and tells the sound
// manager; returns whether it did.
bool fn_7100fd63b0(UnkMusicManager* self, u32 index, bool flag) {
    if (index < self->entries.count) {
        UnkMusicEntryView* entry = reinterpret_cast<UnkMusicEntryView*>(self->entries.data) + index;
        if (entry->active != 0 && entry->flag != flag) {
            u64 handle = entry->handle;
            entry->flag = flag;
            fn_7100108a98(g_unk_7101d4d820, handle, flag, entry->field_0xc);
            return true;
        }
    }
    return false;
}
