// Unit 2510: applies a target to a container's entries by two masks, or ORs its flags in.
// Names and layouts are placeholders.
#include "game/UnkTU2510.h"
#include "types.h"

struct UnkWeakTarget;
struct UnkHandleList_c782d0;

void fn_7100c782d0(void* self, UnkWeakTarget* target);
void fn_7100c787ec(void* self, UnkWeakTarget* target);
bool fn_7100c77e78(UnkHandleList_c782d0* self, UnkWeakTarget* target);

struct UnkMaskEntry {
    u8 pad_0x0[8];
    u32 mask;
    u8 pad_0xc[0x90 - 0xc];
};

struct UnkMaskTarget {
    virtual ~UnkMaskTarget();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual u32 vf_0x58();
    u8 pad_0x8[0x20];
    u8 useFlags;
};

struct UnkMaskContainer {
    u8 pad_0x0[0x5c];
    u32 flags;
    u8 pad_0x60[0x58];
    u32 count;
    UnkMaskEntry entries[1];
};

static void ApplyMasks(UnkMaskContainer* self, UnkMaskTarget* target, u32 maskA, u32 maskB) {
    if (target->useFlags) {
        u32 old = self->flags;
        self->flags = target->vf_0x58() | old;
        return;
    }
    UnkWeakTarget* t = reinterpret_cast<UnkWeakTarget*>(target);
    UnkMaskEntry* begin = self->entries;
    UnkMaskEntry* end = reinterpret_cast<UnkMaskEntry*>(reinterpret_cast<u8*>(begin) +
                                                        (u64)self->count * sizeof(UnkMaskEntry));
    for (UnkMaskEntry* e = begin; e != end; ++e) {
        u32 a = e->mask & maskA;
        u32 b = e->mask & maskB;
        if (a != 0 || b == 0 || fn_7100c77e78(reinterpret_cast<UnkHandleList_c782d0*>(e), t)) {
            if (b == 0 && a != 0)
                fn_7100c787ec(e, t);
        } else {
            fn_7100c782d0(e, t);
        }
    }
}

void fn_7100d5c888(void* owner, UnkColliderNode_A6_b70* collider, u32 maskA, u32 maskB) {
    ApplyMasks(static_cast<UnkMaskContainer*>(owner), reinterpret_cast<UnkMaskTarget*>(collider), maskA, maskB);
}
