// CInputComponent (tools/tu_map.py unit 1326): the constructor. Builds the component base, the input map,
// the "TEMP_INPUT" listener, the "TEMP_PAD_OBS" table, the action list and the three link arrays, then
// resets the input state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNamedRegistry.h"
#include "base/global/CRntVector.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/CComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkInputMap_l8717d4;
void fn_71008717d4(UnkInputMap_l8717d4* self, const char* key);
void fn_710086f350(void* self);

// An input action: only its pressed time is reset here.
struct UnkInputAction_l8715e8 {
    u8 pad_0x0[0x3c];
    u32 time;  // 0x3c
};

struct UnkInputActionNode_l8715e8 {
    UnkInputAction_l8715e8* action;
    UnkInputActionNode_l8715e8* next;
};

struct UnkInputActionList_l8715e8 {
    void* vtable;
    u32 count;                          // 0x8
    UnkInputActionNode_l8715e8* head;   // 0x10
    UnkInputActionNode_l8715e8* tail;   // 0x18
    base::IAllocator* allocator;        // 0x20
    u32 flags;                          // 0x28
};

struct UnkInputTable_l8715e8 {
    void** vtable;
    base::UnkNamedEntry name;  // 0x8
    u64 capacity;              // 0x38
    void* entries;             // 0x40
};

// Five button flags, cleared together.
struct UnkInputButtons_l8715e8 {
    bool a;  // 0x0
    bool b;  // 0x1
    bool c;  // 0x2
    bool d;  // 0x3
    bool e;  // 0x4
};

struct UnkInputComponent_l8715e8 {
    void** vtable;
    u8 pad_0x8[0x38];
    u8 map[0x9a0];               // 0x40
    u64 field_0x9e0;
    u32 field_0x9e8;
    u32 field_0x9ec;
    u64 field_0x9f0;
    u64 field_0x9f8;
    u8 pad_0xa00[4];
    f32 field_0xa04;
    f32 field_0xa08;
    f32 field_0xa0c;
    UnkAbilityInputListener listener;   // 0xa10
    UnkInputTable_l8715e8 table;        // 0xa58
    UnkInputActionList_l8715e8 actions; // 0xaa0
    u8 field_0xad0[0x34];
    UnkInputButtons_l8715e8 buttons;    // 0xb04
    u8 pad_0xb09[7];
    u8 field_0xb10[0xb0];
    u8 field_0xbc0[0xb0];
    base::global::CRntVector<void**> lists[3];  // 0xc70
    bool field_0xce8;
};
static_assert(__builtin_offsetof(UnkInputComponent_l8715e8, listener) == 0xa10, "layout");
static_assert(__builtin_offsetof(UnkInputComponent_l8715e8, buttons) == 0xb04, "layout");
static_assert(__builtin_offsetof(UnkInputComponent_l8715e8, field_0xb10) == 0xb10, "layout");
static_assert(__builtin_offsetof(UnkInputComponent_l8715e8, field_0xce8) == 0xce8, "layout");

void fn_71008715e8(UnkInputComponent_l8715e8* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = &g_unk_7101a7a568[2];
    fn_71008717d4(reinterpret_cast<UnkInputMap_l8717d4*>(self->map), "InputComponent");
    self->field_0xa04 = 0.0f;
    self->field_0xa08 = 0.0f;
    self->field_0xa0c = 0.0f;
    self->field_0x9e0 = 0;
    self->field_0x9e8 = 0;
    self->field_0x9ec = 0;
    self->field_0x9f0 = 0;
    self->field_0x9f8 = 0;

    self->listener.vtable = g_unk_7101a22878 + 2;
    CRntString_ConstructFromCString(&self->listener.name, "TEMP_INPUT");
    self->listener.capacity = 40;
    // An array of 40 0x1c-byte entries, after its element count.
    u64* block = static_cast<u64*>(AllocateArray(0x468, 5));
    *block = 40;
    self->listener.entries = block + 1;

    self->table.vtable = &g_unk_7101a7a710[2];
    CRntString_ConstructFromCString(&self->table.name, "TEMP_PAD_OBS");
    self->table.capacity = 32;
    self->table.entries = AllocateArray(0x80, 5);

    self->actions.vtable = g_unk_7101a7a730 + 0x10;
    self->actions.count = 0;
    self->actions.head = nullptr;
    self->actions.tail = nullptr;
    self->actions.allocator = GetDefaultAllocator();
    self->actions.flags = 0x13;

    fn_710086f350(self->field_0xad0);
    self->buttons = UnkInputButtons_l8715e8();
    fn_710002f4e4(self->field_0xb10);
    fn_710002f4e4(self->field_0xbc0);
    for (base::global::CRntVector<void**>& list : self->lists)
        new (&list) base::global::CRntVector<void**>(0xf);
    self->field_0xce8 = false;

    // Reset the input state.
    self->field_0x9e8 = 0;
    self->field_0x9e0 = 0;
    for (UnkInputActionNode_l8715e8* node = self->actions.head; node; node = node->next)
        node->action->time = 0;
    UnkInputButtons_l8715e8& buttons = self->buttons;
    if (buttons.a || buttons.e || buttons.d || buttons.b || buttons.c) {
        buttons = UnkInputButtons_l8715e8();
    }
}
