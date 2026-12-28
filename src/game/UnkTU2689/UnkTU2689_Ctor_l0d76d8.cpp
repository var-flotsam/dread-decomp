// UnkTU2689 (CPlayerMovement's unit): the player movement's constructor: the movement base, the vtable,
// a sub-object, the speed limits, three engine arrays and the "PlayerMovement" input map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

extern void* g_unk_7101cb0c98[];

struct UnkCharacterMovement_l975d8c;
struct UnkInputMap_l8717d4;
void fn_7100975d8c(UnkCharacterMovement_l975d8c* self);
char* fn_710006c100(char* p0);
void fn_71008717d4(UnkInputMap_l8717d4* self, const char* key);

constexpr f32 kMaxFloat_l0d76d8 = 3.4028235e38f;

// A vector and, in the last byte, whether it is set.
struct UnkVectorSlot_l0d76d8 {
    u8 data[13];
};

// A state and its vector.
struct UnkState_l0d76d8 {
    u32 state;
    u32 field_0x4;  // left unset
    CVector3D vector;

    UnkState_l0d76d8() : vector() { state = 0; }
};

struct UnkPlayerMovement_l0d76d8 {
    void** vtable;
    u8 pad_0x8[0x38];
    CVector3D field_0x40;
    u8 pad_0x4c[0xc];
    CVector3D field_0x58;
    u8 pad_0x64[0x6e8 - 0x64];
    UnkVectorSlot_l0d76d8 field_0x6e8;
    void* field_0x6f8;
    bool field_0x700;
    u64 sub[0xb0 / 8];  // 0x708
    UnkState_l0d76d8 state;  // 0x7b8
    // The speed limits: the current ones, then the defaults.
    f32 speed_x;           // 0x7cc
    f32 speed_y;           // 0x7d0
    f32 speed_z;           // 0x7d4
    f32 default_speed_x;   // 0x7d8
    f32 default_speed_y;   // 0x7dc
    f32 default_speed_z;   // 0x7e0
    bool field_0x7e4;
    void* field_0x7e8;
    void* field_0x7f0;
    base::global::CRntVector<void*> list_0x7f8;
    u32 field_0x820;
    bool field_0x824;
    bool field_0x825;
    CVector2D min;  // 0x828
    CVector2D max;  // 0x830
    u32 field_0x838;
    // Two more engine arrays (base::global::CRntVector), field by field: data, count, capacity, growth
    // step, whether an access may grow it, allocation flags and allocator.
    void* field_0x840;
    u32 field_0x848;
    u32 field_0x84c;
    u32 field_0x850;
    bool field_0x854;
    u32 field_0x858;
    base::IAllocator* field_0x860;
    void* field_0x868;
    u32 field_0x870;
    u32 field_0x874;
    u32 field_0x878;
    bool field_0x87c;
    u32 field_0x880;
    base::IAllocator* field_0x888;
    u32 field_0x890;
    u8 pad_0x894[0x1898 - 0x894];
    void* field_0x1898;
    f32 field_0x18a0;
    bool holding;  // 0x18a4
    f32 field_0x18a8;
    f32 field_0x18ac;
    bool held;  // 0x18b0
    CVector3D field_0x18b4;
    CVector3D field_0x18c0;
    f32 field_0x18cc;
    bool field_0x18d0;
    u64 input_map[2];  // 0x18d8
};

static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, sub) == 0x708, "sub");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, speed_x) == 0x7cc, "speeds");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, list_0x7f8) == 0x7f8, "list");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, field_0x890) == 0x890, "tail");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, field_0x18cc) == 0x18cc, "max");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0d76d8, input_map) == 0x18d8, "map");

void fn_71010d76d8(UnkPlayerMovement_l0d76d8* self) {
    // The base constructor: the player movement begins with the character movement's layout.
    fn_7100975d8c(reinterpret_cast<UnkCharacterMovement_l975d8c*>(self));
    self->vtable = g_unk_7101cb0c98 + 2;
    new (&self->field_0x6e8) UnkVectorSlot_l0d76d8();
    self->field_0x6f8 = nullptr;
    self->field_0x700 = false;
    fn_710006c100(reinterpret_cast<char*>(self->sub));
    new (&self->state) UnkState_l0d76d8;
    self->speed_x = 500.0f;
    self->speed_y = 1500.0f;
    self->speed_z = 1000.0f;
    self->default_speed_x = 500.0f;
    self->default_speed_y = 1500.0f;
    self->default_speed_z = 1000.0f;
    self->field_0x7e4 = false;
    self->field_0x7e8 = nullptr;
    self->field_0x7f0 = nullptr;
    new (&self->list_0x7f8) base::global::CRntVector<void*>(7);
    self->field_0x820 = 0;
    self->field_0x824 = false;
    self->field_0x825 = true;
    self->min = {kMaxFloat_l0d76d8, kMaxFloat_l0d76d8};
    self->max = {-kMaxFloat_l0d76d8, -kMaxFloat_l0d76d8};
    self->field_0x838 = 0;
    self->field_0x840 = nullptr;
    self->field_0x848 = 0;
    self->field_0x84c = 0;
    self->field_0x850 = 10;
    self->field_0x854 = true;
    self->field_0x858 = 0xf;
    self->field_0x860 = GetDefaultAllocator();
    self->field_0x868 = nullptr;
    self->field_0x870 = 0;
    self->field_0x874 = 0;
    self->field_0x878 = 10;
    self->field_0x87c = true;
    self->field_0x880 = 0xf;
    self->field_0x888 = GetDefaultAllocator();
    self->field_0x890 = 0;
    self->field_0x1898 = nullptr;
    self->field_0x18a0 = 0.0f;
    self->holding = false;
    self->field_0x18a8 = 0.0f;
    self->field_0x18ac = 0.0f;
    self->held = false;
    self->field_0x18b4 = {0.0f, 0.0f, 0.0f};
    self->field_0x18c0 = {0.0f, 0.0f, 0.0f};
    self->field_0x18cc = kMaxFloat_l0d76d8;
    self->field_0x18d0 = false;
    fn_71008717d4(reinterpret_cast<UnkInputMap_l8717d4*>(self->input_map), "PlayerMovement");
    self->field_0x40 = {1.0f, 0.0f, 0.0f};
    self->field_0x58 = {1.0f, 0.0f, 0.0f};
}
