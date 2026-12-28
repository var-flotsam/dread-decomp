// CHydrogigaAIComponent's unit (tools/tu_map.py unit 883): the constructor. The boss base constructor, the
// vtable, then the component's members: counters, the entry dictionary, six reflected values, a state, two
// callback lists, the links with their callbacks, five parts, a listener.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkTU341.h"
#include "game/UnkTU883.h"
#include "types.h"

extern void* g_unk_7101a51408[];

void fn_71005b3930(char* p0);
char* fn_71005b4968(char* p0);
char* fn_71005b53f0(char* p0);
char* fn_71005b6e10(char* p0);
char* fn_71005b78e0(char* p0);
char* fn_71005c417c(char* p0, char* p1);
u32 fn_71005c4188(char* p0);

struct UnkHydrogigaEntry_l5ba470;

// A reflected value with its index.
struct UnkHydrogigaValueBase_l5ba470 {
    void** vtable;
    void* field_0x8;
    u32 index;
    void* field_0x18;
    void* field_0x20;
    u32 field_0x28;
    u32 field_0x2c;

    explicit UnkHydrogigaValueBase_l5ba470(u32 index)
        : vtable(g_unk_7101a51460 + 2), field_0x8(nullptr), index(index), field_0x18(nullptr),
          field_0x20(nullptr), field_0x28(2), field_0x2c(1) {}
};

// The value with eight pointers after it (0x70 bytes).
struct UnkHydrogigaValue_l5ba470 : UnkHydrogigaValueBase_l5ba470 {
    void* field_0x30;
    void* field_0x38;
    void* field_0x40;
    void* field_0x48;
    void* field_0x50;
    void* field_0x58;
    void* field_0x60;
    void* field_0x68;

    explicit UnkHydrogigaValue_l5ba470(u32 index) : UnkHydrogigaValueBase_l5ba470(index) {
        vtable = g_unk_7101a51408 + 2;
        field_0x30 = nullptr;
        field_0x38 = nullptr;
        field_0x40 = nullptr;
        field_0x48 = nullptr;
        field_0x50 = nullptr;
        field_0x58 = nullptr;
        field_0x60 = nullptr;
        field_0x68 = nullptr;
    }
};
static_assert(sizeof(UnkHydrogigaValue_l5ba470) == 0x70, "layout");

struct UnkHydrogigaState_l5ba470 {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* field_0x18;
    u32 field_0x20;
    u8 pad_0x24[0x80];
    u32 field_0xa4;
    u16 field_0xa8;
    u8 pad_0xaa[0x6];

    UnkHydrogigaState_l5ba470()
        : vtable(g_unk_7101a514b8 + 2), field_0x8(nullptr), field_0x10(nullptr), field_0x18(nullptr),
          field_0x20(0), field_0xa4(7), field_0xa8(0) {}
};
static_assert(sizeof(UnkHydrogigaState_l5ba470) == 0xb0, "layout");

struct UnkHydrogigaCallbackSetBase_l5ba470 {
    void** vtable;
    OwnedErasedValueVector callables;
    u32 field_0x30;

    UnkHydrogigaCallbackSetBase_l5ba470() : vtable(g_unk_7101a20998 + 2), field_0x30(0) {}
};

struct UnkHydrogigaCallbackSet_l5ba470 : UnkHydrogigaCallbackSetBase_l5ba470 {
    void* owner;

    UnkHydrogigaCallbackSet_l5ba470() {
        vtable = g_unk_7101a33fa0 + 2;
        owner = nullptr;
    }
};
static_assert(sizeof(UnkHydrogigaCallbackSet_l5ba470) == 0x40, "layout");

// A link in a list, with the object it is for and the function it calls.
struct UnkHydrogigaLink_l5ba470 {
    void* list;
    UnkCallback_kr callback;

    explicit UnkHydrogigaLink_l5ba470(const UnkCallback_kr& callback) : list(nullptr), callback(callback) {}
};

struct UnkHydrogigaListener_l5ba470 {
    void** vtable;
    void* field_0x8;
    void* field_0x10;
    void* link;

    UnkHydrogigaListener_l5ba470() : vtable(g_unk_7101a22d48 + 2), field_0x8(nullptr), field_0x10(nullptr), link(nullptr) {}
};

struct UnkHydrogigaAIComponent_l5ba470 {
    void** vtable;
    u8 pad_0x8[0x149a8 - 0x8];
    void* field_0x149a8;
    void* field_0x149b0;
    u16 field_0x149b8;
    u8 pad_0x149ba[0xe];
    f32 field_0x149c8;
    f32 field_0x149cc;
    f32 field_0x149d0;
    f32 field_0x149d4;
    f32 field_0x149d8;
    bool field_0x149dc;
    base::global::CRntSmallDictionary<base::global::CStrId, UnkHydrogigaEntry_l5ba470> entries;  // 0x149e0
    UnkHydrogigaValue_l5ba470 value_a;  // 0x14a08
    UnkHydrogigaValue_l5ba470 value_b;
    UnkHydrogigaValue_l5ba470 value_c;
    UnkHydrogigaValue_l5ba470 value_d;
    UnkHydrogigaValue_l5ba470 value_e;
    UnkHydrogigaValue_l5ba470 value_f;
    UnkHydrogigaState_l5ba470 state;               // 0x14ca8
    UnkHydrogigaCallbackSet_l5ba470 callbacks_a;   // 0x14d58
    UnkHydrogigaCallbackSet_l5ba470 callbacks_b;   // 0x14d98
    UnkHydrogigaLink_l5ba470 registration;         // 0x14dd8
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
    u8 part_a[0x14e90 - 0x14e00];  // 0x14e00
    u8 part_b[0x14ef8 - 0x14e90];
    u8 part_c[0x14f70 - 0x14ef8];
    u8 part_d[0x14fd8 - 0x14f70];
    u8 part_e[0x15040 - 0x14fd8];
    UnkHydrogigaListener_l5ba470 listener;  // 0x15040
    UnkHydrogigaLink_l5ba470 nav;           // 0x15060
};
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5ba470, entries) == 0x149e0, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5ba470, state) == 0x14ca8, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5ba470, registration) == 0x14dd8, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5ba470, part_a) == 0x14e00, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5ba470, nav) == 0x15060, "layout");

void fn_71005ba470(UnkHydrogigaAIComponent_l5ba470* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a50bc0 + 2;
    self->field_0x149a8 = nullptr;
    self->field_0x149b0 = nullptr;
    self->field_0x149b8 = 0;
    self->field_0x149c8 = -1.0f;
    self->field_0x149cc = 0.0f;
    self->field_0x149d0 = 0.0f;
    self->field_0x149d4 = 0.0f;
    self->field_0x149d8 = 0.0f;
    self->field_0x149dc = false;
    new (&self->entries) base::global::CRntSmallDictionary<base::global::CStrId, UnkHydrogigaEntry_l5ba470>(0xe);
    new (&self->value_a) UnkHydrogigaValue_l5ba470(2);
    new (&self->value_b) UnkHydrogigaValue_l5ba470(1);
    new (&self->value_c) UnkHydrogigaValue_l5ba470(3);
    new (&self->value_d) UnkHydrogigaValue_l5ba470(4);
    new (&self->value_e) UnkHydrogigaValue_l5ba470(5);
    new (&self->value_f) UnkHydrogigaValue_l5ba470(6);
    new (&self->state) UnkHydrogigaState_l5ba470;
    new (&self->callbacks_a) UnkHydrogigaCallbackSet_l5ba470;
    new (&self->callbacks_b) UnkHydrogigaCallbackSet_l5ba470;
    new (&self->registration)
        UnkHydrogigaLink_l5ba470(UnkCallback_kr{self, reinterpret_cast<void (*)()>(fn_71005c417c)});
    self->min_x = 3.4028235e38f;
    self->min_y = 3.4028235e38f;
    self->max_x = -3.4028235e38f;
    self->max_y = -3.4028235e38f;
    fn_71005b3930(reinterpret_cast<char*>(self->part_a));
    fn_71005b4968(reinterpret_cast<char*>(self->part_b));
    fn_71005b53f0(reinterpret_cast<char*>(self->part_c));
    fn_71005b6e10(reinterpret_cast<char*>(self->part_d));
    fn_71005b78e0(reinterpret_cast<char*>(self->part_e));
    new (&self->listener) UnkHydrogigaListener_l5ba470;
    new (&self->nav) UnkHydrogigaLink_l5ba470(UnkCallback_kr{self, reinterpret_cast<void (*)()>(fn_71005c4188)});
}
