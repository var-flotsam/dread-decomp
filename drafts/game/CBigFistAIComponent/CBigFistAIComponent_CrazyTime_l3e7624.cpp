// CBigFistAIComponent unit: the time (in seconds) at which the current "crazy" animation's crazy tracks end,
// cut short by its first auto-lock-on-forbidden track; -1 without animations, 0 without the animation.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "reflected/CCharClassAutoLockOnForbiddenTrack.h"
#include "reflected/CCharClassCrazyTrack.h"
#include "types.h"

struct UnkTimelineEntry_ovb0044 {
    void* vtable;
    u64 id;     // 0x8
    f32 start;  // 0x10
    f32 end;    // 0x14
};

struct UnkTimelineEntries_ovb0044;

// A run of entries: the first and how many (returned in memory: its copy is user-written).
struct UnkTimelineRun_ovb0044 {
    UnkTimelineEntry_ovb0044** first;
    s64 count;

    UnkTimelineRun_ovb0044(UnkTimelineEntry_ovb0044** f, s64 n) : first(f), count(n) {}
    UnkTimelineRun_ovb0044(const UnkTimelineRun_ovb0044& o) : first(o.first), count(o.count) {}
};

UnkTimelineRun_ovb0044 fn_710006b990(UnkTimelineEntries_ovb0044* self, u64 id);

struct UnkAnimTiming;
f32 fn_7100b8af0c(f32 frames, const UnkAnimTiming* timing);  // frames -> seconds

struct UnkBigFistTimeline_l3e7624 {
    u8 pad_0x0[0x24];
    s32 frame_count;  // 0x24
    u8 pad_0x28[0x148];
    u8 tracks[1];  // 0x170

    UnkTimelineRun_ovb0044 Tracks(const base::reflection::CClass* cls) {
        return fn_710006b990(reinterpret_cast<UnkTimelineEntries_ovb0044*>(tracks), reinterpret_cast<u64>(cls));
    }
    f32 Seconds(f32 frames) { return fn_7100b8af0c(frames, reinterpret_cast<const UnkAnimTiming*>(this)); }
};
static_assert(__builtin_offsetof(UnkBigFistTimeline_l3e7624, tracks) == 0x170, "layout");

struct UnkBigFistOwner_l3e7624 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animations;  // 0x220
};

struct UnkBigFistAI_l3e7624;
struct UnkBigFistAIVtable_l3e7624 {
    void* pad_0x0[0x1d0 / 8];
    base::global::CStrId (*crazy_animation)(UnkBigFistAI_l3e7624* self);  // 0x1d0
};

struct UnkBigFistAI_l3e7624 {
    UnkBigFistAIVtable_l3e7624* vtable;
    u8 pad_0x8[0x28];
    UnkBigFistOwner_l3e7624* owner;  // 0x30

    base::global::CStrId CrazyAnimation() { return vtable->crazy_animation(this); }
};

f32 fn_71003e7624(UnkBigFistAI_l3e7624* self) {
    UnkStruct_7101176ea8* animations = self->owner->animations;
    if (!animations)
        return -1.0f;

    // The key of the crazy animation: "crazyend" when it has none.
    u64 key;
    {
        base::global::CStrId name = self->CrazyAnimation();
        if (name.data == &g_string_pool->empty)
            key = StringCrc64("crazyend", 8);
        else
            key = self->CrazyAnimation().data->Key();
    }

    auto* timeline = static_cast<UnkBigFistTimeline_l3e7624*>(fn_7101176d34(animations, reinterpret_cast<void*>(key)));
    if (!timeline)
        return 0.0f;

    f32 last_end = 0.0f;
    {
        UnkTimelineRun_ovb0044 crazy = timeline->Tracks(CCharClassCrazyTrack::refl_GetClass());
        for (UnkTimelineEntry_ovb0044 **it = crazy.first, **end = crazy.first + crazy.count; it != end; ++it)
            last_end = (*it)->end > last_end ? (*it)->end : last_end;
    }
    f32 end_time = timeline->Seconds(last_end);

    f32 first_start = (f32)(timeline->frame_count - 1) + 1.0f;
    {
        UnkTimelineRun_ovb0044 forbidden = timeline->Tracks(CCharClassAutoLockOnForbiddenTrack::refl_GetClass());
        for (UnkTimelineEntry_ovb0044 **it = forbidden.first, **end = forbidden.first + forbidden.count; it != end; ++it)
            first_start = (*it)->start < first_start ? (*it)->start : first_start;
    }
    f32 forbidden_time = timeline->Seconds(first_start);

    return end_time < forbidden_time ? end_time : forbidden_time;
}
