// CChozoCommanderAIComponent's unit: the constructor. Runs the boss base constructor, constructs the
// embedded members, then sets up the state block (pools, limits, callback hooks). Names and layouts are
// placeholders.
#include "base/global/CRntVector.h"
#include "game/CBossAIComponent.h"
#include "types.h"

extern void* g_unk_7101a36ac0[];
extern void* g_unk_7101a20998[];
extern void* g_unk_7101a20950[];
extern void* g_unk_7101a33fa0[];
extern void* g_unk_7101a22d48[];
u32 fn_7100456760(char* p0, char* p1);
u32 fn_71004567c4(char* p0, char* p1);
u32 fn_7100456778(char* p0, char* p1);

void fn_710043b5e0(void*);
void fn_7100435114(void*);
void fn_710043a338(void*);
void fn_71004389a0(void*);
void fn_7100427a90(void*);
void fn_710042e62c(void*);
void fn_7100437488(void*);
void fn_7100425060(void*);
void fn_7100443abc(void*);
void fn_7100428738(void*);
void fn_710042c930(void*);
void fn_710042ab48(void*);
void fn_71004466d0(void*);
void fn_710042c160(void*);
void fn_710043de14(void*);
void fn_7100430124(void*);

struct UnkBytes19 { u8 b[19]; };
struct UnkBytes21 { u8 b[21]; };
struct UnkBytes29 { u8 b[29]; };

struct UnkPool {
    void* vtable;
    u64 head;
    u64 tail;
    u32 capacity;
    u8 flag;
    u32 limit;
    base::IAllocator* allocator;
    u32 count;
    u64 last;
};

struct UnkChozoState {
    u64 field_0x0;
    void* owner;
    void* hook;
    u32 field_0x18;
    u8 field_0x1c;
    u32 field_0x20;
    u16 field_0x24;
    UnkBytes19 field_0x26;
    u8 pad_0x39[3];
    f32 limits[4];
    u8 pad_0x4c[4];
    UnkPool pool0;
    u16 field_0x90;
    UnkPool pools[5];
    u8 pad_0x1d8[4];
    UnkBytes21 field_0x1dc;
    u16 field_0x1f1;
    u64 field_0x1f4;
    u64 field_0x1fc;
    UnkBytes29 field_0x204;
    u8 pad_0x221[7];
    void* vtable_0x228;
    u64 field_0x230;
    u64 field_0x238;
    u64 field_0x240;
    void* vtable_0x248;
    u64 field_0x250[6];
    void* owner_0x280;
    void* hook_0x288;
    u64 field_0x290;
} __attribute__((packed));

struct UnkChozoCommander {
    void* vtable;
    u8 pad_0x8[0x149a8 - 8];
    u8 sub_149a8[0x80];
    u8 sub_14a28[0x88];
    u8 sub_14ab0[0x68];
    u8 sub_14b18[0x78];
    u8 sub_14b90[0x60];
    u8 sub_14bf0[0x78];
    u8 sub_14c68[0x80];
    u8 sub_14ce8[0x88];
    u8 sub_14d70[0xa0];
    u8 sub_14e10[0xb0];
    u8 sub_14ec0[0x98];
    u8 sub_14f58[0x60];
    u8 sub_14fb8[0xc0];
    u8 sub_15078[0x58];
    u8 sub_150d0[0x720];
    u8 sub_157f0[0x4f0];
    UnkChozoState state;
    void* callbackOwner;
    void* callbackHook;
};

void fn_710044ede8(UnkChozoCommander* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a36ac0 + 2;
    fn_710043b5e0(self->sub_149a8);
    fn_7100435114(self->sub_14a28);
    fn_710043a338(self->sub_14ab0);
    fn_71004389a0(self->sub_14b18);
    fn_7100427a90(self->sub_14b90);
    fn_710042e62c(self->sub_14bf0);
    fn_7100437488(self->sub_14c68);
    fn_7100425060(self->sub_14ce8);
    fn_7100443abc(self->sub_14d70);
    fn_7100428738(self->sub_14e10);
    fn_710042c930(self->sub_14ec0);
    fn_710042ab48(self->sub_14f58);
    fn_71004466d0(self->sub_14fb8);
    fn_710042c160(self->sub_15078);
    fn_710043de14(self->sub_150d0);
    fn_7100430124(self->sub_157f0);

    UnkChozoState& s = self->state;
    s.field_0x0 = 0;
    s.owner = self;
    s.hook = reinterpret_cast<void*>(fn_7100456760);
    s.field_0x1c = 0;
    s.field_0x18 = 0;
    s.field_0x20 = 0;
    s.field_0x24 = 0x100;
    s.field_0x26 = UnkBytes19();
    s.limits[0] = 3.4028235e38f;
    s.limits[1] = 3.4028235e38f;
    s.limits[2] = 3.4028235e38f;
    s.limits[3] = -3.4028235e38f;

    void* baseVtable = g_unk_7101a20998 + 2;
    s.pool0.vtable = baseVtable;
    s.pool0.head = 0;
    s.pool0.tail = 0;
    s.pool0.capacity = 10;
    s.pool0.flag = 1;
    s.pool0.limit = 15;
    s.pool0.allocator = GetDefaultAllocator();
    s.field_0x90 = 0x100;
    s.pool0.count = 0;
    s.pool0.last = 0;
    s.pool0.vtable = g_unk_7101a20950 + 2;
    void* derivedVtable = g_unk_7101a33fa0 + 2;
    for (int i = 0; i < 5; i++) {
        UnkPool& pool = s.pools[i];
        pool.vtable = baseVtable;
        pool.head = 0;
        pool.tail = 0;
        pool.capacity = 10;
        pool.flag = 1;
        pool.limit = 15;
        pool.allocator = GetDefaultAllocator();
        pool.count = 0;
        pool.vtable = derivedVtable;
        pool.last = 0;
    }

    s.field_0x1dc = UnkBytes21();
    s.field_0x1f1 = 1;
    s.field_0x1f4 = 0;
    s.field_0x1fc = 0x7f7fffff00000000ull;
    s.field_0x204 = UnkBytes29();
    s.vtable_0x228 = g_unk_7101a22d48 + 2;
    s.field_0x230 = 0;
    s.field_0x238 = 0;
    s.field_0x240 = 0;
    s.vtable_0x248 = s.vtable_0x228;
    for (int i = 0; i < 6; i++) s.field_0x250[i] = 0;
    s.owner_0x280 = self;
    s.hook_0x288 = reinterpret_cast<void*>(fn_71004567c4);
    s.field_0x290 = 0;
    self->callbackOwner = self;
    self->callbackHook = reinterpret_cast<void*>(fn_7100456778);
}
