// behaviortree::CEmmyPatrolBaseAction unit (803): after the base step, forgets the Emmy AI's targets and the
// watched set, plays a kind-5 block, and empties the action's and the AI's node lists. Names and layouts are placeholders.
#include <atomic>

#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/behaviortree/CEmmyPatrolAction.h"
#include "game/behaviortree/CEmmyStateAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkNodeAllocator_l51575c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void Free(void* node);
};

template <class Node>
struct UnkNodeList_l51575c {
    u32 count;
    Node* head;
    Node* tail;
    UnkNodeAllocator_l51575c* allocator;

    void Clear() {
        for (Node* node = head; node;) {
            Node* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkPatrolNode_l51575c {
    u8 pad_0x0[8];
    UnkPatrolNode_l51575c* next;
};

struct UnkEmmyNode_l51575c {
    u8 pad_0x0[0x20];
    UnkEmmyNode_l51575c* next;
};

struct UnkEmmyPatrolData_l51575c {
    u8 pad_0x0[0x58];
    UnkNodeList_l51575c<UnkEmmyNode_l51575c> nodes;  // 0x58
    u8 pad_0x78[0x18];
    std::atomic<void*> field_0x90;
    std::atomic<void*> field_0x98;

    void ForgetTargets() {
        field_0x98.store(nullptr, std::memory_order_relaxed);
        field_0x90.store(nullptr, std::memory_order_relaxed);
    }
};

struct UnkEmmyAI_l51575c : base::reflection::ReflectedObject {
    u8 pad_0x8[0x146c8];
    UnkEmmyPatrolData_l51575c patrol;  // 0x146d0
};
static_assert(__builtin_offsetof(UnkEmmyAI_l51575c, patrol) == 0x146d0, "layout");

struct UnkPatrolOwner_l51575c {
    u8 pad_0x0[0x240];
    UnkEmmyAI_l51575c* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* field_0x298;
};

struct UnkPatrolBase_l51575c {
    u8 pad_0x0[0x18];
    UnkPatrolOwner_l51575c* owner;
    u8 pad_0x20[0xc];
    s32 field_0x2c;
    u8 pad_0x30[8];
    UnkNodeList_l51575c<UnkPatrolNode_l51575c> list;  // 0x38
    u8 pad_0x58[0x50];
    u32 field_0xa8;
    u8 pad_0xac[0x24];
    u32 field_0xd0;
    u8 pad_0xd4[0x24];
    void* watch;  // 0xf8
    u8 pad_0x100[0x1c];
    bool field_0x11c;
};
static_assert(__builtin_offsetof(UnkPatrolBase_l51575c, field_0x11c) == 0x11c, "layout");

// The AI component when it is a CEmmyAIComponent, else null.
static inline UnkEmmyAI_l51575c* AsEmmy(UnkEmmyAI_l51575c* ai) {
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()) ? ai : nullptr;
}

void fn_710051575c(UnkPatrolBase_l51575c* self, u32 arg) {
    fn_710051db44(reinterpret_cast<UnkComponent_71005174e0*>(self), arg);
    if (UnkEmmyAI_l51575c* ai = AsEmmy(self->owner->ai)) {
        ai->patrol.ForgetTargets();
        if (self->watch) {
            fn_7100514b7c(self->watch, &self->watch);
            self->watch = nullptr;
        }
    }
    if (void* target = self->owner->field_0x298) {
        UnkParams params;
        __builtin_memset(params.field_0x8, 0, 13);
        __builtin_memset(params.field_0x20, 0, 16);
        params.field_0x30 = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x34 = 5;
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x18 = 0;
        params.field_0x1c = 1;
        fn_71006f4b0c(target, &params, 1);
    }
    self->field_0x11c = false;
    self->list.Clear();
    self->field_0x2c = -1;
    self->field_0xa8 = 0;
    self->field_0xd0 = 0;
    if (UnkEmmyAI_l51575c* emmy = AsEmmy(self->owner->ai))
        emmy->patrol.nodes.Clear();
}
