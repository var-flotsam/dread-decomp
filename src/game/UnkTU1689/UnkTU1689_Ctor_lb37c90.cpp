// GUI::CMapMenuController's unit (tools/tu_map.py unit 1689): the controller's constructor. After the display object
// container's constructor come its slots, texts, ids and lists, its state machine with four states, and its six text
// panels; then the states' callbacks are bound (fn_7100b38894).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkCountedArray.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU1689.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;

struct UnkNamedWithEmptyId;
struct UnkNamedWithIdFlag;
struct UnkMapMenuCallbacks_ovb0203;
void fn_7100b38610(UnkNamedWithEmptyId* self);
void fn_7100b3874c(UnkNamedWithIdFlag* self);
void fn_7100b38894(UnkMapMenuCallbacks_ovb0203* self);

extern void* g_unk_7101a9c618[];  // The controller's vtable.
extern char g_unk_7101a9cc50[];   // The state machine's vtable.
extern void* g_unk_7101a9cba0[];  // The states' vtable.
extern void* g_unk_7101a9c938[];
extern void* g_unk_7101a9c990[];
extern void* g_unk_7101a9c9e8[];
extern void* g_unk_7101a9ca98[];

using UnkString20_lb37c90 = UnkBufferString<0x20, g_unk_7101a1b5a0>;
using UnkString100_lb37c90 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

static inline void SetVtable(void* self, void** vtable) {
    *reinterpret_cast<void***>(self) = vtable + 2;
}

// A text of the menu: where it is, its name, its scale and what it says.
struct UnkMapText_lb37c90 {
    u64 field_0x0;
    u64 field_0x8;
    u32 field_0x10;
    CRntString name;  // 0x18
    u32 field_0x48;
    alignas(8) f32 scale[3];    // 0x50
    UnkString20_lb37c90 label;  // 0x60
    u32 field_0xc8;
    alignas(8) u32 field_0xd0;
    bool field_0xd4;
    bool field_0xd5;

    UnkMapText_lb37c90()
        : field_0x0(0), field_0x8(0), field_0x10(0), name(""), field_0x48(0), scale{1.0f, 1.0f, 1.0f},
          field_0xc8(0), field_0xd0(0), field_0xd4(true), field_0xd5(false) {}
};
static_assert(sizeof(UnkMapText_lb37c90) == 0xd8, "UnkMapText_lb37c90 layout");

// What the text panels are built on: a flag that starts set.
struct UnkMapPart_lb37c90 {
    void** vtable;
    bool field_0x8;

    UnkMapPart_lb37c90() : field_0x8(true) {}
};

// The text panels' base, laid out as src/game_aca57c/fn_7100b38610.cpp has it.
struct UnkMapPanel_lb37c90 : UnkMapPart_lb37c90 {
    f32 field_0xc[3];
    f32 field_0x18[3];
    CRntString name;  // 0x28
    u32 field_0x58;
    alignas(8) f32 scale[3];    // 0x60
    UnkString20_lb37c90 label;  // 0x70
    u32 field_0xd8;
    alignas(8) u32 field_0xe0;
    bool field_0xe4;
    bool field_0xe5;
    u32 field_0xe8;
    bool field_0xec;

    UnkMapPanel_lb37c90()
        : field_0xc{(SetVtable(this, g_unk_7101a9c8e0), 0.0f)}, field_0x18{}, name(""), field_0x58(0),
          scale{1.0f, 1.0f, 1.0f}, field_0xd8(0), field_0xe0(0), field_0xe4(true), field_0xe5(false), field_0xe8(0),
          field_0xec(true) {}
};
static_assert(sizeof(UnkMapPanel_lb37c90) == 0xf0, "UnkMapPanel_lb37c90 layout");

// The panel with an object, none at first.
struct UnkMapObjectPanel_lb37c90 : UnkMapPanel_lb37c90 {
    void* object;  // 0xf0

    explicit UnkMapObjectPanel_lb37c90(void** vtable) : object(nullptr) { SetVtable(this, vtable); }
};

// The panel with an empty string id; it starts with its flag cleared.
struct UnkMapIdPanel_lb37c90 : UnkMapObjectPanel_lb37c90 {
    UnkEmptyStrId id;
    u32 field_0x100;

    UnkMapIdPanel_lb37c90() : UnkMapObjectPanel_lb37c90(g_unk_7101a9c938), field_0x100(0) { field_0xec = false; }
};
static_assert(sizeof(UnkMapIdPanel_lb37c90) == 0x108, "UnkMapIdPanel_lb37c90 layout");

// The panels with one word more.
template <void** Vtable>
struct UnkMapWordPanel_lb37c90 : UnkMapPanel_lb37c90 {
    u32 field_0xf0;

    UnkMapWordPanel_lb37c90() : field_0xf0((SetVtable(this, Vtable), 0)) {}
};
static_assert(sizeof(UnkMapWordPanel_lb37c90<g_unk_7101a9c990>) == 0xf8, "UnkMapWordPanel_lb37c90 layout");

// The panel with two indices that start at none.
struct UnkMapRangePanel_lb37c90 : UnkMapPanel_lb37c90 {
    u32 field_0xf0;
    u64 field_0xf8;
    u64 field_0x100;
    s64 field_0x108;
    u64 field_0x110;
    s64 field_0x118;
    u32 field_0x120;

    UnkMapRangePanel_lb37c90()
        : field_0xf0((SetVtable(this, g_unk_7101a9ca98), 0)), field_0xf8(0), field_0x100(0), field_0x108(-1),
          field_0x110(0), field_0x118(-1), field_0x120(0) {}
};

struct UnkMapState_lb37c90;

// The state machine, built with no states and none asked for.
struct UnkMapStateMachine_lb37c90 {
    void** vtable;
    void* owner;
    UnkMapState_lb37c90* current;
    UnkMapState_lb37c90* previous;
    base::UnkCountedArray<UnkMapState_lb37c90*, 16> states;
    s32 pending;  // 0xa4
    u16 busy;     // 0xa8

    UnkMapStateMachine_lb37c90()
        : owner((SetVtable(this, reinterpret_cast<void**>(g_unk_7101a9cc50)), nullptr)), current(nullptr),
          previous(nullptr) {
        states.count = 0;
        pending = 0x7fffffff;
        busy = 0;
    }
};
static_assert(sizeof(UnkMapStateMachine_lb37c90) == 0xb0, "UnkMapStateMachine_lb37c90 layout");

struct UnkMapCallback_lb37c90 {
    void* object;
    void (*function)(void*);
};

// A state: its id and an empty reflected value.
struct UnkMapStateBase_lb37c90 {
    void** vtable;
    UnkMapStateMachine_lb37c90* machine;
    u32 id;
    void* value;       // 0x18
    void* value_type;  // 0x20
    u32 value_kind;    // 0x28
    u32 value_by_reference;

    UnkMapStateBase_lb37c90(void** vtable, u32 id)
        : machine(nullptr), id(id), value(nullptr), value_type(nullptr), value_kind(2), value_by_reference(1) {
        SetVtable(this, vtable);
    }
};

// The state that calls back.
struct UnkMapState_lb37c90 : UnkMapStateBase_lb37c90 {
    UnkMapCallback_lb37c90 callbacks[4];  // 0x30

    explicit UnkMapState_lb37c90(u32 id) : UnkMapStateBase_lb37c90(g_unk_7101a9cba0, id), callbacks{} {}
};
static_assert(sizeof(UnkMapState_lb37c90) == 0x70, "UnkMapState_lb37c90 layout");

struct UnkMapMenuController_lb37c90 {
    void** vtable;
    u8 pad_0x8[0x230 - 0x8];
    u16 field_0x230;
    u32 field_0x234[11];
    u16 field_0x260;
    void* field_0x268;
    u32 ref_count;  // 0x270
    u8 pad_0x274[0x2d8 - 0x274];
    void* slots[24];                                             // 0x2d8
    base::global::CRntSmallDictionary<void*, void*> field_0x398;
    UnkMapText_lb37c90 text_0x3c0;
    UnkEmptyStrId id_0x498;
    UnkEmptyStrId id_0x4a0;
    UnkEmptyStrId id_0x4a8;
    u32 field_0x4b0;
    u16 field_0x4b4;
    UnkEmptyStrId id_0x4b8;
    u64 field_0x4c0;
    u64 field_0x4c8;
    UnkString100_lb37c90 field_0x4d0;
    UnkMapText_lb37c90 text_0x618;
    u8 pad_0x6f0[8];
    UnkMapText_lb37c90 text_0x6f8;
    UnkMapText_lb37c90 text_0x7d0;
    u64 field_0x8a8;
    u32 field_0x8b0;
    bool field_0x8b4;
    CRntVector<void*> field_0x8b8;
    UnkEmptyStrId id_0x8e0;
    bool field_0x8e8;
    bool field_0x8e9;
    CRntVector<void*> field_0x8f0;
    UnkMapStateMachine_lb37c90 machine;  // 0x918
    UnkMapState_lb37c90 states[4];       // 0x9c8
    u64 field_0xb88[4];
    u8 panel_0xba8[0x108];  // UnkNamedWithEmptyId
    UnkMapIdPanel_lb37c90 panel_0xcb0;
    UnkMapWordPanel_lb37c90<g_unk_7101a9c990> panel_0xdb8;
    UnkMapWordPanel_lb37c90<g_unk_7101a9c9e8> panel_0xeb0;
    u8 panel_0xfa8[0x108];  // UnkNamedWithIdFlag
    UnkMapRangePanel_lb37c90 panel_0x10b0;
};
static_assert(__builtin_offsetof(UnkMapMenuController_lb37c90, field_0x398) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb37c90, field_0x4d0) == 0x4d0, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb37c90, text_0x618) == 0x618, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb37c90, field_0x8b8) == 0x8b8, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb37c90, machine) == 0x918, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb37c90, states) == 0x9c8, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb37c90, panel_0xba8) == 0xba8, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb37c90, panel_0xcb0) == 0xcb0, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb37c90, panel_0xfa8) == 0xfa8, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb37c90, panel_0x10b0) == 0x10b0, "layout");

void fn_7100b37c90(UnkMapMenuController_lb37c90* self) {
    fn_71011d8d24(self);
    self->field_0x230 = 0;
    self->vtable = g_unk_7101a9c618 + 2;
    for (u32& value : self->field_0x234)
        value = 0;
    self->field_0x260 = 1;
    self->field_0x268 = nullptr;
    self->ref_count = 0;
    for (void*& slot : self->slots)
        slot = nullptr;
    new (&self->field_0x398) base::global::CRntSmallDictionary<void*, void*>(0xe);
    new (&self->text_0x3c0) UnkMapText_lb37c90();
    new (&self->id_0x498) UnkEmptyStrId();
    new (&self->id_0x4a0) UnkEmptyStrId();
    new (&self->id_0x4a8) UnkEmptyStrId();
    self->field_0x4b0 = 0;
    self->field_0x4b4 = 0;
    new (&self->id_0x4b8) UnkEmptyStrId();
    self->field_0x4c0 = 0;
    self->field_0x4c8 = 0;
    new (&self->field_0x4d0) UnkString100_lb37c90();
    new (&self->text_0x618) UnkMapText_lb37c90();
    new (&self->text_0x6f8) UnkMapText_lb37c90();
    new (&self->text_0x7d0) UnkMapText_lb37c90();
    self->field_0x8a8 = 0;
    self->field_0x8b0 = 0;
    self->field_0x8b4 = true;
    new (&self->field_0x8b8) CRntVector<void*>(0xf);
    new (&self->id_0x8e0) UnkEmptyStrId();
    self->field_0x8e9 = false;
    new (&self->field_0x8f0) CRntVector<void*>(0xf);
    new (&self->machine) UnkMapStateMachine_lb37c90();
    new (&self->states[0]) UnkMapState_lb37c90(1);
    new (&self->states[1]) UnkMapState_lb37c90(2);
    new (&self->states[2]) UnkMapState_lb37c90(3);
    new (&self->states[3]) UnkMapState_lb37c90(4);
    for (u64& value : self->field_0xb88)
        value = 0;
    fn_7100b38610(reinterpret_cast<UnkNamedWithEmptyId*>(self->panel_0xba8));
    new (&self->panel_0xcb0) UnkMapIdPanel_lb37c90();
    new (&self->panel_0xdb8) UnkMapWordPanel_lb37c90<g_unk_7101a9c990>();
    new (&self->panel_0xeb0) UnkMapWordPanel_lb37c90<g_unk_7101a9c9e8>();
    fn_7100b3874c(reinterpret_cast<UnkNamedWithIdFlag*>(self->panel_0xfa8));
    new (&self->panel_0x10b0) UnkMapRangePanel_lb37c90();
    fn_7100b38894(reinterpret_cast<UnkMapMenuCallbacks_ovb0203*>(self));
}
