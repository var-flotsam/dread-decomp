// CCharClassMushroomPlatformComponent's unit: the component's constructor: the base, two copies of a default
// 2D value, an empty bounding box, a member object, four value holders and a listener bound to this object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCharClassMushroomPlatformComponent.h"
#include "game/CLifeComponent.h"
#include "types.h"

extern void* g_unk_7101a7c3f8[];

struct UnkMushroomMember_l88ccd8 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u32 field_0x20;
};

struct UnkMushroomDelegate_l88ccd8 {
    void* object;
    void (*function)();
};

// A value holder: its number, a value with its type, and three delegates.
struct UnkMushroomValueHolder_l88ccd8 {
    void** vtable;
    void* owner;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkMushroomDelegate_l88ccd8 field_0x30;
    UnkMushroomDelegate_l88ccd8 field_0x40;
    UnkMushroomDelegate_l88ccd8 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkMushroomValueHolder_l88ccd8) == 0x70, "holder size");

struct UnkMushroomListener_l88ccd8 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u64 field_0x20;
    UnkMushroomSmA5_b61* object;
    bool (*callback)(UnkMushroomSmA5_b61* object, const u8* message);
};

struct UnkMushroomPlatform_l88ccd8 {
    void** vtable;
    u8 pad_0x8[0x238];
    base::math::CVector2D field_0x240;
    base::math::CVector2D field_0x248;
    base::math::CVector2D box_min;     // 0x250
    base::math::CVector2D box_max;     // 0x258
    UnkMushroomMember_l88ccd8 member;  // 0x260
    u8 pad_0x288[0x7c];
    s32 field_0x304;
    u16 field_0x308;
    UnkMushroomValueHolder_l88ccd8 holders_a[2];  // 0x310
    u64 field_0x3f0;
    UnkMushroomValueHolder_l88ccd8 holder_c;  // 0x3f8
    u64 field_0x468;
    UnkMushroomValueHolder_l88ccd8 holder_d;  // 0x470
    u64 field_0x4e0;
    UnkMushroomListener_l88ccd8 listener;  // 0x4e8
    u64 field_0x520;
    bool field_0x528;
};
static_assert(__builtin_offsetof(UnkMushroomPlatform_l88ccd8, member) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkMushroomPlatform_l88ccd8, field_0x304) == 0x304, "layout");
static_assert(__builtin_offsetof(UnkMushroomPlatform_l88ccd8, holders_a) == 0x310, "layout");
static_assert(__builtin_offsetof(UnkMushroomPlatform_l88ccd8, holder_d) == 0x470, "layout");
static_assert(__builtin_offsetof(UnkMushroomPlatform_l88ccd8, listener) == 0x4e8, "layout");
static_assert(__builtin_offsetof(UnkMushroomPlatform_l88ccd8, field_0x528) == 0x528, "layout");

static inline void InitHolder(UnkMushroomValueHolder_l88ccd8* holder, u32 id) {
    holder->owner = nullptr;
    holder->id = id;
    holder->field_0x18 = 0;
    holder->field_0x20 = 0;
    holder->field_0x28 = 2;
    holder->field_0x2c = 1;
    holder->vtable = g_unk_7101a7c3f8 + 2;
    holder->field_0x30 = {nullptr, nullptr};
    holder->field_0x40 = {nullptr, nullptr};
    holder->field_0x50 = {nullptr, nullptr};
    holder->field_0x60 = 0;
    holder->field_0x68 = 0;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710088ccd8(UnkMushroomPlatform_l88ccd8* self) {
    fn_710115f7bc(self);
    self->vtable = g_unk_7101a7c210 + 2;

    self->field_0x240.x = g_unk_7101647778.x;
    self->field_0x240.y = g_unk_7101647778.y;
    self->field_0x248.x = g_unk_7101647778.x;
    self->field_0x248.y = g_unk_7101647778.y;
    self->box_min = {3.4028235e38f, 3.4028235e38f};
    self->box_max = {-3.4028235e38f, -3.4028235e38f};

    UnkMushroomMember_l88ccd8& member = self->member;
    member.field_0x8 = 0;
    member.field_0x10 = 0;
    member.field_0x18 = 0;
    member.field_0x20 = 0;
    member.vtable = g_unk_7101a7c4a8 + 2;

    self->field_0x304 = 0x7fffffff;
    self->field_0x308 = 0;
    InitHolder(&self->holders_a[0], 1);
    InitHolder(&self->holders_a[1], 2);
    InitHolder(&self->holder_c, 3);
    InitHolder(&self->holder_d, 4);
    self->field_0x4e0 = 0;

    UnkMushroomListener_l88ccd8& listener = self->listener;
    listener.vtable = reinterpret_cast<void**>(g_unk_7101a22d48) + 2;
    listener.field_0x8 = 0;
    listener.field_0x10 = 0;
    listener.field_0x18 = 0;
    listener.field_0x20 = 0;
    listener.object = reinterpret_cast<UnkMushroomSmA5_b61*>(self);
    listener.callback = fn_710088cea8;
    self->field_0x528 = false;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
