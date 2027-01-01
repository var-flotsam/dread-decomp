// Try the Forward or Backward pair for a border distance under 64 units. On the floor walk
// this measures where the floor ends, including a drop. At 48 units or more use the
// corresponding Short action if supplied. With two hits under 128 units, keep the original action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU363.h"
#include "game/UnkTimeline.h"
#include "types.h"

using base::global::CStrId;

struct UnkGun_ovb0091;

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's 32 bytes of statics between the far distance and its guard
void refl_UnkStaticsUse_710083dd48(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = &unk_statics_anchor;
}

// What the movement finds on one side.
struct UnkGunWall_l83dd48 {
    s16 id;
    u8 field_0x2;
    u8 pad_0x3[9];
    f32 distance;  // 0xc

    UnkGunWall_l83dd48() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkGunWall_l83dd48() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }

    bool IsFound() const { return id != -1 && field_0x2 != 0xff; }
};
static_assert(sizeof(UnkGunWall_l83dd48) == 0x10, "");

// After the main action the four alternatives are Forward, ForwardShort, Backward and BackwardShort.
struct UnkGunTrack_l83dd48 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
    u8 pad_0x8[0x10];
    CStrId action;  // 0x18
    u8 pad_0x20[0x18];
    CStrId left_near;   // 0x38
    CStrId left_far;    // 0x40
    CStrId right_near;  // 0x48
    CStrId right_far;   // 0x50
};
static_assert(__builtin_offsetof(UnkGunTrack_l83dd48, left_near) == 0x38, "");

// The owner's movement.
struct UnkGunMovement_l83dd48 {
    void** vtable;
    u8 pad_0x8[0x5258 - 0x8];
    f32 scale;  // 0x5258

    void vf_0x2e8(UnkGunWall_l83dd48* right, bool* right_flag, UnkGunWall_l83dd48* left, bool* left_flag) {
        using Fn = void (*)(UnkGunMovement_l83dd48*, UnkGunWall_l83dd48*, bool*, UnkGunWall_l83dd48*, bool*);
        reinterpret_cast<Fn>(vtable[0x2e8 / 8])(this, right, right_flag, left, left_flag);
    }
};
static_assert(__builtin_offsetof(UnkGunMovement_l83dd48, scale) == 0x5258, "");

struct UnkGunWeapon_l83dd48 {
    void** vtable;

    bool vf_0x1c0() { return reinterpret_cast<bool (*)(UnkGunWeapon_l83dd48*)>(vtable[0x1c0 / 8])(this); }
};

struct UnkGunComponent_l83dd48 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x118 - 0x38];
    UnkGunWeapon_l83dd48* alt;   // 0x118
    UnkGunWeapon_l83dd48* main;  // 0x120
    bool use_alt;                // 0x128
};

inline bool IsEmpty_l83dd48(const CStrId& id) {
    return id.data == &g_string_pool->empty;
}

// The distance from which to prefer the corresponding Short action.
static inline f32 FarDistance_l83dd48() {
    return 48.0f;
}

// CLEANUP(steering): padding: the unit's 32 bytes of statics between the far distance and its guard
void fn_710083dd48(UnkGun_ovb0091* gun, void* value) {
    UnkGunComponent_l83dd48* self = reinterpret_cast<UnkGunComponent_l83dd48*>(gun);
    UnkGunTrack_l83dd48* track = static_cast<UnkGunTrack_l83dd48*>(value);
    if (!track || IsEmpty_l83dd48(track->action))
        return;
    if (!self->owner || !self->owner->field_0x220)
        return;

    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    track->vf_0x18(&request);
    request.insertFlags.bits |= 2;

    if (!IsEmpty_l83dd48(track->right_near) || !IsEmpty_l83dd48(track->left_near) ||
        !IsEmpty_l83dd48(track->right_far) || !IsEmpty_l83dd48(track->left_far)) {
        if (UnkGunMovement_l83dd48* movement = static_cast<UnkGunMovement_l83dd48*>(self->owner->field_0x208)) {
            bool has_left = !IsEmpty_l83dd48(track->left_near) || !IsEmpty_l83dd48(track->left_far);
            bool has_right = !IsEmpty_l83dd48(track->right_near) || !IsEmpty_l83dd48(track->right_far);
            UnkGunWall_l83dd48 right;
            UnkGunWall_l83dd48 left;
            movement->vf_0x2e8(has_right ? &right : nullptr, nullptr, has_left ? &left : nullptr, nullptr);

            static const f32 s_far = FarDistance_l83dd48();
            // Keep the original action when both borders are within the cutoff.
            if (!(left.IsFound() && right.IsFound() && left.distance < 128.0f && right.distance < 128.0f)) {
                f32 distance = 0.0f;
                if (left.IsFound() && left.distance < 64.0f) {
                    distance = left.distance;
                    if (IsEmpty_l83dd48(track->left_far) || distance < s_far)
                        request.action = track->left_near.data->Key();
                    else
                        request.action = track->left_far.data->Key();
                } else if (right.IsFound() && right.distance < 64.0f) {
                    distance = right.distance;
                    if (IsEmpty_l83dd48(track->right_far) || distance < s_far)
                        request.action = track->right_near.data->Key();
                    else
                        request.action = track->right_far.data->Key();
                }
                // For a nonzero distance, check whether the action covers the remaining distance to 64.
                if (distance != 0.0f) {
                    UnkTimeline* timeline = static_cast<UnkTimeline*>(
                        fn_7101176d34(static_cast<UnkStruct_7101176ea8*>(self->owner->field_0x220),
                                      reinterpret_cast<void*>(request.action)));
                    if (timeline) {
                        // How far its motion goes over the whole duration.
                        UnkStruct_71007142e8 motion;
                        fn_71007142e8(&motion);
                        UnkMotionTracks* tracks = timeline->tracks;
                        UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
                        fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
                        f32 length = fabsf(motion.xform.m[2][3]);
                        f32 room = 64.0f - distance;
                        if (length < room)
                            movement->scale = room / length;
                    }
                }
            }
        }
    }

    UnkGunWeapon_l83dd48* weapon = self->use_alt ? self->alt : self->main;
    if (weapon && weapon->vf_0x1c0())
        CAnimationComponent_SendActionRequestRecordToTrack(static_cast<UnkStruct_7101176ea8*>(self->owner->field_0x220),
                                                           reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
                                                           0xf4061ff25a2163d6);
    fn_7101176a88(static_cast<UnkActorTarget*>(self->owner->field_0x220), true);
}
