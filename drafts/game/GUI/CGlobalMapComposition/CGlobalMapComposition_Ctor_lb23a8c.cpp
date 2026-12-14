// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): the composition's constructor: the display
// object container's, then the vtable, the state machine, six value holders, string ids, strings and the
// registrations, and last the setup step fn_7100b241f0. Names and layouts are placeholders.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CStrId;

extern void* g_unk_7101a9b310[];
extern char g_unk_7101a9b580[];
extern char g_unk_7101a9b630[];
extern void* g_unk_7101a1b5a0[];

struct UnkGlobalMapComposition;
struct UnkGlobalMapComposition_b47a3;
bool fn_7100b2b45c(UnkGlobalMapComposition_b47a3* self);
bool fn_7100b2b4a0(UnkGlobalMapComposition* self);

struct UnkMapRegion_lb23a8c;
struct UnkMapRegionKey_lb23a8c;

// A value holder (0x70 bytes): its vtable, a number, a reflected value and four cleared pairs.
struct UnkMapHolder_lb23a8c {
    void* vtable;
    u64 field_0x8;
    u32 number;
    u64 field_0x18;
    u64 field_0x20;
    u64 field_0x28;
    u64 pairs[8];
};
static_assert(sizeof(UnkMapHolder_lb23a8c) == 0x70, "holder size");

struct UnkMapRegistration_lb23a8c {
    void* set;
    void* owner;
    void* callback;
};

struct UnkStates_lb23a8c {
    void* vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u32 field_0x20;
    u8 pad_0x24[0xa4 - 0x24];
    s32 field_0xa4;
};

struct UnkMapComposition_lb23a8c {
    void** vtable;
    u8 pad_0x8[0x230 - 0x8];
    u64 field_0x230;
    UnkStates_lb23a8c states;  // 0x238
    u16 field_0x2e0;
    u8 pad_0x2e2[0x2e8 - 0x2e2];
    UnkMapHolder_lb23a8c holders[6];  // 0x2e8
    u32 field_0x588;
    u32 field_0x58c[4];
    CStrId id_0x5a0;
    u64 field_0x5a8;
    CRntSmallDictionary<CStrId, UnkMapRegion_lb23a8c> regions;  // 0x5b0
    u64 field_0x5d8[8];
    s64 field_0x618;
    u64 field_0x620;
    u64 field_0x628;
    u32 field_0x630;
    u8 pad_0x634[4];
    CRntString text;  // 0x638
    u32 field_0x668;
    f32 field_0x670;
    f32 field_0x674;
    f32 field_0x678;
    u8 pad_0x67c[4];
    CRntString inline_text;  // 0x680
    void* storage_vtable;    // 0x6b0
    u8 pad_0x6b8[0x6d8 - 0x6b8];
    u64 field_0x6d8;
    u32 field_0x6e0;
    u8 pad_0x6e4[4];
    u32 field_0x6e8;
    u8 pad_0x6ec[4];
    u32 field_0x6f0;
    u16 field_0x6f4;
    CStrId id_0x6f8;
    CStrId id_0x700;
    CStrId id_0x708;
    u64 field_0x710;
    s64 field_0x718;
    u64 field_0x720;
    s64 field_0x728;
    u64 field_0x730;
    s64 field_0x738;
    UnkMapRegistration_lb23a8c reg_0x740;
    UnkMapRegistration_lb23a8c reg_0x758;
    u64 field_0x770;
    u64 field_0x778;
    CStrId id_0x780;
    CStrId id_0x788;
    CStrId id_0x790;
    CStrId id_0x798;
    u32 field_0x7a0;
    bool field_0x7a4;
};
static_assert(__builtin_offsetof(UnkMapComposition_lb23a8c, holders) == 0x2e8, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb23a8c, id_0x5a0) == 0x5a0, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb23a8c, regions) == 0x5b0, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb23a8c, text) == 0x638, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb23a8c, inline_text) == 0x680, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb23a8c, id_0x6f8) == 0x6f8, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb23a8c, reg_0x740) == 0x740, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb23a8c, id_0x780) == 0x780, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb23a8c, field_0x7a4) == 0x7a4, "layout");

void fn_7100b241f0(UnkMapComposition_lb23a8c* self);

// An empty id, creating the pool first when there is none.
static inline void MakeEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

inline void InitHolder(UnkMapHolder_lb23a8c* h, u32 number) {
    h->field_0x8 = 0;
    h->number = number;
    h->field_0x18 = 0;
    h->field_0x20 = 0;
    h->field_0x28 = 0x100000002ull;
    h->vtable = g_unk_7101a9b580 + 0x10;
    for (int i = 7; i >= 0; --i)
        h->pairs[i] = 0;
}

inline void InitStates(UnkStates_lb23a8c* st) {
    st->vtable = g_unk_7101a9b630 + 0x10;
    st->field_0xa4 = 0x7fffffff;
}

void fn_7100b23a8c(UnkMapComposition_lb23a8c* self) {
    fn_71011d8d24(self);
    self->vtable = g_unk_7101a9b310 + 2;
    self->field_0x230 = 0;
    self->states.field_0x8 = 0;
    self->states.field_0x18 = 0;
    self->states.field_0x10 = 0;
    self->states.field_0x20 = 0;
    InitStates(&self->states);
    self->field_0x2e0 = 0;
    InitHolder(&self->holders[0], 1);
    InitHolder(&self->holders[1], 6);
    InitHolder(&self->holders[2], 2);
    InitHolder(&self->holders[3], 3);
    InitHolder(&self->holders[4], 4);
    InitHolder(&self->holders[5], 5);
    self->field_0x588 = 1;
    for (int i = 0; i < 4; ++i)
        self->field_0x58c[i] = 0;
    MakeEmpty(&self->id_0x5a0);
    self->field_0x5a8 = 0;
    new (&self->regions) CRntSmallDictionary<CStrId, UnkMapRegion_lb23a8c>(0xe);
    for (int i = 0; i < 8; ++i)
        self->field_0x5d8[i] = 0;
    self->field_0x618 = -1;
    self->field_0x620 = 0;
    self->field_0x628 = 0;
    self->field_0x630 = 0;
    new (&self->text) CRntString(g_empty_text);
    self->field_0x668 = 0;
    self->field_0x670 = 1.0f;
    self->field_0x674 = 1.0f;
    self->field_0x678 = 1.0f;
    CRntString_InitWithAllocator(&self->inline_text, reinterpret_cast<base::IAllocator*>(&self->storage_vtable));
    self->storage_vtable = g_unk_7101a1b5a0 + 2;
    self->field_0x6d8 = 0;
    self->field_0x6e0 = 0;
    self->field_0x6e8 = 0;
    self->field_0x6f0 = 0;
    self->field_0x6f4 = 1;
    MakeEmpty(&self->id_0x6f8);
    MakeEmpty(&self->id_0x700);
    MakeEmpty(&self->id_0x708);
    self->field_0x710 = 0;
    self->field_0x718 = -1;
    self->field_0x720 = 0;
    self->field_0x728 = -1;
    self->field_0x730 = 0;
    self->field_0x738 = -1;
    self->reg_0x740.set = nullptr;
    self->reg_0x740.owner = self;
    self->reg_0x740.callback = reinterpret_cast<void*>(&fn_7100b2b45c);
    self->reg_0x758.set = nullptr;
    self->reg_0x758.owner = self;
    self->reg_0x758.callback = reinterpret_cast<void*>(&fn_7100b2b4a0);
    self->field_0x770 = 0;
    self->field_0x778 = 0;
    MakeEmpty(&self->id_0x780);
    MakeEmpty(&self->id_0x788);
    MakeEmpty(&self->id_0x790);
    MakeEmpty(&self->id_0x798);
    self->field_0x7a0 = 0;
    self->field_0x7a4 = false;
    fn_7100b241f0(self);
}
