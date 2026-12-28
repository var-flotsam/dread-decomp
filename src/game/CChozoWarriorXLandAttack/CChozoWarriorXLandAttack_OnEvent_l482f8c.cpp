// CChozoWarriorXLandAttack unit: on a kind-1 event for the landing track, turns the owner toward the side its
// target is on (when it would face away, through the navigation object at +0x298) and plays the matching landing
// animation on the owner's animation (+0x220).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;

// The directions toward the right and toward the left.
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_7101649868;
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_7101649874;

struct UnkTurnQuery_l482f8c {
    void** vtable;
    Vector3 field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    // Fills the query to turn the actor the way `dir` points.
    void Set(const Vector3& dir) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x8 = dir;
        field_0x14 = 1;
    }
};

struct UnkTrack_l482f8c {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkTrackHolder_l482f8c {
    u8 pad_0x0[0x38];
    UnkTrack_l482f8c* track;
};

struct UnkEventSource_l482f8c {
    u8 pad_0x0[0x10];
    UnkTrackHolder_l482f8c* holder;
};

struct UnkEvent_l482f8c {
    s32 kind;
    UnkEventSource_l482f8c* source;  // 0x8
};

struct UnkLandAttack_l482f8c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
};

inline f32 Dot_l482f8c(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline const base::math::Matrix44* Transform_l482f8c(const UnkActor* actor) {
    return reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38);
}

// The way a transform faces: the third column of its matrix.
inline Vector3 Forward_l482f8c(const base::math::Matrix44* transform) {
    const base::math::Matrix44& m = fn_710002614c(transform);
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

bool fn_7100482f8c(UnkLandAttack_l482f8c* self, const UnkEvent_l482f8c* event) {
    if (event->kind != 1 || event->source->holder->track->hash != 0x6dda625e7c0919e0ull)
        return true;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target || !self->owner->field_0x220)
        return true;

    f32 targetX = target->field_0x44;
    const base::math::Matrix44* transform = Transform_l482f8c(self->owner);
    Vector3 dir = targetX > self->owner->field_0x44 ? g_unk_7101649868 : g_unk_7101649874;
    if (Dot_l482f8c(Forward_l482f8c(transform), dir) >= 0.0f) {
        UnkSendAction(self->owner->field_0x220, 0xc14c85fe852e96b7ull, 0xf4061ff25a2163d6ull, 0,
                      base::global::timeline::AllLayers().bits);
    } else {
        if (void* navigation = self->owner->field_0x298) {
            UnkTurnQuery_l482f8c query;
            query.Set(dir);
            fn_71006f4b0c(navigation, &query, 1);
        }
        UnkSendAction(self->owner->field_0x220, 0x349c975ebaf2daf4ull, 0xf4061ff25a2163d6ull, 0,
                      base::global::timeline::AllLayers().bits);
    }
    return true;
}
