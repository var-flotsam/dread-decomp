// CKraidAIComponent unit (tools/tu_map.py unit 921): the constructor. The boss base constructor
// (fn_71003ac064), the vtable, then Kraid's members from +0x1499c: counters and flags, an empty array, the
// navigation links with their callbacks, the eight attack parts, five callback sets (two with an empty
// bounding box), a listener and two more links.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CKraidAIComponent.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkTU341.h"
#include "types.h"

u32 fn_7100602110(char* p0);
u32 fn_7100602128(char* p0);
u32 fn_7100602140(char* p0);
char* fn_71005f65e0(char* p0);
void fn_71005f25e0(char* p0);
char* fn_71005f41c0(char* p0);
void fn_71005f11e8(char* p0);
char* fn_71005f5078(char* p0);
char* fn_71005f7cc8(char* p0);
void fn_71005f2c40(char* p0);
void fn_71005f5bf8(char* p0);

struct UnkKraidCallbackSetBase_l5fb3d4 {
    void** vtable;
    OwnedErasedValueVector callables;
    u32 field_0x30;

    UnkKraidCallbackSetBase_l5fb3d4() : vtable(g_unk_7101a20998 + 2), field_0x30(0) {}
};

struct UnkKraidCallbackSet_l5fb3d4 : UnkKraidCallbackSetBase_l5fb3d4 {
    void* owner;

    explicit UnkKraidCallbackSet_l5fb3d4(void** derived_vtable) {
        vtable = derived_vtable + 2;
        owner = nullptr;
    }
};
static_assert(sizeof(UnkKraidCallbackSet_l5fb3d4) == 0x40, "layout");

// A callback set with a 2D box that starts empty (min at the largest value, max at the lowest).
struct UnkKraidBoxedCallbackSet_l5fb3d4 {
    UnkKraidCallbackSet_l5fb3d4 set;
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;

    UnkKraidBoxedCallbackSet_l5fb3d4()
        : set(g_unk_7101a20950), min_x(3.4028235e38f), min_y(3.4028235e38f), max_x(-3.4028235e38f),
          max_y(-3.4028235e38f) {}
};

// A link in a navigation list, with the object it is for and the function it calls.
struct UnkKraidNavLink_l5fb3d4 {
    void* list;
    UnkCallback_kr callback;

    explicit UnkKraidNavLink_l5fb3d4(const UnkCallback_kr& callback) : list(nullptr), callback(callback) {}
};

static inline UnkCallback_kr NavCallback_l5fb3d4(void* object, u32 (*fn)(char*)) {
    return UnkCallback_kr{object, reinterpret_cast<void (*)()>(fn)};
}

struct UnkKraidListener_l5fb3d4 {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* link;
    u64 field_0x20;
    s64 field_0x28;

    UnkKraidListener_l5fb3d4()
        : vtable(g_unk_7101a22d48 + 2), field_0x8(nullptr), field_0x10(nullptr), link(nullptr), field_0x20(0),
          field_0x28(-1) {}
};

struct UnkKraidAIComponent_l5fb3d4 {
    void** vtable;
    u8 pad_0x8[0x1499c - 0x8];
    f32 field_0x1499c;
    f32 field_0x149a0;
    f32 field_0x149a4;
    f32 field_0x149a8;
    f32 field_0x149ac;
    f32 field_0x149b0;
    u8 pad_0x149b4[0xc];
    bool field_0x149c0;
    u32 field_0x149c4;
    s64 field_0x149c8;
    u32 field_0x149d0;
    bool field_0x149d4;
    u8 pad_0x149d5[0xb];
    bool field_0x149e0;
    bool field_0x149e1;
    u32 field_0x149e4;
    base::global::CRntVector<void*> items;          // 0x149e8
    u32 field_0x14a10;
    bool field_0x14a14;
    UnkKraidNavLink_l5fb3d4 nav_c;                  // 0x14a18
    void* field_0x14a30;
    u8 part_c[0x14aa0 - 0x14a38];                   // 0x14a38
    u8 part_e[0x14ad8 - 0x14aa0];
    u8 part_b[0x14b30 - 0x14ad8];
    u8 part_d[0x14b80 - 0x14b30];
    u8 part_f[0x14bc0 - 0x14b80];
    u8 part_g[0x14c00 - 0x14bc0];
    u8 part_a[0x14c68 - 0x14c00];
    u8 part_h[0x14ca0 - 0x14c68];
    UnkKraidBoxedCallbackSet_l5fb3d4 callbacks_e;   // 0x14ca0
    UnkKraidBoxedCallbackSet_l5fb3d4 callbacks_d;   // 0x14cf0
    UnkKraidCallbackSet_l5fb3d4 callbacks_c;        // 0x14d40
    UnkKraidCallbackSet_l5fb3d4 callbacks_b;        // 0x14d80
    UnkKraidCallbackSet_l5fb3d4 callbacks_a;        // 0x14dc0
    bool field_0x14e00;
    bool field_0x14e01;
    UnkKraidListener_l5fb3d4 listener;              // 0x14e08
    UnkKraidNavLink_l5fb3d4 nav_b;                  // 0x14e38
    UnkKraidNavLink_l5fb3d4 nav_a;                  // 0x14e50
};
static_assert(__builtin_offsetof(UnkKraidAIComponent_l5fb3d4, field_0x149c0) == 0x149c0, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_l5fb3d4, field_0x149e0) == 0x149e0, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_l5fb3d4, items) == 0x149e8, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_l5fb3d4, nav_c) == 0x14a18, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_l5fb3d4, callbacks_e) == 0x14ca0, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_l5fb3d4, callbacks_c) == 0x14d40, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_l5fb3d4, listener) == 0x14e08, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_l5fb3d4, nav_a) == 0x14e50, "layout");

void fn_71005fb3d4(UnkKraidAIComponent_l5fb3d4* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a54408 + 2;
    self->field_0x1499c = 0.0f;
    self->field_0x149a0 = 0.0f;
    self->field_0x149a4 = 0.0f;
    self->field_0x149a8 = 0.0f;
    self->field_0x149ac = 0.0f;
    self->field_0x149b0 = 0.0f;
    self->field_0x149c0 = false;
    self->field_0x149c4 = 0;
    self->field_0x149c8 = -1;
    self->field_0x149d0 = 0;
    self->field_0x149d4 = false;
    self->field_0x149e0 = true;
    self->field_0x149e1 = false;
    self->field_0x149e4 = 6;
    new (&self->items) base::global::CRntVector<void*>(0xf);
    self->field_0x14a10 = 0;
    self->field_0x14a14 = false;
    new (&self->nav_c) UnkKraidNavLink_l5fb3d4(NavCallback_l5fb3d4(self, fn_7100602110));
    fn_71005f65e0(reinterpret_cast<char*>(self->part_c));
    fn_71005f25e0(reinterpret_cast<char*>(self->part_e));
    fn_71005f41c0(reinterpret_cast<char*>(self->part_b));
    fn_71005f11e8(reinterpret_cast<char*>(self->part_d));
    fn_71005f5078(reinterpret_cast<char*>(self->part_f));
    fn_71005f7cc8(reinterpret_cast<char*>(self->part_g));
    fn_71005f2c40(reinterpret_cast<char*>(self->part_a));
    fn_71005f5bf8(reinterpret_cast<char*>(self->part_h));
    new (&self->callbacks_e) UnkKraidBoxedCallbackSet_l5fb3d4;
    new (&self->callbacks_d) UnkKraidBoxedCallbackSet_l5fb3d4;
    new (&self->callbacks_c) UnkKraidCallbackSet_l5fb3d4(g_unk_7101a33fa0);
    new (&self->callbacks_b) UnkKraidCallbackSet_l5fb3d4(g_unk_7101a33fa0);
    new (&self->callbacks_a) UnkKraidCallbackSet_l5fb3d4(g_unk_7101a33fa0);
    self->field_0x14e00 = false;
    self->field_0x14e01 = false;
    new (&self->listener) UnkKraidListener_l5fb3d4;
    new (&self->nav_b) UnkKraidNavLink_l5fb3d4(NavCallback_l5fb3d4(self, fn_7100602128));
    new (&self->nav_a) UnkKraidNavLink_l5fb3d4(NavCallback_l5fb3d4(self, fn_7100602140));
}
