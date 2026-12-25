// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBehaviorTree_l3aa8e0;
bool fn_71003aa8e0(UnkBehaviorTree_l3aa8e0* self, f32 dt);

struct Unk0_71003aa7c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* vf_0x40(u64 size, u64 align, u32 flags);
};

// The pending entry; its vtable is g_unk_7101a293d8.
struct Unk3_71003aa7c4 {
    virtual void vf_0x0();
    u32 state;                     // 0x8
    void* key;                     // 0x10
    Unk3_71003aa7c4* next;  // 0x18

    Unk3_71003aa7c4(void* k, u32 s) : state(s), key(k), next(nullptr) {}
    void* operator new(decltype(sizeof(0)), void* mem) { return mem; }
};

struct UnkPendingList_l3aa7c4 {
    u32 count;                        // 0x0
    Unk3_71003aa7c4* head;     // 0x8
    Unk3_71003aa7c4* tail;     // 0x10
    Unk0_71003aa7c4* allocator;  // 0x18
    u32 flags;                        // 0x20

    bool Contains(void* key) const {
        bool found = false;
        for (const Unk3_71003aa7c4* e = head; e; e = e->next) {
            const bool match = e->key == key;
            found |= match;
            if (match)
                break;
        }
        return found;
    }

    void PushBack(Unk3_71003aa7c4* node) {
        if (count == 0) {
            head = node;
            tail = node;
            count = 1;
        } else {
            tail->next = node;
            node->next = nullptr;
            tail = node;
            ++count;
        }
    }
};

struct UnkBehaviorTree_l3aa7c4 {
    u8 pad_0x0[0x20];
    UnkPendingList_l3aa7c4 pending;  // 0x20
};

// Makes sure an entry with no node is pending (state 1), then steps the tree until it stops or the
// step limit is reached.
struct UnkHelper_7100369c44;  // the tree, as its caller names it (src/game/CBehaviorTreeAIComponent/fn_7100369c44.cpp)

void fn_71003aa7c4(UnkHelper_7100369c44* helper, f32 dt) {
    UnkBehaviorTree_l3aa7c4* self = reinterpret_cast<UnkBehaviorTree_l3aa7c4*>(helper);
    if (!self->pending.Contains(nullptr)) {
        void* mem = self->pending.allocator->vf_0x40(sizeof(Unk3_71003aa7c4), 8, self->pending.flags);
        if (mem)
            self->pending.PushBack(new (mem) Unk3_71003aa7c4(nullptr, 1));
    }
    for (u32 i = 0; fn_71003aa8e0(reinterpret_cast<UnkBehaviorTree_l3aa8e0*>(self), dt) && i < 400; ++i) {
        if (i >= 399) {
            // The step limit was reached: flagged once (the flag is the byte at 0x71726bc3f1).
            static bool reached = false;
            if (!reached)
                reached = true;
        }
    }
}
