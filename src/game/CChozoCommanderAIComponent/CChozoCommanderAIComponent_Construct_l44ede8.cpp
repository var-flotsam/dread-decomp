// CChozoCommanderAIComponent's unit: the constructor. The boss base, the vtable, the sixteen attack parts, the
// bounds, the callback lists, the listeners and the navigation links.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkHypersparkAttack_b46a1;
struct UnkZeroLaserGroundedAttack_b67a2;
struct UnkKiGrab_l430124;
struct UnkUltimateGrab_43de14;

char* fn_710043b5e0(char* p0);
void fn_7100435114(char* p0);
void fn_710043a338(char* p0);
void fn_71004389a0(char* p0);
void fn_7100427a90(char* p0);
void fn_710042e62c(char* p0);
void fn_7100437488(char* p0);
void fn_7100425060(char* p0);
char* fn_7100443abc(char* p0);
void fn_7100428738(char* p0);
void fn_710042c930(UnkHypersparkAttack_b46a1* self);
void fn_710042ab48(char* p0);
void fn_71004466d0(UnkZeroLaserGroundedAttack_b67a2* self);
char* fn_710042c160(char* p0);
void fn_710043de14(UnkUltimateGrab_43de14* self);
void fn_7100430124(UnkKiGrab_l430124* self);
u32 fn_7100456760(char* p0, char* p1);
u32 fn_7100456778(char* p0);
u32 fn_71004567c4(char* p0, char* p1);

struct UnkChozoCallbackSetBase_l44ede8 {
    void** vtable;
    OwnedErasedValueVector callables;
    u32 field_0x30;

    UnkChozoCallbackSetBase_l44ede8() : vtable(g_unk_7101a20998 + 2), field_0x30(0) {}
};

struct UnkChozoCallbackSet_l44ede8 : UnkChozoCallbackSetBase_l44ede8 {
    void* owner;

    explicit UnkChozoCallbackSet_l44ede8(void** derived_vtable) {
        vtable = derived_vtable + 2;
        owner = nullptr;
    }
};
static_assert(sizeof(UnkChozoCallbackSet_l44ede8) == 0x40, "layout");

struct UnkChozoFlaggedCallbackSet_l44ede8 : UnkChozoCallbackSetBase_l44ede8 {
    void* owner;
    u16 field_0x40;

    UnkChozoFlaggedCallbackSet_l44ede8() {
        vtable = g_unk_7101a20950 + 2;
        owner = nullptr;
        field_0x40 = 0x100;
    }
};
static_assert(sizeof(UnkChozoFlaggedCallbackSet_l44ede8) == 0x48, "layout");

struct UnkChozoNavLink_l44ede8 {
    void* list;
    UnkCallback_kr callback;

    explicit UnkChozoNavLink_l44ede8(const UnkCallback_kr& callback) : list(nullptr), callback(callback) {}
};

struct UnkChozoListener_l44ede8 {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* link;

    UnkChozoListener_l44ede8() : vtable(g_unk_7101a22d48 + 2), field_0x8(nullptr), field_0x10(nullptr), link(nullptr) {}
};

struct UnkChozoListenerB_l44ede8 {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* field_0x18;
    void* field_0x20;
    void* field_0x28;

    UnkChozoListenerB_l44ede8()
        : vtable(g_unk_7101a22d48 + 2), field_0x8(nullptr), field_0x10(nullptr), field_0x18(nullptr),
          field_0x20(nullptr), field_0x28(nullptr) {}
};

struct UnkChozoCommanderAIComponent_l44ede8 {
    void** vtable;
    u8 pad_0x8[0x149a8 - 0x8];
    u8 part_a[0x14a28 - 0x149a8];
    u8 part_b[0x14ab0 - 0x14a28];
    u8 part_c[0x14b18 - 0x14ab0];
    u8 part_d[0x14b90 - 0x14b18];
    u8 part_e[0x14bf0 - 0x14b90];
    u8 part_f[0x14c68 - 0x14bf0];
    u8 part_g[0x14ce8 - 0x14c68];
    u8 part_h[0x14d70 - 0x14ce8];
    u8 part_i[0x14e10 - 0x14d70];
    u8 part_j[0x14ec0 - 0x14e10];
    u8 part_k[0x14f58 - 0x14ec0];
    u8 part_l[0x14fb8 - 0x14f58];
    u8 part_m[0x15078 - 0x14fb8];
    u8 part_n[0x150d0 - 0x15078];
    u8 part_o[0x157f0 - 0x150d0];
    u8 part_p[0x15ce0 - 0x157f0];
    UnkChozoNavLink_l44ede8 nav_a;  // 0x15ce0
    u32 field_0x18;
    u8 field_0x1c;
    u32 field_0x20;
    u16 field_0x24;
    u16 field_0x26;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u8 field_0x38;
    f32 min_x;  // 0x15d1c
    f32 min_y;
    f32 max_x;
    f32 max_y;
    UnkChozoFlaggedCallbackSet_l44ede8 callbacks_a;  // 0x15d30
    UnkChozoCallbackSet_l44ede8 callbacks_b;         // 0x15d78
    UnkChozoCallbackSet_l44ede8 callbacks_c;
    UnkChozoCallbackSet_l44ede8 callbacks_d;
    UnkChozoCallbackSet_l44ede8 callbacks_e;
    UnkChozoCallbackSet_l44ede8 callbacks_f;
    u32 pad_0x1d8;
    u32 field_0x1dc;
    u32 field_0x1e0;
    u32 field_0x1e4;
    u32 field_0x1e8;
    u32 field_0x1ec;
    u8 field_0x1f0;
    u8 field_0x1f1;
    u8 field_0x1f2;
    u8 pad_0x1f3;
    u32 field_0x1f4;
    u32 field_0x1f8;
    f32 field_0x1fc;
    f32 field_0x200;
    u32 field_0x204;
    u32 field_0x208;
    u32 field_0x20c;
    u32 field_0x210;
    u32 field_0x214;
    u32 field_0x218;
    u32 field_0x21c;
    u8 field_0x220;
    u8 pad_0x221[7];
    UnkChozoListener_l44ede8 listener_a;   // 0x15f08
    UnkChozoListenerB_l44ede8 listener_b;  // 0x15f28
    UnkChozoNavLink_l44ede8 nav_b;         // 0x15f58
    UnkChozoNavLink_l44ede8 nav_c;         // 0x15f70
};
static_assert(__builtin_offsetof(UnkChozoCommanderAIComponent_l44ede8, nav_a) == 0x15ce0, "layout");
static_assert(__builtin_offsetof(UnkChozoCommanderAIComponent_l44ede8, min_x) == 0x15d1c, "layout");
static_assert(__builtin_offsetof(UnkChozoCommanderAIComponent_l44ede8, callbacks_a) == 0x15d30, "layout");
static_assert(__builtin_offsetof(UnkChozoCommanderAIComponent_l44ede8, field_0x1dc) == 0x15ebc, "layout");
static_assert(__builtin_offsetof(UnkChozoCommanderAIComponent_l44ede8, field_0x204) == 0x15ee4, "layout");
static_assert(__builtin_offsetof(UnkChozoCommanderAIComponent_l44ede8, listener_a) == 0x15f08, "layout");
static_assert(__builtin_offsetof(UnkChozoCommanderAIComponent_l44ede8, nav_b) == 0x15f58, "layout");
static_assert(__builtin_offsetof(UnkChozoCommanderAIComponent_l44ede8, nav_c) == 0x15f70, "layout");

void fn_710044ede8(UnkChozoCommanderAIComponent_l44ede8* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a36ac0 + 2;
    fn_710043b5e0(reinterpret_cast<char*>(self->part_a));
    fn_7100435114(reinterpret_cast<char*>(self->part_b));
    fn_710043a338(reinterpret_cast<char*>(self->part_c));
    fn_71004389a0(reinterpret_cast<char*>(self->part_d));
    fn_7100427a90(reinterpret_cast<char*>(self->part_e));
    fn_710042e62c(reinterpret_cast<char*>(self->part_f));
    fn_7100437488(reinterpret_cast<char*>(self->part_g));
    fn_7100425060(reinterpret_cast<char*>(self->part_h));
    fn_7100443abc(reinterpret_cast<char*>(self->part_i));
    fn_7100428738(reinterpret_cast<char*>(self->part_j));
    fn_710042c930(reinterpret_cast<UnkHypersparkAttack_b46a1*>(self->part_k));
    fn_710042ab48(reinterpret_cast<char*>(self->part_l));
    fn_71004466d0(reinterpret_cast<UnkZeroLaserGroundedAttack_b67a2*>(self->part_m));
    fn_710042c160(reinterpret_cast<char*>(self->part_n));
    fn_710043de14(reinterpret_cast<UnkUltimateGrab_43de14*>(self->part_o));
    fn_7100430124(reinterpret_cast<UnkKiGrab_l430124*>(self->part_p));
    new (&self->nav_a) UnkChozoNavLink_l44ede8(UnkCallback_kr{self, reinterpret_cast<void (*)()>(fn_7100456760)});
    self->field_0x18 = 0;
    self->field_0x1c = 0;
    self->field_0x20 = 0;
    self->field_0x24 = 0x100;
    self->field_0x26 = 0;
    self->field_0x28 = 0;
    self->field_0x2c = 0;
    self->field_0x30 = 0;
    self->field_0x34 = 0;
    self->field_0x38 = 0;
    self->min_x = 3.40282347e+38f;
    self->min_y = 3.40282347e+38f;
    self->max_x = -3.40282347e+38f;
    self->max_y = -3.40282347e+38f;
    new (&self->callbacks_a) UnkChozoFlaggedCallbackSet_l44ede8;
    new (&self->callbacks_b) UnkChozoCallbackSet_l44ede8(g_unk_7101a33fa0);
    new (&self->callbacks_c) UnkChozoCallbackSet_l44ede8(g_unk_7101a33fa0);
    new (&self->callbacks_d) UnkChozoCallbackSet_l44ede8(g_unk_7101a33fa0);
    new (&self->callbacks_e) UnkChozoCallbackSet_l44ede8(g_unk_7101a33fa0);
    new (&self->callbacks_f) UnkChozoCallbackSet_l44ede8(g_unk_7101a33fa0);
    self->field_0x1dc = 0;
    self->field_0x1e0 = 0;
    self->field_0x1e4 = 0;
    self->field_0x1e8 = 0;
    self->field_0x1ec = 0;
    self->field_0x1f0 = 0;
    self->field_0x1f1 = 1;
    self->field_0x1f2 = 0;
    self->field_0x1f4 = 0;
    self->field_0x1f8 = 0;
    self->field_0x1fc = 0.0f;
    self->field_0x200 = 3.40282347e+38f;
    self->field_0x204 = 0;
    self->field_0x208 = 0;
    self->field_0x20c = 0;
    self->field_0x210 = 0;
    self->field_0x214 = 0;
    self->field_0x218 = 0;
    self->field_0x21c = 0;
    self->field_0x220 = 0;
    new (&self->listener_a) UnkChozoListener_l44ede8;
    new (&self->listener_b) UnkChozoListenerB_l44ede8;
    new (&self->nav_b) UnkChozoNavLink_l44ede8(UnkCallback_kr{self, reinterpret_cast<void (*)()>(fn_71004567c4)});
    new (&self->nav_c) UnkChozoNavLink_l44ede8(UnkCallback_kr{self, reinterpret_cast<void (*)()>(fn_7100456778)});
}
