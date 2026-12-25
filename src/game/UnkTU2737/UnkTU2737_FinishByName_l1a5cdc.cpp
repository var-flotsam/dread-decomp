// UnkTU2737 (unit 2737): finishes every object with a given name and drops the waiting ones with that name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2737.h"
#include "types.h"
#include "base/global/CRntString.h"
#include "game/UnkObj_71011a50cc.h"

struct UnkScheduler_b0253;
struct UnkTimed_b0253;

const char* fn_7101073c20(UnkTimed_b0253* object);

struct Unk0_71011a5cdc {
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

struct Unk2_71011a5cdc {
    UnkTimed_b0253* value;  // 0x0
    Unk2_71011a5cdc* next;  // 0x8
};

struct UnkScheduler_71011a5cdc {
    u8 pad_0x0[0x10];
    Unk2_71011a5cdc* head;       // 0x10
    u8 pad_0x18[0x20];
    u32 count;                   // 0x38
    Unk2_71011a5cdc* pendingHead;  // 0x40
    Unk2_71011a5cdc* pendingTail;  // 0x48
    Unk0_71011a5cdc* allocator;    // 0x50
};

using base::global::CRntString;

void fn_71011a5cdc(UnkObj_71011a50cc* scheduler, const CRntString& string) {
    UnkScheduler_71011a5cdc* self = reinterpret_cast<UnkScheduler_71011a5cdc*>(scheduler);
    const CRntString* name = &string;
    for (Unk2_71011a5cdc* n = self->head; n; n = n->next) {
        if (CRntString_EqualsCString(name, fn_7101073c20(n->value)))
            fn_71011a5958(reinterpret_cast<UnkScheduler_b0253*>(self), n->value);
    }
    Unk2_71011a5cdc* node = self->pendingHead;
    while (node) {
        if (CRntString_EqualsCString(name, fn_7101073c20(node->value))) {
            // Unlink the matching node, found again from the head.
            Unk2_71011a5cdc* prev = nullptr;
            Unk2_71011a5cdc* cur = self->pendingHead;
            Unk2_71011a5cdc* next;
            Unk2_71011a5cdc* last = nullptr;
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
