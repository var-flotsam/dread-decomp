// CScorpiusAIComponent unit (tools/tu_map.py unit 1027): the constructor. The boss base constructor, the
// vtable, the eight attack parts, two pool lists, three callback sets and the navigation links with their
// callbacks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CScorpiusPoisonousGasAttack.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkTU341.h"
#include "types.h"

extern void* g_unk_7101a60f58[];

struct UnkMovingGasAttack_7100688378;
struct UnkScorpiusAI_ovb0093;

char* fn_710068c820(char* p0);
char* fn_710068b7f0(char* p0);
char* fn_710068ad70(char* p0);
void fn_7100686ec0(char* p0);
char* fn_710068c1f0(char* p0);
void fn_7100688378(UnkMovingGasAttack_7100688378* self);
char* fn_7100687d30(char* p0);
// base::refl_PoolListCtor<.., 0, 0x10>, instantiated in src/clones (UnkClone_fn_71006914e8).
void fn_71006914e8(void* self, u32 n, u32 unused, u32 flags, base::IAllocator* allocator);
bool CScorpiusAIComponent_SetXRangeFromFirstAndLastPoints(UnkScorpiusAI_ovb0093* self);
u32 fn_710069859c(char* p0);
u32 fn_7100698608(char* p0);
u32 fn_7100698694(char* p0, char* p1);
u32 fn_71006986dc(char* p0);
char* fn_71006986f4(char* p0, char* p1, char* p2);

struct UnkScorpiusCallbackSetBase_l6911dc {
    void** vtable;
    OwnedErasedValueVector callables;
    u32 field_0x30;

    UnkScorpiusCallbackSetBase_l6911dc() : vtable(g_unk_7101a20998 + 2), field_0x30(0) {}
};

struct UnkScorpiusCallbackSet_l6911dc : UnkScorpiusCallbackSetBase_l6911dc {
    void* owner;

    explicit UnkScorpiusCallbackSet_l6911dc(void** derived_vtable) {
        vtable = derived_vtable + 2;
        owner = nullptr;
    }
};
static_assert(sizeof(UnkScorpiusCallbackSet_l6911dc) == 0x40, "layout");

template <class Fn>
static inline UnkCallback_kr MakeCallback_l6911dc(void* object, Fn fn) {
    return UnkCallback_kr{object, reinterpret_cast<void (*)()>(fn)};
}

// A link in a navigation list, with the object it is for and the function it calls.
struct UnkScorpiusNavLink_l6911dc {
    void* list;
    UnkCallback_kr callback;

    explicit UnkScorpiusNavLink_l6911dc(const UnkCallback_kr& callback) : list(nullptr), callback(callback) {}
};

struct UnkScorpiusAIComponent_l6911dc {
    void** vtable;
    u8 pad_0x8[0x149a0 - 0x8];
    u64 field_0x149a0;
    u8 part_a[0x149e0 - 0x149a8];
    u8 part_b[0x14a28 - 0x149e0];
    u8 part_c[0x14a60 - 0x14a28];
    u8 part_d[0x14ab8 - 0x14a60];
    u8 part_e[0x14af0 - 0x14ab8];
    u8 part_f[0x14b58 - 0x14af0];
    u8 part_g[0x14bf0 - 0x14b58];
    u8 part_h[0x14c28 - 0x14bf0];
    u16 field_0x14c28;
    u32 field_0x14c2c;
    u32 field_0x14c30;
    u32 field_0x14c34;
    bool field_0x14c38;
    u32 field_0x14c3c;
    u32 field_0x14c40;
    u8 pad_0x14c44[4];
    u8 pool_a[0x70];                               // 0x14c48
    u32 field_0x14cb8;
    u8 pad_0x14cbc[8];
    u32 field_0x14cc4;
    u32 field_0x14cc8;
    u32 field_0x14ccc;
    bool field_0x14cd0;
    u32 field_0x14cd4;
    UnkScorpiusNavLink_l6911dc range_link;          // 0x14cd8
    u32 field_0x14cf0;
    u32 field_0x14cf4;
    u16 field_0x14cf8;
    u8 field_0x14cfa;
    f32 field_0x14cfc;
    u32 field_0x14d00;
    u32 field_0x14d04;
    u32 field_0x14d08;
    u8 pad_0x14d0c[4];
    u8 pool_b[0x70];                                // 0x14d10
    bool field_0x14d80;
    u32 field_0x14d84;
    u32 field_0x14d88;
    u8 pad_0x14d8c[4];
    UnkScorpiusCallbackSet_l6911dc callbacks_a;     // 0x14d90
    UnkScorpiusCallbackSet_l6911dc callbacks_b;     // 0x14dd0
    UnkScorpiusCallbackSet_l6911dc callbacks_c;     // 0x14e10
    UnkScorpiusNavLink_l6911dc nav_a;               // 0x14e50
    UnkScorpiusNavLink_l6911dc nav_b;               // 0x14e68
    UnkScorpiusNavLink_l6911dc nav_c;               // 0x14e80
    UnkScorpiusNavLink_l6911dc nav_d;               // 0x14e98
    UnkCallback_kr callback;                        // 0x14eb0
};
static_assert(__builtin_offsetof(UnkScorpiusAIComponent_l6911dc, field_0x14c3c) == 0x14c3c, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAIComponent_l6911dc, pool_a) == 0x14c48, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAIComponent_l6911dc, range_link) == 0x14cd8, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAIComponent_l6911dc, field_0x14cfc) == 0x14cfc, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAIComponent_l6911dc, pool_b) == 0x14d10, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAIComponent_l6911dc, callbacks_a) == 0x14d90, "layout");
static_assert(__builtin_offsetof(UnkScorpiusAIComponent_l6911dc, callback) == 0x14eb0, "layout");

void fn_71006911dc(UnkScorpiusAIComponent_l6911dc* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a60f58 + 2;
    self->field_0x149a0 = 0;
    fn_710068c820(reinterpret_cast<char*>(self->part_a));
    fn_710068b7f0(reinterpret_cast<char*>(self->part_b));
    fn_710068ad70(reinterpret_cast<char*>(self->part_c));
    fn_7100686ec0(reinterpret_cast<char*>(self->part_d));
    fn_710068c1f0(reinterpret_cast<char*>(self->part_e));
    fn_7100689a80(reinterpret_cast<char*>(self->part_f));
    fn_7100688378(reinterpret_cast<UnkMovingGasAttack_7100688378*>(self->part_g));
    fn_7100687d30(reinterpret_cast<char*>(self->part_h));
    self->field_0x14c28 = 0;
    self->field_0x14c2c = 0;
    self->field_0x14c30 = 0;
    self->field_0x14c34 = 0;
    self->field_0x14c38 = false;
    self->field_0x14c3c = 0;
    self->field_0x14c40 = 0;
    fn_71006914e8(self->pool_a, 10, 0, 0x13, nullptr);
    self->field_0x14cb8 = 0;
    self->field_0x14cc4 = 0;
    self->field_0x14cc8 = 0;
    self->field_0x14ccc = 0;
    self->field_0x14cd0 = false;
    self->field_0x14cd4 = 0;
    new (&self->range_link) UnkScorpiusNavLink_l6911dc(
        MakeCallback_l6911dc(self, CScorpiusAIComponent_SetXRangeFromFirstAndLastPoints));
    self->field_0x14cf0 = 0;
    self->field_0x14cf4 = 0;
    self->field_0x14cf8 = 0;
    self->field_0x14cfa = 0;
    self->field_0x14cfc = -1.0f;
    self->field_0x14d00 = 0;
    self->field_0x14d04 = 0;
    self->field_0x14d08 = 0;
    fn_71006914e8(self->pool_b, 10, 0, 0x13, nullptr);
    self->field_0x14d80 = false;
    self->field_0x14d84 = 0;
    self->field_0x14d88 = 0;
    new (&self->callbacks_a) UnkScorpiusCallbackSet_l6911dc(g_unk_7101a33fa0);
    new (&self->callbacks_b) UnkScorpiusCallbackSet_l6911dc(g_unk_7101a33fa0);
    new (&self->callbacks_c) UnkScorpiusCallbackSet_l6911dc(g_unk_7101a33fa0);
    new (&self->nav_a) UnkScorpiusNavLink_l6911dc(MakeCallback_l6911dc(self, fn_710069859c));
    new (&self->nav_b) UnkScorpiusNavLink_l6911dc(MakeCallback_l6911dc(self, fn_7100698608));
    new (&self->nav_c) UnkScorpiusNavLink_l6911dc(MakeCallback_l6911dc(self, fn_7100698694));
    new (&self->nav_d) UnkScorpiusNavLink_l6911dc(MakeCallback_l6911dc(self, fn_71006986dc));
    self->callback = MakeCallback_l6911dc(self, fn_71006986f4);
}
