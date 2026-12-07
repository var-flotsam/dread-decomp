// CGoliathXBurstProjectionBombMovement's unit (tools/tu_map.py unit 840): its constructor: the bomb
// movement's base constructor, the vtable, three arrays (flags 0xf), the cleared effect model arrays
// and fields, then the object's own slot 3 (vf_0x18). Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CBombMovement.h"
#include "types.h"

extern char g_unk_7101a4bd48[];  // the class's vtable
struct UnkBombMovement;
void CBombMovement_Construct(UnkBombMovement* self);

struct UnkGoliathBombCtor_l58c634 {
    char* vtable;
    u8 pad_0x8[0x4b0];
    void* field_0x4b8_data;
    u64 field_0x4b8_count;
    u32 field_0x4b8_step;
    bool field_0x4b8_grow;
    u32 field_0x4b8_flags;
    base::IAllocator* field_0x4b8_allocator;
    u8 pad_0x4e0[0x8];
    bool field_0x4e8;
    u32 field_0x4ec[2];
    bool field_0x4f4;
    u8 pad_0x4f5[0x1b];
    void* field_0x510;
    u32 field_0x518;
    u8 pad_0x51c[0x4];
    u8 models[0x800];  // 0x520
    void* field_0xd20_data;
    u64 field_0xd20_count;
    u32 field_0xd20_step;
    bool field_0xd20_grow;
    u32 field_0xd20_flags;
    base::IAllocator* field_0xd20_allocator;
    void* field_0xd48_data;
    u64 field_0xd48_count;
    u32 field_0xd48_step;
    bool field_0xd48_grow;
    u32 field_0xd48_flags;
    base::IAllocator* field_0xd48_allocator;
    u64 field_0xd70;
    u64 field_0xd78;
    u64 field_0xd80;
    f32 field_0xd88;
    u32 field_0xd8c;
    u64 field_0xd90;
    u64 field_0xd98;
    u64 field_0xda0;
    bool field_0xda9;
    u8 pad_0xdaa[0x2];
    f32 field_0xdac[2];
    f32 field_0xdb4[2];
};
static_assert(__builtin_offsetof(UnkGoliathBombCtor_l58c634, field_0x4b8_data) == 0x4b8, "layout");
static_assert(__builtin_offsetof(UnkGoliathBombCtor_l58c634, models) == 0x520, "layout");
static_assert(__builtin_offsetof(UnkGoliathBombCtor_l58c634, field_0xd20_data) == 0xd20, "layout");
static_assert(__builtin_offsetof(UnkGoliathBombCtor_l58c634, field_0xd48_data) == 0xd48, "layout");
static_assert(__builtin_offsetof(UnkGoliathBombCtor_l58c634, field_0xdb4) == 0xdb4, "layout");

void fn_710058c634(UnkGoliathBombCtor_l58c634* self) {
    CBombMovement_Construct(reinterpret_cast<UnkBombMovement*>(self));
    self->field_0x4b8_data = nullptr;
    self->vtable = g_unk_7101a4bd48 + 0x10;
    self->field_0x4b8_grow = true;
    self->field_0x4b8_count = 0;
    self->field_0x4b8_step = 10;
    self->field_0x4b8_flags = 0xf;
    self->field_0x4b8_allocator = GetDefaultAllocator();
    self->field_0x4e8 = false;
    self->field_0x510 = nullptr;
    self->field_0x518 = 0;
    self->field_0xd20_data = nullptr;
    self->field_0xd20_count = 0;
    self->field_0x4ec[0] = 0;
    self->field_0x4ec[1] = 0;
    self->field_0x4f4 = false;
    self->field_0xd20_step = 10;
    self->field_0xd20_grow = true;
    self->field_0xd20_flags = 0xf;
    self->field_0xd20_allocator = GetDefaultAllocator();
    self->field_0xd48_count = 0;
    self->field_0xd48_data = nullptr;
    self->field_0xd48_step = 10;
    self->field_0xd48_grow = true;
    self->field_0xd48_flags = 0xf;
    self->field_0xd48_allocator = GetDefaultAllocator();
    self->field_0xd88 = 80.0f;
    self->field_0xd8c = 0x1000000;
    self->field_0xd70 = 0;
    self->field_0xd78 = 0;
    self->field_0xd80 = 0;
    self->field_0xda9 = false;
    self->field_0xd90 = 0;
    self->field_0xd98 = 0;
    self->field_0xda0 = 0;
    self->field_0xdac[0] = 3.4028235e38f;
    self->field_0xdac[1] = 3.4028235e38f;
    self->field_0xdb4[0] = -3.4028235e38f;
    self->field_0xdb4[1] = -3.4028235e38f;
    __builtin_memset(self->models, 0, sizeof(self->models));
    reinterpret_cast<void (*)(UnkGoliathBombCtor_l58c634*)>(reinterpret_cast<void**>(self->vtable)[3])(self);
}
