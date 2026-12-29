// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "types.h"

struct UnkBehaviorTree_l3aa8e0;
bool fn_71003aa8e0(UnkBehaviorTree_l3aa8e0* self, f32 dt);

// The pending entry; its vtable is g_unk_7101a293d8.
struct Unk3_71003aa7c4 {
    virtual void vf_0x0();
    u32 state;                     // 0x8
    void* key;                     // 0x10
    Unk3_71003aa7c4* next;  // 0x18

    Unk3_71003aa7c4(void* k, u32 s) : state(s), key(k), next(nullptr) {}
    void* operator new(decltype(sizeof(0)), void* mem) { return mem; }
};

static inline bool Contains(const base::UnkLinkedList<Unk3_71003aa7c4>& list, void* key) {
    bool found = false;
    for (const Unk3_71003aa7c4* e = list.head; e; e = e->next) {
        const bool match = e->key == key;
        found |= match;
        if (match)
            break;
    }
    return found;
}

struct UnkBehaviorTree_l3aa7c4 {
    u8 pad_0x0[0x20];
    base::UnkLinkedList<Unk3_71003aa7c4> pending;  // 0x20
};

// Makes sure an entry with no node is pending (state 1), then steps the tree until it stops or the
// step limit is reached.
struct UnkHelper_7100369c44;  // the tree, as its caller names it (src/game/CBehaviorTreeAIComponent/fn_7100369c44.cpp)

void fn_71003aa7c4(UnkHelper_7100369c44* helper, f32 dt) {
    UnkBehaviorTree_l3aa7c4* self = reinterpret_cast<UnkBehaviorTree_l3aa7c4*>(helper);
    if (!Contains(self->pending, nullptr)) {
        void* mem = self->pending.allocator->Allocate(sizeof(Unk3_71003aa7c4), 8, self->pending.flags);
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
