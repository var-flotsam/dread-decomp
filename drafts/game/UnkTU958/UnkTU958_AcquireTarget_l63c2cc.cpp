// Unit 958: picks the nearest eligible entity from the list at +0x40 and, when it is the given actor, keeps
// a weak reference to it. Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassCrazyTrack.h"
#include "reflected/CCharClassIgnoreAITrack.h"
#include "reflected/CCharClassPushTrack.h"
#include "types.h"

struct UnkAiComp_l63c2cc {
    void** vtable;
    u8 pad_0x8[0x121e - 8];
    u8 field_0x121e;
    u8 pad_0x121f[0x14770 - 0x121f];
    s32 field_0x14770;
};

struct UnkCandidate_l63c2cc {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* field_0x220;
    u8 pad_0x228[0x240 - 0x228];
    UnkAiComp_l63c2cc* field_0x240;
    u8 pad_0x248[0x2c8 - 0x248];
    void* field_0x2c8;
};

struct UnkCandidateItem_l63c2cc {
    u8 pad_0x0[0x10];
    UnkCandidate_l63c2cc* actor;
};

struct UnkCandidateNode_l63c2cc {
    UnkCandidateItem_l63c2cc* item;
    UnkCandidateNode_l63c2cc* next;
};

struct UnkKnownRow_l63c2cc {
    u8 pad_0x0[0x20];
    WeakHandle* handle;
    u8 pad_0x28[0x8];
};

struct UnkTargeter_l63c2cc {
    u8 pad_0x0[8];
    UnkKnownRow_l63c2cc* known;  // 0x8
    u32 known_count;             // 0x10
    u8 pad_0x14[0x40 - 0x14];
    UnkCandidateNode_l63c2cc* candidates;  // 0x40
    u8 pad_0x48[0xa8 - 0x48];
    WeakHandle* handle;  // 0xa8
    u8 pad_0xb0[4];
    f32 cooldown;  // 0xb4
};

typedef bool (*UnkProbeFn_l63c2cc)(UnkAiComp_l63c2cc*, u32, void*, void*, u32, u32, void*, void*);

static inline bool IsEligible(UnkCandidate_l63c2cc* c) {
    UnkAnimationComponent* cls = c->field_0x220;
    if (!cls)
        return false;
    if (fn_710117b348(cls, CCharClassCrazyTrack::refl_GetClass()))
        return false;
    if (fn_710117b348(cls, fn_7100d253f8()) || fn_710117b348(cls, CCharClassIgnoreAITrack::refl_GetClass()))
        return false;
    return fn_7100d7bea0(reinterpret_cast<UnkActor*>(c), 0);
}

bool fn_710063c2cc(UnkTargeter_l63c2cc* self, UnkActor* target) {
    if (!target)
        return false;
    if (self->cooldown > 0.0f)
        return false;
    UnkWeakTarget* current = self->handle ? self->handle->target : nullptr;
    if (current == reinterpret_cast<UnkWeakTarget*>(target))
        return true;
    if (!fn_7100d7c990(target))
        return false;
    if (self->handle && self->handle->target)
        return false;

    UnkActor* origin = fn_7100d7c990(target);
    f32 ox = origin->field_0x44, oy = origin->field_0x54, oz = origin->field_0x64;
    UnkCandidate_l63c2cc* best = nullptr;
    f32 bestDist = 3.4028235e38f;
    s32 bestPriority = -1;
    for (UnkCandidateNode_l63c2cc* node = self->candidates; node; node = node->next) {
        UnkCandidate_l63c2cc* c = node->item ? node->item->actor : nullptr;
        UnkAiComp_l63c2cc* ai = c->field_0x240;
        if (ai) {
            if (!fn_710009d50c(static_cast<const base::reflection::CType*>(
                                   reinterpret_cast<const base::reflection::CType*(*)(void*)>(ai->vtable[0])(ai)),
                               fn_7100638be0()))
                ai = nullptr;
        }
        bool ok = IsEligible(c);
        bool frozen = c->field_0x2c8 && fn_71007f9f20(c->field_0x2c8);
        if (!ok || frozen)
            continue;
        if (!ai->field_0x121e)
            continue;
        UnkKnownRow_l63c2cc* row = nullptr;
        for (u32 i = 0; i < self->known_count; ++i) {
            WeakHandle* h = self->known[i].handle;
            if ((h ? h->target : nullptr) == reinterpret_cast<UnkWeakTarget*>(c)) {
                row = &self->known[i];
                break;
            }
        }
        if (!row)
            continue;
        u64 out[2] = {0, 0};
        if (!reinterpret_cast<UnkProbeFn_l63c2cc>(ai->vtable[0x448 / 8])(ai, 1, &out[1], &out[0], 3, 1, nullptr, nullptr))
            continue;
        s32 priority = ai->field_0x14770;
        if (bestPriority < priority) {
            bestPriority = priority;
            bestDist = 3.4028235e38f;
        }
        if (priority < bestPriority)
            continue;
        f32 dx = ox - c->field_0x44;
        f32 dy = oy - c->field_0x54;
        f32 dz = oz - c->field_0x64;
        f32 d = dx * dx + dy * dy + dz * dz;
        if (d < bestDist) {
            bestDist = d;
            best = c;
        }
    }
    if (reinterpret_cast<UnkActor*>(best) != target)
        return false;

    WeakHandle* handle = GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(target));
    if (self->handle != handle)
        AssignRef(&self->handle, handle);
    return true;
}
