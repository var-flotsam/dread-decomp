// CGoliathXBurstProjectionBombMovement's unit (tools/tu_map.py unit 840): its constructor: the bomb
// movement's base constructor, the vtable, three arrays (flags 0xf), the cleared effect model arrays
// and fields, then the object's own slot 3 (vf_0x18).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

extern char g_unk_7101a4bd48[];  // the class's vtable
struct UnkBombMovement;
void CBombMovement_Construct(UnkBombMovement* self);

// A 2D position and whether it is set.
struct UnkGoliathBombSpot_l58c634 {
    f32 x;
    f32 y;
    bool set;
};

// The start of an array: its elements, their count and the capacity.
struct UnkGoliathBombArrayHead_l58c634 {
    void* data;
    u32 count;
    u32 capacity;

    void Clear() {
        data = nullptr;
        count = 0;
        capacity = 0;
    }
};

struct UnkGoliathBomb_l58c634 {
    void** vtable;
    u8 pad_0x8[0x4b0];
    void* field_0x4b8_data;
    u64 field_0x4b8_count;
    u32 field_0x4b8_step;
    bool field_0x4b8_grow;
    u32 field_0x4b8_flags;
    base::IAllocator* field_0x4b8_allocator;
    u8 pad_0x4e0[0x8];
    bool field_0x4e8;
    u8 pad_0x4e9[3];
    UnkGoliathBombSpot_l58c634 spot;  // 0x4ec
    u8 pad_0x4f8[0x18];
    void* field_0x510;
    u32 field_0x518;
    u8 pad_0x51c[0x4];
    void* models[0x100];  // 0x520
    UnkGoliathBombArrayHead_l58c634 field_0xd20;
    u32 field_0xd20_step;
    bool field_0xd20_grow;
    u32 field_0xd20_flags;
    u8 pad_0xd3c[4];
    base::IAllocator* field_0xd20_allocator;
    void* field_0xd48_data;
    u64 field_0xd48_count;
    u32 field_0xd48_step;
    bool field_0xd48_grow;
    u32 field_0xd48_flags;
    u8 pad_0xd64[4];
    base::IAllocator* field_0xd48_allocator;
    u64 field_0xd70;
    u64 field_0xd78;
    u64 field_0xd80;
    f32 field_0xd88;
    bool field_0xd8c;
    bool field_0xd8d;
    bool field_0xd8e;
    bool field_0xd8f;
    u64 field_0xd90;
    u64 field_0xd98;
    u64 field_0xda0;
    u8 pad_0xda8;
    bool field_0xda9;
    u8 pad_0xdaa[0x2];
    f32 field_0xdac[2];
    f32 field_0xdb4[2];
};
static_assert(__builtin_offsetof(UnkGoliathBomb_l58c634, field_0xd20) == 0xd20, "layout");
static_assert(__builtin_offsetof(UnkGoliathBomb_l58c634, field_0xda9) == 0xda9, "layout");
static_assert(__builtin_offsetof(UnkGoliathBomb_l58c634, field_0xdb4) == 0xdb4, "layout");

void fn_710058c634(UnkGoliathBomb_l58c634* self) {
    CBombMovement_Construct(reinterpret_cast<UnkBombMovement*>(self));
    self->vtable = reinterpret_cast<void**>(g_unk_7101a4bd48 + 0x10);
    self->field_0x4b8_data = nullptr;
    self->field_0x4b8_count = 0;
    self->field_0x4b8_step = 10;
    self->field_0x4b8_grow = true;
    self->field_0x4b8_flags = 0xf;
    self->field_0x4b8_allocator = GetDefaultAllocator();
    self->field_0x4e8 = false;
    self->spot.x = 0.0f;
    self->spot.y = 0.0f;
    self->spot.set = false;
    self->field_0x510 = nullptr;
    self->field_0x518 = 0;
    self->field_0xd20.Clear();
    self->field_0xd20_step = 10;
    self->field_0xd20_grow = true;
    self->field_0xd20_flags = 0xf;
    self->field_0xd20_allocator = GetDefaultAllocator();
    self->field_0xd48_data = nullptr;
    self->field_0xd48_count = 0;
    self->field_0xd48_step = 10;
    self->field_0xd48_grow = true;
    self->field_0xd48_flags = 0xf;
    self->field_0xd48_allocator = GetDefaultAllocator();
    self->field_0xd70 = 0;
    self->field_0xd78 = 0;
    self->field_0xd80 = 0;
    self->field_0xd88 = 80.0f;
    self->field_0xd8c = false;
    self->field_0xd8d = false;
    self->field_0xd8e = false;
    self->field_0xd8f = true;
    self->field_0xd90 = 0;
    self->field_0xd98 = 0;
    self->field_0xda0 = 0;
    self->field_0xda9 = false;
    self->field_0xdac[0] = 3.4028235e38f;
    self->field_0xdac[1] = 3.4028235e38f;
    self->field_0xdb4[0] = -3.4028235e38f;
    self->field_0xdb4[1] = -3.4028235e38f;
    for (void*& model : self->models)
        model = nullptr;
    reinterpret_cast<void (*)(UnkGoliathBomb_l58c634*)>(self->vtable[3])(self);
}
