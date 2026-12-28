// CDemolitionBlockLifeComponent (unit 1374): the constructor. After the life component's constructor it
// sets the vtable, three id records, three cleared slots, two listeners, a link and three vectors.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CDemolitionBlockLifeComponent.h"
#include "game/CGameLink.h"
#include "game/CLifeComponent.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "types.h"

using base::global::CRntVector;
using base::global::StringPool;
using base::global::StringPoolEntry;

struct CActor;

void fn_71008c8ca8(void* self);

// A string id copied from a global id, its count incremented unless it is the pool's empty string.
struct UnkDemolitionId_l8c4b74 {
    StringPoolEntry* data;

    UnkDemolitionId_l8c4b74(const base::global::StrIdBase& other, StringPool* const& pool) : data(other.data) {
        if (&pool->empty != data)
            ++data->ref_count;
    }
    UnkDemolitionId_l8c4b74(const base::global::FilePathStrIdBase& other, StringPool* const& pool)
        : data(other.data) {
        if (&pool->empty != data)
            ++data->ref_count;
    }
};

// A name and a file path, both empty, and a cleared word.
struct UnkDemolitionRecord_l8c4b74 {
    UnkDemolitionId_l8c4b74 name;
    UnkDemolitionId_l8c4b74 path;
    u64 field_0x10;

    UnkDemolitionRecord_l8c4b74()
        : name(base::global::CStrId::Empty(), g_string_pool), path(g_empty_file_path_id, g_file_path_pool),
          field_0x10(0) {}
};

// A cleared value and an index that starts out invalid.
struct UnkDemolitionSlot_l8c4b74 {
    u64 field_0x0;
    s64 index;

    UnkDemolitionSlot_l8c4b74() : field_0x0(0), index(-1) {}
};

// Eight cleared words and a mode.
struct UnkDemolitionBlock_l8c4b74 {
    u64 values[8];
    u32 mode;

    UnkDemolitionBlock_l8c4b74() : values(), mode(2) {}
};

struct UnkDemolitionBlockLifeComponent_l8c4b74 {
    void* vtable;
    u8 pad_0x8[0x238];
    u32 field_0x240;
    u64 field_0x248;
    u64 field_0x250;
    u8 field_0x258[0x40];
    UnkDemolitionRecord_l8c4b74 records[3];  // 0x298
    UnkDemolitionSlot_l8c4b74 slots[3];      // 0x2e0
    void* listener_vtable_;                   // 0x310
    u64 field_0x318;
    u64 field_0x320;
    u64 field_0x328;
    void* ghost_listener_vtable_;             // 0x330
    u64 field_0x338;
    u64 field_0x340;
    u64 field_0x348;
    u64 field_0x350;
    u32 field_0x358;
    UnkDemolitionBlock_l8c4b74 block;        // 0x360
    CGameLink<CActor> link;                  // 0x3a8
    CRntVector<void*> lists[3];              // 0x3e8
    bool field_0x460;
};
static_assert(__builtin_offsetof(UnkDemolitionBlockLifeComponent_l8c4b74, records) == 0x298, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlockLifeComponent_l8c4b74, slots) == 0x2e0, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlockLifeComponent_l8c4b74, block) == 0x360, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlockLifeComponent_l8c4b74, link) == 0x3a8, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlockLifeComponent_l8c4b74, lists) == 0x3e8, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlockLifeComponent_l8c4b74, field_0x460) == 0x460, "layout");

void fn_71008c4b74(UnkDemolitionBlockLifeComponent_l8c4b74* self) {
    fn_710115f7bc(self);
    self->vtable = g_unk_7101a7e3c8 + 2;
    self->field_0x240 = 0;
    self->field_0x248 = 0;
    self->field_0x250 = 0;
    fn_71008c8ca8(self->field_0x258);
    new (&self->records[0]) UnkDemolitionRecord_l8c4b74();
    new (&self->records[1]) UnkDemolitionRecord_l8c4b74();
    new (&self->records[2]) UnkDemolitionRecord_l8c4b74();
    new (&self->slots[0]) UnkDemolitionSlot_l8c4b74();
    new (&self->slots[1]) UnkDemolitionSlot_l8c4b74();
    new (&self->slots[2]) UnkDemolitionSlot_l8c4b74();
    self->listener_vtable_ = g_unk_7101a77000 + 2;
    self->field_0x318 = 0;
    self->field_0x320 = 0;
    self->field_0x328 = 0;
    self->ghost_listener_vtable_ = g_unk_7101a22d48 + 2;
    self->field_0x338 = 0;
    self->field_0x340 = 0;
    self->field_0x348 = 0;
    self->field_0x350 = 0;
    self->field_0x358 = 1;
    new (&self->block) UnkDemolitionBlock_l8c4b74();
    new (&self->link) CGameLink<CActor>;
    self->link.state = 0;
    self->link.handle.ptr = nullptr;
    new (&self->lists[0]) CRntVector<void*>(0xf);
    new (&self->lists[1]) CRntVector<void*>(0xf);
    new (&self->lists[2]) CRntVector<void*>(0xf);
    self->field_0x460 = false;
}
