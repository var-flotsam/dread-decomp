// Unit 958: picks the nearest candidate of the highest priority from the list at +0x40 and, when it is
// the given actor, keeps a weak reference to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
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

struct UnkAiComp_l63c2cc : base::reflection::ReflectedObject {
    typedef bool (*ProbeFn)(UnkAiComp_l63c2cc*, u32, const base::math::CVector2D&, const base::math::CVector2D&, u32,
                            u32, void*, void*);
    struct VTable {
        u8 pad_0x0[0x448];
        ProbeFn probe;  // 0x448
    };

    u8 pad_0x8[0x121e - 0x8];
    u8 field_0x121e;
    u8 pad_0x121f[0x14770 - 0x121f];
    s32 field_0x14770;

    bool Probe(u32 mode, const base::math::CVector2D& first, const base::math::CVector2D& second) {
        const VTable* table = *reinterpret_cast<const VTable* const*>(this);
        return table->probe(this, mode, first, second, 3, 1, nullptr, nullptr);
    }
};

struct UnkCandidate_l63c2cc {
    u8 pad_0x0[0x44];
    f32 pos_x;  // 0x44
    u8 pad_0x48[0xc];
    f32 pos_y;  // 0x54
    u8 pad_0x58[0xc];
    f32 pos_z;  // 0x64
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkAiComp_l63c2cc* ai;  // 0x240
    u8 pad_0x248[0x2c8 - 0x248];
    void* frozen;  // 0x2c8
};

struct UnkCandidateItem_l63c2cc {
    u8 pad_0x0[0x10];
    UnkCandidate_l63c2cc* actor;  // 0x10
};

struct UnkCandidateNode_l63c2cc {
    UnkCandidateItem_l63c2cc* item;
    UnkCandidateNode_l63c2cc* next;
};

struct UnkKnownRow_l63c2cc {
    u8 pad_0x0[0x20];
    WeakHandle* handle;  // 0x20
    u8 pad_0x28[0x8];
};

struct UnkTargeter_l63c2cc {
    u8 pad_0x0[0x8];
    UnkKnownRow_l63c2cc* known;  // 0x8
    u32 known_count;             // 0x10
    u8 pad_0x14[0x40 - 0x14];
    UnkCandidateNode_l63c2cc* candidates;  // 0x40
    u8 pad_0x48[0xa8 - 0x48];
    WeakHandle* handle;  // 0xa8
    u8 pad_0xb0[0x4];
    f32 cooldown;  // 0xb4

    UnkKnownRow_l63c2cc* FindKnown(const UnkWeakTarget* target) const {
        for (UnkKnownRow_l63c2cc *row = known, *end = known + known_count; row != end; ++row) {
            if ((row->handle ? row->handle->target : nullptr) == target)
                return row;
        }
        return nullptr;
    }
};

static inline bool IsTargetable_l63c2cc(UnkCandidate_l63c2cc* actor) {
    UnkAnimationComponent* animation = actor->animation;
    if (!animation)
        return false;
    if (fn_710117b348(animation, CCharClassCrazyTrack::refl_GetClass()))
        return false;
    if (fn_710117b348(animation, fn_7100d253f8()) ||
        fn_710117b348(animation, CCharClassIgnoreAITrack::refl_GetClass()))
        return false;
    return fn_7100d7bea0(reinterpret_cast<UnkActor*>(actor), 0);
}

static inline f32 Square_l63c2cc(f32 value) {
    return value * value;
}

bool fn_710063c2cc(void* registry, UnkActor* target) {
    auto* self = static_cast<UnkTargeter_l63c2cc*>(registry);
    const f32 cooldown = self->cooldown;
    if (!target || cooldown > 0.0f)
        return false;
    UnkWeakTarget* wanted = reinterpret_cast<UnkWeakTarget*>(target);
    if ((self->handle ? self->handle->target : nullptr) == wanted)
        return true;
    if (!fn_7100d7c990(target))
        return false;
    if (self->handle && self->handle->target)
        return false;

    const UnkCandidate_l63c2cc* origin = reinterpret_cast<UnkCandidate_l63c2cc*>(fn_7100d7c990(target));
    const f32 origin_x = origin->pos_x;
    const f32 origin_y = origin->pos_y;
    const f32 origin_z = origin->pos_z;
    UnkCandidate_l63c2cc* best = nullptr;
    s32 best_priority = -1;
    f32 best_distance = 3.4028235e38f;
    for (UnkCandidateNode_l63c2cc* node = self->candidates; node; node = node->next) {
        UnkCandidate_l63c2cc* actor = node->item ? node->item->actor : nullptr;
        UnkAiComp_l63c2cc* ai = actor->ai;
        if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100638be0()))
            ai = nullptr;
        const bool targetable = IsTargetable_l63c2cc(actor);
        const bool frozen = actor->frozen && fn_71007f9f20(actor->frozen);
        if (!targetable)
            continue;
        if (frozen || !ai->field_0x121e || !self->FindKnown(reinterpret_cast<UnkWeakTarget*>(actor)) ||
            !ai->Probe(1, base::math::CVector2D{}, base::math::CVector2D{}))
            continue;
        if (best_priority < ai->field_0x14770) {
            best_priority = ai->field_0x14770;
            best_distance = 3.4028235e38f;
        }
        if (ai->field_0x14770 < best_priority)
            continue;
        const f32 x = actor->pos_x;
        const f32 y = actor->pos_y;
        const f32 z = actor->pos_z;
        const f32 distance =
            Square_l63c2cc(origin_x - x) + Square_l63c2cc(origin_y - y) + Square_l63c2cc(origin_z - z);
        if (distance < best_distance) {
            best_distance = distance;
            best = actor;
        }
    }
    if (reinterpret_cast<UnkActor*>(best) != target)
        return false;

    WeakHandle* handle = GetWeakHandle(wanted);
    AssignRef(&self->handle, handle);
    return true;
}
