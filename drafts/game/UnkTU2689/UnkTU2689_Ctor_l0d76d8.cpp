// UnkTU2689 (CPlayerMovement's unit): the player movement constructor: the movement base, the vtable,
// a sub-object, the speed limits, three engine arrays and the "PlayerMovement" input map.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

extern void* g_unk_7101cb0c98[];

struct UnkInputMap_l8717d4;
void fn_7100975d8c(void* self);
char* fn_710006c100(char* p0);
void fn_71008717d4(UnkInputMap_l8717d4* self, const char* key);

struct UnkVec3_l0d76d8 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkVec3Pair_l0d76d8 {
    UnkVec3_l0d76d8 a;
    UnkVec3_l0d76d8 b;
};

struct UnkBytes_l0d76d8 {
    u8 data[13];
};

constexpr f32 kMaxFloat_l0d76d8 = 3.4028235e38f;

struct UnkPlayerMovement_l0d76d8 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkVec3_l0d76d8 field_0x40;
    u8 pad_0x4c[0xc];
    UnkVec3_l0d76d8 field_0x58;
    u8 pad_0x64[0x6e8 - 0x64];
    UnkBytes_l0d76d8 field_0x6e8;
    u64 field_0x6f8;
    bool field_0x700;
    u64 sub[0xb0 / 8];
    u32 field_0x7b8;
    u64 field_0x7c0;
    u32 field_0x7c8;
    UnkVec3Pair_l0d76d8 field_0x7cc;
    bool field_0x7e4;
    u64 field_0x7e8;
    u64 field_0x7f0;
    base::global::CRntVector<void*> list_0x7f8;
    u32 field_0x820;
    bool field_0x824;
    bool field_0x825;
    f32 field_0x828;
    f32 field_0x82c;
    f32 field_0x830;
    f32 field_0x834;
    u32 field_0x838;
    base::global::CRntVector<void*> list_0x840;
    base::global::CRntVector<void*> list_0x868;
    u32 field_0x890;
    u8 pad_0x894[0x1898 - 0x894];
    u64 field_0x1898;
    u32 field_0x18a0;
    bool field_0x18a4;
    u64 field_0x18a8;
    bool field_0x18b0;
    UnkVec3Pair_l0d76d8 field_0x18b4;
    f32 field_0x18cc;
    bool field_0x18d0;
    u64 input_map[2];
};

static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, sub) == 0x708, "sub");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, list_0x7f8) == 0x7f8, "list");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, field_0x890) == 0x890, "tail");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, field_0x18cc) == 0x18cc, "max");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, input_map) == 0x18d8, "map");

void fn_71010d76d8(UnkPlayerMovement_l0d76d8* self) {
    fn_7100975d8c(self);
    self->vtable = g_unk_7101cb0c98 + 2;
    self->field_0x6e8 = UnkBytes_l0d76d8{};
    self->field_0x6f8 = 0;
    self->field_0x700 = false;
    fn_710006c100(reinterpret_cast<char*>(self->sub));
    self->field_0x7b8 = 0;
    self->field_0x7c0 = 0;
    self->field_0x7c8 = 0;
    new (&self->field_0x7cc) UnkVec3Pair_l0d76d8{{500.0f, 1500.0f, 1000.0f}, {500.0f, 1500.0f, 1000.0f}};
    self->field_0x7e4 = false;
    self->field_0x7e8 = 0;
    self->field_0x7f0 = 0;
    new (&self->list_0x7f8) base::global::CRntVector<void*>(7);
    self->field_0x820 = 0;
    self->field_0x824 = false;
    self->field_0x825 = true;
    self->field_0x828 = kMaxFloat_l0d76d8;
    self->field_0x82c = kMaxFloat_l0d76d8;
    self->field_0x830 = -kMaxFloat_l0d76d8;
    self->field_0x834 = -kMaxFloat_l0d76d8;
    self->field_0x838 = 0;
    new (&self->list_0x840) base::global::CRntVector<void*>(0xf);
    new (&self->list_0x868) base::global::CRntVector<void*>(0xf);
    self->field_0x890 = 0;
    self->field_0x1898 = 0;
    self->field_0x18a0 = 0;
    self->field_0x18a4 = false;
    self->field_0x18a8 = 0;
    self->field_0x18b0 = false;
    new (&self->field_0x18b4) UnkVec3Pair_l0d76d8();
    self->field_0x18cc = kMaxFloat_l0d76d8;
    self->field_0x18d0 = false;
    fn_71008717d4(reinterpret_cast<UnkInputMap_l8717d4*>(self->input_map), "PlayerMovement");
    self->field_0x40 = {1.0f, 0.0f, 0.0f};
    self->field_0x58 = {1.0f, 0.0f, 0.0f};
}
