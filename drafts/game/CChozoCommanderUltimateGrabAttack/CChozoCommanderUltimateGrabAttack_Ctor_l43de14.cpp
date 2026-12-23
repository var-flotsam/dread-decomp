// CChozoCommanderUltimateGrabAttack's constructor: CAttack's part, the two listeners, the property
// list, the timing fields, the twelve property entries and the trailing points. Names and layouts
// are placeholders.
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityGhostAura.h"
#include "types.h"

extern void* g_unk_7101a362b0[];  // the class's vtable
extern void* g_unk_7101a363f8[];  // the entries' vtable
extern void* g_unk_7101a364a8[];  // the property list's vtable

void fn_7100426700(void* self);  // the base attack's constructor

struct UnkUltimateGrabListener_43de14 {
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

// The property list; its capacity sits at its end.
struct UnkUltimateGrabList_43de14 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u32 count;
    u8 pad_0x24[0x80];
    u32 capacity;  // 0xa4

    void Init() {
        vtable = g_unk_7101a364a8 + 2;
        field_0x8 = 0;
        field_0x10 = 0;
        field_0x18 = 0;
        count = 0;
        capacity = 0x7fffffff;
    }
};

struct UnkUltimateGrabEntry_43de14 {
    void** vtable;
    u64 field_0x8;
    u32 index;
    u32 pad_0x14;
    base::reflection::UnkReflValue value;
    u64 block[8];

    void Init(u32 i) {
        field_0x8 = 0;
        index = i;
        value.data = nullptr;
        value.type = nullptr;
        value.kind = 2;
        value.by_reference = 1;
        vtable = g_unk_7101a363f8 + 2;
        for (int k = 0; k < 8; k++)
            block[k] = 0;
    }
};

struct UnkUltimateGrabPoint_43de14 {
    f32 x;
    f32 y;

    UnkUltimateGrabPoint_43de14() : x(0.0f), y(0.0f) {}
};

struct UnkUltimateGrabPoints_43de14 {
    u16 field_0x0;
    UnkUltimateGrabPoint_43de14 points[12];  // 0x4
    u32 point_count;                         // 0x64
    f32 scale;                               // 0x68
    UnkUltimateGrabPoint_43de14 extra[3];    // 0x6c
    u32 extra_count;                         // 0x84

    UnkUltimateGrabPoints_43de14()
        : field_0x0(0), point_count(0), scale(1.0f), extra_count(0) {}
};

struct UnkUltimateGrab_43de14 {
    void** vtable;
    u8 pad_0x8[0x40];
    UnkUltimateGrabListener_43de14 listener_a;  // 0x48
    UnkUltimateGrabListener_43de14 listener_b;  // 0x68
    UnkUltimateGrabList_43de14 list;            // 0x88
    u16 field_0x130;
    u8 pad_0x132[0xe];
    f32 field_0x140;
    f32 field_0x144;
    f32 field_0x148;
    f32 field_0x14c;
    UnkUltimateGrabEntry_43de14 entries[12];  // 0x150
    UnkUltimateGrabPoints_43de14 tail;        // 0x690
};
static_assert(__builtin_offsetof(UnkUltimateGrab_43de14, field_0x130) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkUltimateGrab_43de14, entries) == 0x150, "layout");
static_assert(__builtin_offsetof(UnkUltimateGrab_43de14, tail) == 0x690, "layout");
static_assert(sizeof(UnkUltimateGrab_43de14) == 0x718, "layout");

void fn_710043de14(UnkUltimateGrab_43de14* self) {
    fn_7100426700(self);
    self->vtable = g_unk_7101a362b0 + 2;
    self->listener_a.Init();
    self->listener_b.Init();
    self->list.Init();
    self->field_0x130 = 0;
    self->field_0x140 = 0.0f;
    self->field_0x144 = -1.0f;
    self->field_0x148 = -1.0f;
    self->field_0x14c = -1.0f;
    for (int i = 0; i < 12; i++)
        self->entries[i].Init(i + 1);
    new (&self->tail) UnkUltimateGrabPoints_43de14();
}
