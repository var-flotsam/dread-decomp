// UnkTU811 (CEmmyAIComponent's unit): the E.M.M.I.'s answer to a hit; a hit from the player or a moving
// source also turns the E.M.M.I. to its attacker.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CGrabComponent.h"
#include "game/CHeatableShieldComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU794.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::global::CStrId;

void* fn_7100554660(void* object);

struct UnkDamageKind_l5542c0 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};
__attribute__((visibility("hidden"))) extern UnkDamageKind_l5542c0* g_unk_71726e1f98;

struct UnkDamageSourceRef_l5542c0 {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

struct UnkDamageInfo_l5542c0 {
    u8 pad_0x0[0x18];
    u64 kind;  // 0x18
};

struct UnkDamageEvent_l5542c0 {
    u8 pad_0x0[0x8];
    UnkDamageSourceRef_l5542c0* source;  // 0x8
    u8 pad_0x10[0x50];
    UnkDamageInfo_l5542c0* info;          // 0x60
    u8 pad_0x68[0x4c];
    u32 flags;                            // 0xb4
};

struct UnkDamageParams_l5542c0 {
    u8 pad_0x0[0x50];
    f32 field_0x50;
};

struct UnkDamageOwner_l5542c0 {
    u8 pad_0x0[0x1b8];
    UnkDamageParams_l5542c0* params;      // 0x1b8
    u8 pad_0x1c0[0x60];
    UnkStruct_710117af10* animation;      // 0x220
    u8 pad_0x228[0x38];
    void* grab;                           // 0x260
};

struct UnkWeakRef_l5542c0 {
    u8 pad_0x0[0x10];
    void* target;  // 0x10
};

struct UnkEmmyRecord_l5542c0 {
    UnkWeakRef_l5542c0* handle;
    u32 state;      // 0x8
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u8 pad_0x18[0x2];
    bool field_0x1a;
    u8 pad_0x1b[0x40 - 0x1b];
    u8 field_0x40;
    u8 pad_0x41[0x3];
    u32 field_0x44;
    u32 field_0x48;
    u32 field_0x4c;
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
};

struct UnkEmmyAI_l5542c0 {
    u8 pad_0x0[0x30];
    UnkDamageOwner_l5542c0* owner;  // 0x30
    u8 pad_0x38[0x14b40 - 0x38];
    UnkEmmyRecord_l5542c0 record;   // 0x14b40
    u8 pad_0x14b9c[0x27720 - 0x14b40 - sizeof(UnkEmmyRecord_l5542c0)];
    bool patrolPending;             // 0x27720
    u8 pad_0x27721[0x29ef0 - 0x27721];
    u32 grabMode;                   // 0x29ef0
    u8 pad_0x29ef4[0x4];
    u32 field_0x29ef8;              // 0x29ef8
};
static_assert(__builtin_offsetof(UnkEmmyAI_l5542c0, patrolPending) == 0x27720, "UnkEmmyAI_l5542c0 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l5542c0, field_0x29ef8) == 0x29ef8, "UnkEmmyAI_l5542c0 layout");

// Whether the hit is of the grab-counter kind.
static inline bool IsCounterHit(const UnkDamageEvent_l5542c0* event) {
    return g_unk_71726e1f98->id == event->info->kind;
}

// Whether the owner plays the animation of Samus winning the grab counter.
extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The static below in the unit's block, and its guard.
struct UnkCounterWinStatics_l5542c0 {
    base::global::StrIdBase win;
    u64 guard;  // 0x8
};
extern UnkCounterWinStatics_l5542c0 g_unk_71726e22c8 __attribute__((visibility("hidden")));

static inline bool PlaysCounterWin(UnkEmmyAI_l5542c0* self) {
    UnkCounterWinStatics_l5542c0& statics = g_unk_71726e22c8;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&statics.guard)) {
            new (static_cast<void*>(&statics.win)) CStrId("grabemmysamusqte1win", true);
            __cxa_atexit(CStrId_Destroy, &statics.win, g_unk_7101a19000);
            __cxa_guard_release(&statics.guard);
        }
    }
    return CAnimationComponent_IsPlayingActionNameContaining(self->owner->animation,
                         reinterpret_cast<UnkCls_710117af10**>(&statics.win), false);
}

u32 fn_71005542c0(UnkEmmyAI_l5542c0* self, UnkDamageEvent_l5542c0* event) {
    if (!fn_7100d7bea0(reinterpret_cast<UnkActor*>(self->owner), 1))
        return 1;

    UnkEmmyRecord_l5542c0* record = &self->record;
    u32 partResult = 0;
    if (UnkDoorLifePart_b56* part = fn_71005012bc(reinterpret_cast<UnkDoorLifeOwner_b56*>(self->owner)))
        partResult = fn_710086bf60(part, reinterpret_cast<UnkDoorHit_l8ca3f8*>(event));

    u32 result = fn_7101105e44(reinterpret_cast<UnkSluggerAI*>(self), reinterpret_cast<UnkSluggerEvent*>(event));
    if (!result) {
        if (self->patrolPending) {
            result = 2;
        } else if (event->flags & 0xe) {
            if ((event->flags & 0x80) && IsCounterHit(event) && !PlaysCounterWin(self)) {
                switch (self->grabMode) {
                default:
                    result = 0;
                    break;
                case 0:
                    result = 1;
                    break;
                case 1:
                    if (self->owner->grab && fn_710113d83c(self->owner->grab)) {
                        result = 6;
                        break;
                    }
                    if (event->flags & 0x400)
                        fn_71008c1538(reinterpret_cast<UnkRequest*>(event), self->owner->params->field_0x50);
                    result = 0;
                    break;
                }
            } else {
                result = 2;
            }
        } else if (self->grabMode == 0 && (event->flags & 0x80) && IsCounterHit(event) && !PlaysCounterWin(self)) {
            self->field_0x29ef8 = 0;
            result = 12;
        } else {
            result = partResult ? partResult : 2;
        }
    }

    if (record->state == 2)
        return result;
    if (!event->source || !event->source->object)
        return result;
    if (!fn_7100df5c38(g_unk_7101d47310, event->source->object) &&
        !fn_7100554660(event->source ? event->source->object : nullptr))
        return result;

    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (fn_710054782c(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self)))
        return result;
    fn_7100546a30(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self), 1, reinterpret_cast<UnkActor*>(player), nullptr);
    if (record->handle && record->handle->target) {
        const u32 value = record->field_0xc;
        record->field_0x4c = 0;
        record->field_0x50 = value;
        record->field_0x44 = record->field_0x10;
        record->field_0x48 = record->field_0x14;
        if (record->field_0x1a)
            record->field_0x58 = value;
        if (record->field_0x40 != 1) {
            record->field_0x40 = 1;
            fn_7100552324(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self));
        }
    }
    fn_71005479a0(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self));
    return result;
}
