// CAbilityShinespark's unit: while the sub-state is 4, picks the contact (of the ones the caller gathered) whose
// normal faces against the ability's direction, checks the angle against the tunable range and the player's
// movement, and either starts the bounce (moves the player, stops the charge, hands the movement a transition)
// or falls back to the plain contact response.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbility.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CAnimationComponent.h"
#include "game/CBreakableTileGroup.h"
#include "game/CCharacterMovement.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkFrostbiteComponent;
struct UnkMorphBallMovement;
struct UnkContactBody_l32b448;
struct UnkSmAbility3_A2_b63;
struct UnkAccessTarget_la70e48;
struct UnkBody_l32b448;

struct UnkShinespark_l32bd6c;
struct UnkShinespark_l32d2bc;
struct UnkShinesparkContact_l32d2bc;
struct UnkMorphBallMovement_l9403c4;
struct UnkLinked_l0dcab0;
bool fn_710032bd6c(UnkShinespark_l32bd6c* self, const base::math::Vector3* from, base::math::Vector3* out);
struct UnkShinespark_l32c000;
struct UnkContact_l32c000;
void fn_710032c000(UnkShinespark_l32c000* self, const base::math::Vector3* pos, const UnkContact_l32c000* contact,
                   base::math::Vector3* out, u64* action);
void fn_710032d2bc(UnkShinespark_l32d2bc* self, UnkShinesparkContact_l32d2bc* contact);
UnkFrostbiteComponent* fn_710032bc90(UnkLinked_l0dcab0* linked);
bool fn_71010db7f8(UnkPlayerMovementCache* movement, void* out);
f32 fn_71009403c4(UnkMorphBallMovement_l9403c4* self);
void fn_7100947298(UnkMorphBallMovement* self, bool enable, f32 value);
void fn_7100d7c828(UnkActor* self, const u64* key, bool flag);
// fn_710117ab48 with the track's time, which its declaration in game/CAnimationComponent.h leaves out.
using UnkSetTime_l32b448 = void(UnkAnimationComponent* self, f32 time, bool flag);

extern const u64 g_unk_7101648e80;
extern const u64 g_unk_7101648e88;
__attribute__((visibility("hidden"))) extern const base::math::CVector3D g_unk_7101648e74;

using base::math::Vector3;

struct UnkVec2_l32b448 {
    f32 x, y;
};

typedef void* UnkPtrAlign4_l32b448 __attribute__((aligned(4)));

struct UnkContact_l32b448 {
    UnkPtrAlign4_l32b448 collider;  // 0x0
    u8 pad_0x8[0x14 - 0x8];
    u8 field_0x14[0x2c - 0x14];
    Vector3 normal;  // 0x2c
    u8 pad_0x38[0x48 - 0x38];
};
static_assert(sizeof(UnkContact_l32b448) == 0x48, "layout");

struct UnkColliderB_l32b448 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};
struct UnkColliderA_l32b448 {
    u8 pad_0x0[0x10];
    UnkColliderB_l32b448* field_0x10;
};

struct UnkQueryHolder_l32b448 {
    virtual void vf_0x0();
    u8 pad_0x8[0x10];
    void* field_0x18;
};

// The contacts gathered: a count, then room for them (the real capacity is unknown).
struct UnkContactList_l32b448 {
    u32 count;
    alignas(4) u8 storage[8 * sizeof(UnkContact_l32b448)];

    UnkContact_l32b448* begin() { return reinterpret_cast<UnkContact_l32b448*>(storage); }
    UnkContact_l32b448* end() { return begin() + count; }
};

struct UnkHits_l32b448 {
    u8 pad_0x0[0x2c];
    Vector3 out;       // 0x2c
    Vector3 position;  // 0x38
    u8 pad_0x44[0x58 - 0x44];
    UnkContactList_l32b448 contacts;  // 0x58
};

struct UnkTunableView_l32b448 {
    u8 pad_0x0[0x30];
    f32 min_angle;
    f32 max_angle;
};

struct UnkStats_l32b448 {
    u8 pad_0x0[0x9ec];
    Vector3 input;  // 0x9ec: the stick's direction, and how far it is pushed
};

struct UnkMover_l32b448 {
    virtual void vf_0x0();
    u8 pad_0x8[0x3d0 - 0x8];
    u32 mask;  // 0x3d0
    UnkCharacterMovement* GetMovement() {
        return reinterpret_cast<UnkCharacterMovement* (*)(UnkMover_l32b448*)>((*reinterpret_cast<void***>(this))[0x2a8 / 8])(this);
    }
};

struct UnkBody_l32b448 {
    u8 pad_0x0[0x7c];
    f32 field_0x7c;
    u8 pad_0x80[0x10c - 0x80];
    f32 field_0x10c;
};

struct UnkTrackB_l32b448 {
    u8 pad_0x0[0x28];
    f32 field_0x28;
};

struct UnkShinesparkActor_l32b448 {
    u8 pad_0x0[0x1d8];
    UnkStats_l32b448* stats;  // 0x1d8
    u8 pad_0x1e0[0x1f8 - 0x1e0];
    UnkMover_l32b448* mover;  // 0x1f8
    UnkPlayerMovementCache* movement;  // 0x200
    UnkAccessTarget_la70e48* target;   // 0x208
    UnkBody_l32b448* body;             // 0x210
    u8 pad_0x218[0x8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2e0 - 0x228];
    UnkAbilitySet* abilities;  // 0x2e0
};

struct UnkShinesparkLink_l32b448 {
    u8 pad_0x0[0x30];
    UnkShinesparkActor_l32b448* actor;
};

struct UnkShinesparkSub_l32b448 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkShinesparkSelfVtable_l32b448 {
    void* pad_0x0[0xa0 / 8];
    void (*vf_0xa0)(void* self, bool on);
};

struct UnkShinesparkSelf_l32b448 {
    UnkShinesparkSelfVtable_l32b448* vtable;
    u8 pad_0x8[0x18];
    UnkShinesparkSub_l32b448* state_holder;  // 0x20
    u8 pad_0x28[0xb4 - 0x28];
    s32 state;  // 0xb4
    u8 pad_0xb8[0xc0 - 0xb8];
    UnkShinesparkLink_l32b448* link;  // 0xc0
    u8 pad_0xc8[0x3ac - 0xc8];
    Vector3 dir;  // 0x3ac
    u8 link_a[0x18];  // 0x3b8
    WeakHandle* handle_a;  // 0x3d0
    u8 link_b[0x18];  // 0x3d8
    WeakHandle* handle_b;  // 0x3f0
    u8 pad_0x3f8[0x438 - 0x3f8];
    s64 field_0x438;
    bool field_0x440;
    u8 pad_0x441[0x6b0 - 0x441];
    UnkShinesparkSub_l32b448* sub;  // 0x6b0

    bool InState(s32 s) const {
        s32 current = state;
        if (current == 7) {
            if (!state_holder)
                return false;
            current = state_holder->state;
        }
        return current == s;
    }
};
static_assert(__builtin_offsetof(UnkShinesparkSelf_l32b448, sub) == 0x6b0, "layout");

struct UnkGmSub_l32b448 {
    u8 pad_0x0[0x10];
    UnkContactBody_l32b448* field_0x10;
};
struct UnkGm_l32b448 {
    u8 pad_0x0[0x29a0];
    UnkGmSub_l32b448* field_0x29a0;
};
struct UnkContactBody_l32b448 {
    u8 pad_0x0[0x210];
    UnkMorphBallMovement* morph;
};

typedef u64 UnkU64Align4_l32b448 __attribute__((aligned(4)));

// The parameters of the movement state asked for: an animation request, then three words.
struct UnkShinesparkParams_l32b448 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l32b448 field_0x3c;
    u32 field_0x44;

    UnkShinesparkParams_l32b448()
        : vtable(g_unk_7101a22cb8 + 2),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = g_unk_7101a22d18 + 2;
    }
};
static_assert(sizeof(UnkShinesparkParams_l32b448) == 0x48, "UnkShinesparkParams_l32b448 layout");

struct UnkIdHolder_l32b448 {
    u8 pad_0x0[0x30];
    u64 id;
};

inline Vector3 operator*(const Vector3& v, f32 s) { return Vector3(v.x * s, v.y * s, v.z * s); }

inline bool NearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

inline f32 SignOf(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

inline void ReleaseHandle(WeakHandle** slot, void* link) {
    if (WeakHandle* handle = *slot) {
        if (handle->target)
            fn_710117b3f0(handle->target, link);
        ResetRef(slot);
    }
}

// CLEANUP(steering): goto: keeps the mode and the mask of the sent action in stack slots of their own
void fn_710032b448(UnkShinesparkSelf_l32b448* self, UnkHits_l32b448* hits) {
    if (!self->sub || self->sub->state != 4)
        return;
    if (hits->contacts.count == 0)
        return;

    UnkShinesparkActor_l32b448* actor = self->link->actor;
    UnkContact_l32b448* best = nullptr;
    for (UnkContact_l32b448 *contact = hits->contacts.begin(), *end = hits->contacts.end(); contact != end; ++contact) {
        auto* holder = reinterpret_cast<UnkColliderA_l32b448*>(contact->collider);
        auto* obj = reinterpret_cast<UnkQueryHolder_l32b448*>(holder->field_0x10->field_0x10);
        if (obj) {
            if (fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(reinterpret_cast<void* (*)(void*)>((*reinterpret_cast<void***>(obj))[0])(obj)),
                              fn_7100ca0484()) &&
                !fn_7100ca2048(obj, contact->field_0x14, 1))
                continue;
        }
        obj = reinterpret_cast<UnkQueryHolder_l32b448*>(reinterpret_cast<UnkColliderA_l32b448*>(contact->collider)->field_0x10->field_0x10);
        if (obj) {
            if (fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(reinterpret_cast<void* (*)(void*)>((*reinterpret_cast<void***>(obj))[0])(obj)),
                              fn_710085fc44()) &&
                obj->field_0x18) {
                if (UnkFrostbiteComponent* frost = fn_710032bc90(static_cast<UnkLinked_l0dcab0*>(obj->field_0x18))) {
                    if (fn_71007f9f20(frost) && !fn_71007f9fd0(frost))
                        continue;
                }
            }
        }
        f32 dot = self->dir.x * contact->normal.x + self->dir.y * contact->normal.y + self->dir.z * contact->normal.z;
        if (dot < 0.0f)
            best = contact;
    }
    if (!best)
        return;

    Vector3 point(0.0f, 0.0f, 0.0f);
    bool found = fn_710032bd6c(reinterpret_cast<UnkShinespark_l32bd6c*>(self), &hits->position, &point);
    if (found && actor->target) {
        self->field_0x438 = -1;
        Vector3 adjusted(0.0f, 0.0f, 0.0f);
        fn_710032c000(reinterpret_cast<UnkShinespark_l32c000*>(self), &point,
                      reinterpret_cast<const UnkContact_l32c000*>(best), &adjusted,
                      reinterpret_cast<u64*>(&self->field_0x438));
        if (!(NearZero(adjusted.x) && NearZero(adjusted.y) && NearZero(adjusted.z)))
            point = adjusted;
    }

    f32 facing = self->dir.x * 1.0f + self->dir.y * 0.0f + self->dir.z * 0.0f;
    if (__builtin_fabsf(facing) == 1.0f) {
        f32 up = best->normal.x * 0.0f + best->normal.y + best->normal.z * 0.0f;
        f32 angle = acosf(up);
        auto& range = reinterpret_cast<const UnkTunableView_l32b448&>(g_tunable_ability_shinespark);
        if (angle >= range.min_angle - 0.001f && angle <= range.max_angle + 0.001f) {
            Vector3 input = actor->stats->input;
            if (actor->movement) {
                UnkVec2_l32b448 v = {};
                if (fn_71010db7f8(actor->movement, &v)) {
                    input = Vector3(v.x, v.y, 1.0f);
                }
            }
            if (input.z >= 0.2f && SignOf(best->normal.x) != SignOf(input.x)) {
                bool ok = true;
                if (actor->target) {
                    UnkMover_l32b448* mover = actor->mover;
                    UnkCharacterMovement* movement = mover->GetMovement();
                    ok = fn_7100977e50(movement, -0.3f, 30.0f, 20.0f, 0.0f, mover->mask,
                                       reinterpret_cast<const base::math::CVector3D*>(&point), nullptr, nullptr,
                                       &g_unk_7101648e74);
                }
                if (found && ok) {
                    hits->position = point;
                    fn_7100d7c828(reinterpret_cast<UnkActor*>(actor), &g_unk_7101648e80, false);
                    fn_7100d7c828(reinterpret_cast<UnkActor*>(actor), &g_unk_7101648e88, false);
                    fn_71002fa070(reinterpret_cast<UnkSmAbility3_A2_b63*>(
                        fn_71003012f8(actor->abilities, fn_710033b6a4())));
                    ReleaseHandle(&self->handle_a, self->link_a);
                    if (UnkAccessTarget_la70e48* target = actor->target) {
                        UnkShinesparkParams_l32b448 params;
                        params.request.action = 0x64692faf0bfdfd6d;
                        params.request.start = AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, 10.0f};
                        fn_710031433c(target, &params);
                    } else {
                        // Jumped over: the mode and the mask get no lifetime markers, so they keep their own slots.
                        goto send;
                        base::reflection::UnkReflTypeIdArg mode;
                        base::reflection::UnkReflTypeIdArg mask;
                    send:
                        UnkBody_l32b448* body = actor->body;
                        UnkAnimationComponent* animation = actor->animation;
                        u64 id = reinterpret_cast<UnkIdHolder_l32b448*>(GameManagerIdTable().field_0x1d78.data)->id;
                        mode.id = 0;
                        mask.id = base::global::timeline::AllLayers().bits;
                        CAnimationComponent_SendActionToTrack(animation, id, 0xf4061ff25a2163d6, &mode,
                                                              &g_action_blend_time_default, &g_anim_time_ref_start,
                                                              &mask);
                        f32 speed = body->field_0x10c;
                        body->field_0x7c = 1.0f;
                        f32 sign = SignOf(speed);
                        Vector3 away(sign, sign * 0.0f, sign * 0.0f);
                        hits->out = away * fn_71009403c4(reinterpret_cast<UnkMorphBallMovement_l9403c4*>(body));
                    }
                    if (self->InState(6))
                        self->vtable->vf_0xa0(self, true);
                    return;
                }
            }
        }
    }

    if (!self->field_0x440)
        return;
    fn_710032d2bc(reinterpret_cast<UnkShinespark_l32d2bc*>(self), reinterpret_cast<UnkShinesparkContact_l32d2bc*>(best));
    if (found) {
        hits->position = point;
    } else if (actor->target) {
        fn_7100df3418(g_unk_7101d47310, true, true, nullptr);
        if (UnkMorphBallMovement* morph = reinterpret_cast<UnkGm_l32b448*>(g_unk_7101d47310)->field_0x29a0->field_0x10->morph)
            fn_7100947298(morph, true, -1.0f);
        ReleaseHandle(&self->handle_b, self->link_b);
        UnkAnimationComponent* animation = actor->animation;
        auto* track = static_cast<UnkTrackB_l32b448*>(fn_7101177d2c(animation, 0xf4061ff25a2163d6));
        reinterpret_cast<UnkSetTime_l32b448*>(&fn_710117ab48)(animation, track->field_0x28, true);
    }
    hits->out = Vector3(0.0f, 0.0f, 0.0f);
}
