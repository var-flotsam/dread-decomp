// CChozoCommanderKiGrabAttack's constructor (unit 652): the base attack's constructor, the two
// listeners, the property list, the timing fields, the seven property entries (numbered 1 to 7) and
// two zeroed lists of 2D vectors.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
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
        vtable = g_unk_7101a22d48 + 2;
        field_0x8 = 0;
        field_0x10 = 0;
        owner = 0;
    }
};

// A property entry: its number, its value (empty at first) and a block its destructor clears.
struct UnkKiGrabEntry_l43399c {
    void** vtable;
    void* owner;
    u32 id;
    base::reflection::UnkReflValue value;  // 0x18
    u64 block[8];                          // 0x30

    void Init(u32 number) {
        owner = nullptr;
        id = number;
        value = base::reflection::refl_EmptyValue();
        vtable = g_unk_7101a35c40 + 2;
        for (u64& word : block)
            word = 0;
    }
};
static_assert(sizeof(UnkKiGrabEntry_l43399c) == 0x70, "entry size");

struct UnkKiGrabVec2_l43399c {
    f32 x;
    f32 y;
};

// A list of up to Capacity 2D vectors, and how many are used.
template <int Capacity>
struct UnkKiGrabPoints_l43399c {
    UnkKiGrabVec2_l43399c data[Capacity];
    u32 count;

    void Clear() {
        for (UnkKiGrabVec2_l43399c& point : data) {
            point.x = 0.0f;
            point.y = 0.0f;
        }
        count = 0;
    }
};

// The property list.
struct UnkKiGrabList_l43399c {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u32 count;

    void Init() {
        vtable = g_unk_7101a35cf0 + 2;
        field_0x8 = 0;
        field_0x10 = 0;
        field_0x18 = 0;
        count = 0;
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
    UnkKiGrabPoints_l43399c<12> points;  // 0x464
    f32 scale;                           // 0x4c8
    UnkKiGrabPoints_l43399c<3> extra;    // 0x4cc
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
    self->entries[0].Init(1);
    self->entries[1].Init(2);
    self->entries[2].Init(3);
    self->entries[3].Init(4);
    self->entries[4].Init(5);
    self->entries[5].Init(6);
    self->entries[6].Init(7);
    self->field_0x460 = false;
    self->field_0x461 = false;
    self->points.Clear();
    self->scale = 1.0f;
    self->extra.Clear();
}
