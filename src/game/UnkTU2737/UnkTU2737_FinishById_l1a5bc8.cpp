// UnkTU2737 (unit 2737): finishes every object with a given id and drops the waiting ones with that id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2737.h"
#include "types.h"
#include "game/UnkObj_71011a50cc.h"

struct UnkScheduler_b0253;
struct UnkTimed_b0253;

struct UnkTimed_71011a5bc8 {
    u32 id;  // 0x0
};

struct Unk0_71011a5bc8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(void* node);
};

struct Unk2_71011a5bc8 {
    UnkTimed_71011a5bc8* value;  // 0x0
    Unk2_71011a5bc8* next;       // 0x8
};

struct UnkScheduler_71011a5bc8 {
    u8 pad_0x0[0x10];
    Unk2_71011a5bc8* head;         // 0x10
    u8 pad_0x18[0x20];
    u32 count;                     // 0x38
    Unk2_71011a5bc8* pendingHead;  // 0x40
    Unk2_71011a5bc8* pendingTail;  // 0x48
    Unk0_71011a5bc8* allocator;    // 0x50
};

void fn_71011a5bc8(UnkObj_71011a50cc* scheduler, u32 id) {
    UnkScheduler_71011a5bc8* self = reinterpret_cast<UnkScheduler_71011a5bc8*>(scheduler);
    for (Unk2_71011a5bc8* n = self->head; n; n = n->next) {
        if (n->value->id == id)
            fn_71011a5958(reinterpret_cast<UnkScheduler_b0253*>(self), reinterpret_cast<UnkTimed_b0253*>(n->value));
    }
    Unk2_71011a5bc8* node = self->pendingHead;
    while (node) {
        if (node->value->id == id) {
            // Unlink the matching node, found again from the head.
            Unk2_71011a5bc8* prev = nullptr;
            Unk2_71011a5bc8* cur = self->pendingHead;
            Unk2_71011a5bc8* next;
            Unk2_71011a5bc8* last = nullptr;
            for (;;) {
                if (!cur)
                    return;
                prev = last;
                next = cur->next;
                if (cur == node)
                    break;
                last = cur;
                cur = next;
            }
            if (prev) {
                prev->next = next;
                if (self->pendingTail == node)
                    self->pendingTail = prev;
            } else {
                self->pendingHead = next;
            }
            if (--self->count == 0) {
                self->pendingHead = nullptr;
                self->pendingTail = nullptr;
            }
            self->allocator->vf_0x48(node);
            node = next;
        } else {
            node = node->next;
        }
    }
}
