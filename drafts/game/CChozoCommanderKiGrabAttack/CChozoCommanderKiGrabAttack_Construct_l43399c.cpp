// CChozoCommanderKiGrabAttack's constructor (unit 652): the base attack's constructor, the two
// listeners, the property list, the timing fields, the seven property entries (numbered 1 to 7) and
// two zeroed lists of 2D vectors. Names and layouts are placeholders.
#include "game/CAbilityGhostAura.h"
#include "game/CChozoCommanderKiGrabAttack.h"
#include "types.h"

extern void* g_unk_7101a35c40[];  // the entries' vtable

void fn_7100426700(void* self);  // the base attack's constructor

struct UnkKiGrabListener_l43399c {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 owner;

    void Init() {
        field_0x10 = 0;
        owner = 0;
        vtable = g_unk_7101a22d48 + 2;
        field_0x8 = 0;
    }
};

struct UnkKiGrabDelegate_l43399c {
    void* object;
    void (*function)();
};

// A value holder: its number, a value with its type, and three delegates.
struct UnkKiGrabEntry_l43399c {
    void** vtable;
    void* owner;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkKiGrabDelegate_l43399c field_0x30;
    UnkKiGrabDelegate_l43399c field_0x40;
    UnkKiGrabDelegate_l43399c field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkKiGrabEntry_l43399c) == 0x70, "entry size");

static inline void InitEntry(UnkKiGrabEntry_l43399c* entry, u32 id) {
    entry->owner = nullptr;
    entry->id = id;
    entry->field_0x18 = 0;
    entry->field_0x20 = 0;
    entry->field_0x28 = 2;
    entry->field_0x2c = 1;
    entry->vtable = g_unk_7101a35c40 + 2;
    entry->field_0x30 = {nullptr, nullptr};
    entry->field_0x40 = {nullptr, nullptr};
    entry->field_0x50 = {nullptr, nullptr};
    entry->field_0x60 = 0;
    entry->field_0x68 = 0;
}

struct UnkKiGrabVec2_l43399c {
    f32 x;
    f32 y;
};

// The property list.
struct UnkKiGrabList_l43399c {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u32 count;

    void Init() {
        count = 0;
        field_0x10 = 0;
        field_0x18 = 0;
        vtable = g_unk_7101a35cf0 + 2;
        field_0x8 = 0;
    }
};

struct UnkKiGrab_l43399c {
    void** vtable;
    u8 pad_0x8[0x40];
    UnkKiGrabListener_l43399c listener_a;  // 0x48
    UnkKiGrabListener_l43399c listener_b;  // 0x68
    UnkKiGrabList_l43399c list;            // 0x88
    u8 pad_0xb0[0x7c];
    u32 limit;  // 0x12c
    bool field_0x130;
    bool field_0x131;
    u8 pad_0x132[0xe];
    f32 field_0x140;
    f32 field_0x144;
    f32 field_0x148;
    f32 field_0x14c;
    UnkKiGrabEntry_l43399c entries[7];  // 0x150
    bool field_0x460;
    bool field_0x461;
    u8 pad_0x462[2];
    UnkKiGrabVec2_l43399c points[12];  // 0x464
    u32 point_count;                   // 0x4c4
    f32 scale;                         // 0x4c8
    UnkKiGrabVec2_l43399c extra[3];    // 0x4cc
    u32 extra_count;                   // 0x4e4
};
static_assert(__builtin_offsetof(UnkKiGrab_l43399c, field_0x130) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkKiGrab_l43399c, entries) == 0x150, "layout");
static_assert(__builtin_offsetof(UnkKiGrab_l43399c, field_0x460) == 0x460, "layout");
static_assert(__builtin_offsetof(UnkKiGrab_l43399c, scale) == 0x4c8, "layout");

void fn_710043399c(UnkKiGrab_l43399c* self) {
    fn_7100426700(self);
    self->vtable = g_unk_7101a35b28 + 2;
    self->listener_a.Init();
    self->listener_b.Init();
    self->list.Init();
    self->limit = 0x7fffffff;
    self->field_0x130 = false;
    self->field_0x131 = false;
    self->field_0x140 = 0.0f;
    self->field_0x144 = -1.0f;
    self->field_0x148 = -1.0f;
    self->field_0x14c = -1.0f;
    InitEntry(&self->entries[0], 1);
    InitEntry(&self->entries[1], 2);
    InitEntry(&self->entries[2], 3);
    InitEntry(&self->entries[3], 4);
    InitEntry(&self->entries[4], 5);
    InitEntry(&self->entries[5], 6);
    InitEntry(&self->entries[6], 7);
    self->field_0x460 = false;
    self->field_0x461 = false;
    for (int i = 0; i < 12; i++)
        self->points[i] = {0.0f, 0.0f};
    self->point_count = 0;
    self->scale = 1.0f;
    for (int i = 0; i < 3; i++)
        self->extra[i] = {0.0f, 0.0f};
    self->extra_count = 0;
}
