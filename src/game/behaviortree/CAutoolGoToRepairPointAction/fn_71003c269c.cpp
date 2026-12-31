// behaviortree::CAutoolGoToRepairPointAction's unit (tools/tu_map.py): the action's constructor. After the
// action base constructor it builds its six numbered states, the state machine at +0x2d0 and the listener at
// +0x380, then calls the node's slot 0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/CAbilityGhostAura.h"
#include "game/UnkBehaviorTree.h"
#include "game/behaviortree/CAutoolGoToRepairPointAction.h"
#include "types.h"

extern void* g_unk_7101a2d048[];

struct UnkAutoolCallback_l3c269c {
    void* context;
    void (*function)();
    UnkAutoolCallback_l3c269c() : context(nullptr), function(nullptr) {}
};

// What a state keeps of the object it is entered with.
struct UnkAutoolArgument_l3c269c {
    void* value;
    const char* type;
    u32 kind;
    u32 by_ref;
    UnkAutoolArgument_l3c269c() : value(nullptr), type(nullptr), kind(2), by_ref(1) {}
};

// The states' base class (vtable g_unk_7101a2d0a0, as the destructor restores it).
struct UnkAutoolStateBase_l3c269c {
    void** vtable;
    void* machine;
    u32 id;                              // 0x10
    UnkAutoolArgument_l3c269c argument;  // 0x18

    UnkAutoolStateBase_l3c269c(void** table, u32 i) : machine(nullptr), id(i) { vtable = table; }
};

struct UnkAutoolState_l3c269c : UnkAutoolStateBase_l3c269c {
    UnkAutoolCallback_l3c269c callbacks[4];  // 0x30

    explicit UnkAutoolState_l3c269c(u32 i) : UnkAutoolStateBase_l3c269c(&g_unk_7101a2d048[2], i) {}
};
static_assert(sizeof(UnkAutoolState_l3c269c) == 0x70, "layout");

struct UnkAutoolMachine_l3c269c {
    void** vtable;
    void* owner;
    void* current;
    void* previous;
    u32 count;
    u32 states[0x20];  // pointers to the states, 4-byte aligned
    u32 pending;       // 0xa4
    bool busy;         // 0xa8
    bool field_0xa9;

    UnkAutoolMachine_l3c269c()
        : vtable(&g_unk_7101a2d008[2]),
          owner(nullptr),
          current(nullptr),
          previous(nullptr),
          count(0),
          pending(7),
          busy(false),
          field_0xa9(false) {}
};
static_assert(sizeof(UnkAutoolMachine_l3c269c) == 0xb0, "layout");

struct UnkAutoolListener_l3c269c {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    void* link;  // 0x18
    s64 field_0x20;
    s64 field_0x28;

    UnkAutoolListener_l3c269c()
        : vtable(&g_unk_7101a22d48[2]), field_0x8(0), field_0x10(0), link(nullptr), field_0x20(-1), field_0x28(-1) {}
};

struct UnkAutoolGoToRepairPoint_l3c269c : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    UnkAutoolState_l3c269c states[6];    // 0x30
    UnkAutoolMachine_l3c269c machine;    // 0x2d0
    UnkAutoolListener_l3c269c listener;  // 0x380
};
static_assert(__builtin_offsetof(UnkAutoolGoToRepairPoint_l3c269c, listener) == 0x380, "layout");

// The node as its virtual interface sees it.
struct UnkAutoolNode_l3c269c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
};

void fn_71003c269c(void* object) {
    auto* self = static_cast<UnkAutoolGoToRepairPoint_l3c269c*>(object);
    fn_7100393e68(self);
    self->vtable = &g_unk_7101a2cf58[2];
    for (u32 i = 0; i < 6; ++i)
        new (&self->states[i]) UnkAutoolState_l3c269c(i + 1);
    new (&self->machine) UnkAutoolMachine_l3c269c();
    new (&self->listener) UnkAutoolListener_l3c269c();
    reinterpret_cast<UnkAutoolNode_l3c269c*>(self)->vf_0x18();
}
