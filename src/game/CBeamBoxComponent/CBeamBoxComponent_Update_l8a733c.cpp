// CBeamBoxComponent's unit (1355): the update. Until it has started, it either plays the named track on the
// owner and listens to the animation, or moves the owner between two points by a clamped progress; then,
// while a count or one of three timeline ids is set, it runs a timer that clears them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CBeamBoxComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTU2523.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern const u64 g_unk_710164afa0;
extern const u64 g_unk_710164afc0;
extern const u64 g_unk_710164afc8;
extern const u64 g_unk_710164afd0;

struct UnkBeamBox_l8a733c;
u32 fn_71008ac55c(char* p0, char* p1);

struct UnkBeamBoxOwner_l8a733c : UnkActor {
    u8 pad_0x380[0x30];
    bool field_0x3b0;  // the transform changed

    void SetPosition(const base::math::Vector3& pos) {
        field_0x44 = pos.x;
        field_0x54 = pos.y;
        field_0x64 = pos.z;
        field_0x3b0 = true;
    }
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkBeamBoxLink_l8a733c {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* handle = ref.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

struct UnkBeamBox_l8a733c {
    u8 pad_0x0[0x30];
    UnkBeamBoxOwner_l8a733c* owner;  // 0x30
    u8 pad_0x38[0x3e8 - 0x38];
    UnkBeamBoxLink_l8a733c link;  // 0x3e8
    u8 pad_0x408[0x428 - 0x408];
    f32 progress;  // 0x428
    f32 timer;     // 0x42c
    f32 limit;     // 0x430
    s32 count;     // 0x434
    bool done;     // 0x438
    bool started;  // 0x439
    bool idle;     // 0x43a
    u8 pad_0x43b[0x448 - 0x43b];
    base::math::Vector3 from;  // 0x448
    base::math::Vector3 to;    // 0x454
    u8 pad_0x460[0x478 - 0x460];
    base::global::StrIdBase track;  // 0x478
};
static_assert(__builtin_offsetof(UnkBeamBox_l8a733c, track) == 0x478, "layout");

inline f32 Clamp01_l8a733c(f32 v) {
    return !(v <= 0.0f) ? (!(v >= 1.0f) ? v : 1.0f) : 0.0f;
}

inline base::math::Vector3 Scaled_l8a733c(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

inline base::math::Vector3 Sum_l8a733c(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline base::math::Vector3 Lerp_l8a733c(const base::math::Vector3& a, const base::math::Vector3& b, f32 t) {
    if (t >= 1.0f)
        return b;
    return Sum_l8a733c(Scaled_l8a733c(1.0f - t, a), Scaled_l8a733c(t, b));
}

inline bool HasId_l8a733c(UnkTimelineComponent* timeline, const u64& id) {
    return fn_7100a2be94(timeline, &id);
}

void fn_71008a733c(UnkBeamBox_l8a733c* self, f32 dt) {
    if (self->done)
        return;
    if (!self->started) {
        const bool named = self->track.data != &g_string_pool->empty;
        UnkBeamBoxOwner_l8a733c* owner = self->owner;
        UnkWeakTarget* holder;
        if (named && (holder = static_cast<UnkWeakTarget*>(owner->field_0x220))) {
            UnkSendAction(holder, self->track.data->Key(), 0xf4061ff25a2163d6, 0,
                          base::global::timeline::AllLayers().bits);
            self->started = true;
            fn_7100d7c828(self->owner, &g_unk_710164afa0, false);
            self->link.context = self;
            self->link.callback = reinterpret_cast<void (*)()>(fn_71008ac55c);
            self->link.Attach(static_cast<UnkWeakTarget*>(self->owner->field_0x220));
        } else {
            f32 t = Clamp01_l8a733c(self->progress);
            owner->SetPosition(Lerp_l8a733c(self->from, self->to, t));
            if (IsNear(t, 1.0f)) {
                self->started = true;
                fn_7100d7c94c(self->owner, &g_unk_710164afa0);
                fn_71008a6d40(self, true);
            }
            if (IsNear(self->progress, 0.0f))
                fn_7100d7c828(self->owner, &g_unk_710164afa0, false);
            self->progress += dt;
        }
    }
    if (self->idle)
        return;
    UnkTimelineComponent* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8);
    if (self->count > 0 || HasId_l8a733c(timeline, 0x4644f692882c4234) ||
        HasId_l8a733c(timeline, 0xc02677ebfb1e00ab) || HasId_l8a733c(timeline, 0xa3f6ed53cf867060)) {
        if (self->timer >= self->limit) {
            self->count = 0;
            if (timeline) {
                if (HasId_l8a733c(timeline, 0x4644f692882c4234))
                    fn_7100d7c828(self->owner, &g_unk_710164afc0, false);
                if (HasId_l8a733c(timeline, 0xc02677ebfb1e00ab))
                    fn_7100d7c828(self->owner, &g_unk_710164afc8, false);
                if (HasId_l8a733c(timeline, 0xa3f6ed53cf867060))
                    fn_7100d7c828(self->owner, &g_unk_710164afd0, false);
            }
            self->timer = 0.0f;
        } else {
            self->timer += dt;
        }
    }
}
