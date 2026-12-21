// CCooldownXBossAIComponent unit: while the component is active, links its two lazily resolved targets and
// clears a flag on the second one's component; hooks a callback up to the first one's object.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU437.h"
#include "types.h"

char* fn_71004d57e8(char* p0, char* p1, char* p2);

struct UnkCooldownFlags_l4d3318 {
    u8 pad_0x0[0xb8];
    bool field_0xb8;
    u8 pad_0xb9;
    bool field_0xba;
};

struct UnkCooldownState_l4d3318 {
    u8 pad_0x0[0x503];
    u8 field_0x503;
};

struct UnkCooldownObject_l4d3318 {
    u8 pad_0x0[0x200];
    UnkCooldownState_l4d3318* state;  // 0x200
};

struct UnkCooldownCounted_l4d3318 : base::RefCounted {
    void* target;  // 0x10
};

// A link resolved from its source on first use (state 1 becomes 2).
struct UnkCooldownLink_l4d3318 {
    u8 source[0x28];
    u32 state;  // 0x28
    u32 pad_0x2c;
    base::CountedRef handle;  // 0x30

    UnkCooldownCounted_l4d3318* Resolve() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<UnkCooldownCounted_l4d3318*>(handle.ptr);
    }
    void* Target() {
        UnkCooldownCounted_l4d3318* counted = Resolve();
        return counted ? counted->target : nullptr;
    }
};

struct UnkCooldownBoss_l4d3318 {
    u8 pad_0x0[0x15798];
    UnkCooldownLink_l4d3318 first;  // 0x15798
    u8 pad_0x157c8[0x8];
    UnkCooldownLink_l4d3318 second;  // 0x157d8
    u8 pad_0x15810[0x15837 - 0x15810];
    bool active;  // 0x15837
};

void fn_71004d3318(UnkCooldownBoss_l4d3318* self) {
    void* object;
    if (self->active) {
        UnkCooldownCounted_l4d3318* link = self->second.Resolve();
        if (!link || !link->target) {
            if (self->first.state == 0)
                return;
            object = fn_71004067a4(self->first.Target());
        } else {
            object = fn_71004067a4(link->target);
            UnkCooldownCounted_l4d3318* counted = self->first.Resolve();
            if (counted && counted->target)
                fn_71007a9268(static_cast<UnkSideFound_b49*>(object), counted->target);
            UnkCooldownFlags_l4d3318* flags = reinterpret_cast<UnkCooldownFlags_l4d3318*>(g_unk_71726bc570);
            if (flags->field_0xb8 && flags->field_0xba) {
                counted = self->first.Resolve();
                if (counted && counted->target) {
                    UnkCooldownObject_l4d3318* other =
                        static_cast<UnkCooldownObject_l4d3318*>(fn_71004067a4(counted->target));
                    if (other && other->state)
                        other->state->field_0x503 = 0;
                }
            }
        }
    } else {
        if (self->first.state == 0)
            return;
        object = fn_71004067a4(self->first.Target());
    }
    if (object) {
        fn_71007a8280(object);
        fn_71011995c0(g_unk_7101d47330, UnkCallback_kr{self, reinterpret_cast<void (*)()>(fn_71004d57e8)});
    }
}
