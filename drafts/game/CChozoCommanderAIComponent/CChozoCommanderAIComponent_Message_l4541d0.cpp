// CChozoCommanderAIComponent's unit: on message 2, checks whether the sender (an actor) is the one four lazily
// resolved links refer to, and reacts (fn_7100453eec / fn_710045457c) before notifying the manager.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkRecord_453eec;
void fn_7100453eec(UnkRecord_453eec* self);
void fn_710045457c(void* self);

struct UnkSender_l4541d0 {
    u8 pad_0x0[0x10];
    u32 kind;  // 0x10
};

struct UnkOwnerData_l4541d0 {
    u8 pad_0x0[0x200];
    UnkSender_l4541d0* sender;  // 0x200
};

struct UnkGlobalData_l4541d0 {
    u8 pad_0x0[0xb13];
    u8 flag;  // 0xb13
};

// A handle to an actor, resolved from its reflected source on first use.
struct UnkLink_l4541d0 {
    u8 source[0x28];
    u32 state;
    u32 pad_0x2c;
    base::CountedRef handle;

    WeakHandle* Handle() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return reinterpret_cast<WeakHandle*>(handle.ptr);
    }

    void* Actor() {
        WeakHandle* h = Handle();
        return h ? reinterpret_cast<void*>(h->target) : nullptr;
    }

    bool Matches(UnkSender_l4541d0* sender) {
        WeakHandle* h = Handle();
        if (h && h->target) {
            if (auto* data = static_cast<UnkOwnerData_l4541d0*>(fn_71004067a4(h->target)))
                return data->sender == sender;
        }
        return false;
    }

    UnkSender_l4541d0* Sender() {
        WeakHandle* h = Handle();
        if (h && h->target) {
            if (auto* data = static_cast<UnkOwnerData_l4541d0*>(fn_71004067a4(h->target)))
                return data->sender;
        }
        return nullptr;
    }
};

struct UnkChozoAI_l4541d0 {
    u8 pad_0x0[0x15d80];
    UnkLink_l4541d0 link_a;  // 0x15d80
    u8 pad_0x15db8[0x8];
    UnkLink_l4541d0 link_b;  // 0x15dc0
    u8 pad_0x15df8[0x40 - 0x8 + 0x8];
    u8 pad_0x15e38[0x8];
    UnkLink_l4541d0 link_c;  // 0x15e40
    u8 pad_0x15e78[0x8];
    UnkLink_l4541d0 link_d;  // 0x15e80
};
static_assert(__builtin_offsetof(UnkChozoAI_l4541d0, link_b) == 0x15dc0, "layout");
static_assert(__builtin_offsetof(UnkChozoAI_l4541d0, link_c) == 0x15e40, "layout");
static_assert(__builtin_offsetof(UnkChozoAI_l4541d0, link_d) == 0x15e80, "layout");

void fn_71004541d0(UnkChozoAI_l4541d0* self, UnkSender_l4541d0* sender, int message) {
    if (message != 2)
        return;
    if (!self->link_b.Matches(sender)) {
        if (self->link_c.Actor() || self->link_d.Actor()) {
            UnkSender_l4541d0* c = self->link_c.Sender();
            UnkSender_l4541d0* d = self->link_d.Sender();
            if (c != sender && d != sender)
                goto third;
        } else {
        third:
            if (!self->link_a.Matches(sender))
                return;
            if (!static_cast<UnkGlobalData_l4541d0*>(g_unk_7101d47330)->flag && sender->kind != 4)
                fn_710045457c(self);
            fn_7101199818(g_unk_7101d47330, self);
            return;
        }
    }
    fn_7100453eec(reinterpret_cast<UnkRecord_453eec*>(self));
    fn_7101199818(g_unk_7101d47330, self);
}
