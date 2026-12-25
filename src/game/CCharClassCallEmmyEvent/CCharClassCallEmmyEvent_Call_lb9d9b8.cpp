// CCharClassCallEmmyEvent's unit (tools/tu_map.py unit 1751): the event calls the E.M.M.I. to its actor. Only when
// there is exactly one E.M.M.I., the actor is in its area (fn_7100b9db84) and it is not in state 2; one that is
// already after the actor's target is called only when it last perceived that target at least the event's time ago.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkNoArg.h"
#include "game/CAbilityEnergyWave.h"
#include "game/UnkActor.h"
#include "game/UnkTU0.h"
#include "game/UnkTU811.h"
#include "types.h"

// What a reference holds: the object it stands for, at +0x10.
template <class T>
struct UnkLink_lb9d9b8 : base::RefCounted {
    u8 pad_0xc[4];
    T* object;  // 0x10
};

// A reference; in the list below it sits at 4-byte alignment, after the count.
template <class T>
struct __attribute__((packed, aligned(4))) UnkRef_lb9d9b8 {
    base::CountedRef link;

    void Construct(const UnkRef_lb9d9b8& other) {
        link.ptr = nullptr;
        link.Set(other.link.ptr);
    }
    void Destroy() {
        if (base::RefCounted* p = link.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    T* Get() const { return link.ptr ? static_cast<UnkLink_lb9d9b8<T>*>(link.ptr)->object : nullptr; }
};

// The fields of an E.M.M.I. this event reads.
struct UnkEmmy_lb9d9b8 {
    u8 pad_0x0[0x14b40];
    UnkRef_lb9d9b8<UnkActor> target;  // 0x14b40
    u32 state;                        // 0x14b48
    f32 last_target_perception_time;  // 0x14b4c
};

// Up to two references, stored in place after their count.
struct UnkEmmyRefs_lb9d9b8 {
    using Ref = UnkRef_lb9d9b8<UnkEmmy_lb9d9b8>;
    u32 count;
    Ref items[2];

    UnkEmmyRefs_lb9d9b8(const UnkEmmyRefs_lb9d9b8& other) {
        for (u64 i = 0; i < other.count; ++i)
            items[i].Construct(other.items[i]);
        count = other.count;
    }
    ~UnkEmmyRefs_lb9d9b8() {
        for (u64 i = 0; i < count; ++i)
            items[i].Destroy();
    }
};

struct UnkEmmyManager_lb9d9b8 {
    u8 pad_0x0[8];
    UnkEmmyRefs_lb9d9b8 emmies;  // 0x8
};

struct UnkFrameTimer_lb9d9b8 {
    u8 pad_0x0[0x2c];
    f32 time;  // 0x2c
};

struct UnkCallEmmyEvent_lb9d9b8 {
    u8 pad_0x0[0xc];
    f32 fMinTimeSinceLastTargetPerception;  // 0xc
};

struct UnkTransform_cce;
struct UnkScenario_cce;
bool fn_7100b9db84(void*, const UnkTransform_cce* transform, UnkScenario_cce* scenario);

// Whether the actor is in the E.M.M.I.'s area. The callee does not read its first parameter.
static inline bool IsInArea(const UnkActor* actor, UnkEmmy_lb9d9b8* emmy) {
    using Fn = bool (*)(UnkNoArg, const UnkTransform_cce*, UnkScenario_cce*);
    return reinterpret_cast<Fn>(&fn_7100b9db84)(UnkNoArg(), reinterpret_cast<const UnkTransform_cce*>(actor),
                                                reinterpret_cast<UnkScenario_cce*>(emmy));
}

void fn_7100b9d9b8(UnkCallEmmyEvent_lb9d9b8* self, UnkActor** actor) {
    UnkEmmyRefs_lb9d9b8 emmies(reinterpret_cast<UnkEmmyManager_lb9d9b8*>(g_unk_71726af0a8)->emmies);
    if (emmies.count == 1) {
        const UnkEmmyRefs_lb9d9b8::Ref& emmy_ref = emmies.items[0];
        if (IsInArea(*actor, emmy_ref.Get())) {
            UnkEmmy_lb9d9b8* emmy = emmy_ref.Get();
            if (emmy->state != 2) {
                f32 elapsed =
                    reinterpret_cast<UnkFrameTimer_lb9d9b8*>(g_unk_7101d47328)->time -
                    emmy->last_target_perception_time;
                if (elapsed >= self->fMinTimeSinceLastTargetPerception || emmy->target.Get() != fn_7100d7c990(*actor))
                    fn_7100547428(reinterpret_cast<UnkEmmyActor_b55*>(emmy), 1, *actor, false);
            }
        }
    }
}
