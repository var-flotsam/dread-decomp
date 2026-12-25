// CAbilityGhostAura's unit: changes the ability's state. Adds or removes its aim override, sends the
// state's action, leaves the dash into a hang or the magnet glove when its end asks for one, and back in
// the idle state unhooks its listeners and moves the actor out of what it ended in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCharacterMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkAirRequest_B71a6.h"
#include "game/UnkShape.h"
#include "game/UnkTU437.h"
#include "game/UnkXformNode.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

struct UnkGhostAura_l313234;
struct UnkGhostAura_b0040;
struct UnkAirState_l989278;
struct UnkGloveState_l9a9784;
struct UnkGhostAuraAim_l309fd8;

void fn_7100313234(UnkGhostAura_l313234* self, u32 event);
bool fn_710030b448(UnkGhostAura_b0040* self, s32 state, bool flag);
void fn_710035157c(UnkGhostAuraAim_l309fd8* self, const base::global::CStrId& id, f32 a, f32 b);
void fn_71003515c4(UnkGhostAuraAim_l309fd8* self, const base::global::CStrId& id);
bool fn_710098afac(UnkGloveState_l9a9784* state, void* a, void* b, void* c);
bool fn_710098abc0(UnkAirState_l989278* self, const UnkAirWords_B71a6* words, UnkAirRequest_B71a6* req, bool a,
                   bool b);

extern void* g_unk_7101a22c88[];
extern const CVector2D g_unk_7101648dac __attribute__((visibility("hidden")));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkMoveParams_l309fd8 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 mode;                     // 0x38
    Vector3 speed;                // 0x3c

    explicit UnkMoveParams_l309fd8(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          mode(3),
          speed(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkMoveParams_l309fd8) == 0x48, "layout");

// A 2D segment (base/math/UnkSegment2D.h), without the word that follows it here.
struct UnkHangSegment_l309fd8 {
    CVector2D start;
    CVector2D end;
    f32 length;

    UnkHangSegment_l309fd8(const CVector2D& s, const CVector2D& e) asm("fn_7100125b1c");
};

// CSamusHangMovementState::CParams (vtable g_unk_7101a22c88).
struct UnkHangParams_l309fd8 : UnkMoveParams_l309fd8 {
    Vector3 position;  // 0x48
    Vector3 field_0x54;
    Vector3 field_0x60;
    void* field_0x70;
    Vector3 field_0x78;
    UnkHangSegment_l309fd8 segment;  // 0x84
    s64 action;                      // 0x98

    UnkHangParams_l309fd8()
        : UnkMoveParams_l309fd8(&g_unk_7101a22c88[2]),
          position(0.0f, 0.0f, 0.0f),
          field_0x54(0.0f, 0.0f, 0.0f),
          field_0x60(0.0f, 0.0f, 0.0f),
          field_0x70(nullptr),
          field_0x78(0.0f, 0.0f, 0.0f),
          segment(g_unk_7101648dac, g_unk_7101648dac),
          action(-1) {}
};
static_assert(sizeof(UnkHangParams_l309fd8) == 0xa0, "layout");

struct UnkGhostAuraAimTunables_l309fd8 {
    u8 pad_0x0[0xa4];
    f32 field_0xa4;
    u8 pad_0xa8[8];
    f32 field_0xb0;
};

struct UnkGhostAuraMoveState_l309fd8 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

struct UnkGhostAuraMovement_l309fd8;
struct UnkGhostAuraMovementVtable_l309fd8 {
    void* pad_0x0[0x200 / 8];
    bool (*Unstick)(UnkGhostAuraMovement_l309fd8* self, Vector3* position, Vector3* offset, u32 mask, void* shape,
                    s32 flags);  // 0x200
};

struct UnkGhostAuraMovement_l309fd8 {
    UnkGhostAuraMovementVtable_l309fd8* vtable;
    u8 pad_0x8[0x3a8 - 0x8];
    bool in_air;  // 0x3a8
    u8 pad_0x3a9[0x3cc - 0x3a9];
    u32 collision_mask;  // 0x3cc
    u8 pad_0x3d0[0x2d18 - 0x3d0];
    base::UnkCountedArray<UnkGhostAuraMoveState_l309fd8*, 16> states;  // 0x2d18
};
static_assert(__builtin_offsetof(UnkGhostAuraMovement_l309fd8, states) == 0x2d18, "layout");

static inline Vector3 Negated_l309fd8(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

struct UnkGhostAuraActor_l309fd8 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x208 - 0x94];
    UnkGhostAuraMovement_l309fd8* movement;  // 0x208
    u8 pad_0x210[0x2b0 - 0x210];
    UnkGhostAuraAim_l309fd8* aim;  // 0x2b0
    u8 pad_0x2b8[0x3b0 - 0x2b8];
    bool moved;  // 0x3b0
    u8 pad_0x3b1[0xf];
    bool turned;  // 0x3c0

    void SetPosition(const Vector3& position) {
        xform.SetTranslation(position);
        moved = true;
    }

    Vector3 GetAngle() { return xform.GetAngle(); }

    void SetAngle(const Vector3& angle) {
        xform.SetAngle(angle);
        u32 changed = 2;
        reinterpret_cast<void (*)(UnkGhostAuraActor_l309fd8*, Transform*, u32*)>(vtable[0x118 / 8])(this, &xform,
                                                                                                   &changed);
        turned = true;
    }
};
static_assert(__builtin_offsetof(UnkGhostAuraActor_l309fd8, turned) == 0x3c0, "layout");

struct UnkGhostAuraLink_l309fd8 {
    u8 pad_0x0[0x30];
    UnkGhostAuraActor_l309fd8* actor;  // 0x30
};

// A point of the recorded trail.
struct UnkGhostAuraPoint_l309fd8 {
    Vector3 position;
    f32 field_0xc;
    u16 field_0x10;
};
static_assert(sizeof(UnkGhostAuraPoint_l309fd8) == 0x14, "layout");

struct UnkGhostAuraSelf_l309fd8 {
    u8 pad_0x0[0xc0];
    UnkGhostAuraLink_l309fd8* link;  // 0xc0
    u8 pad_0xc8[0x390 - 0xc8];
    u8 track_link[0x18];             // 0x390
    UnkWeakRef track_handle;         // 0x3a8
    UnkLinkList* listener;           // 0x3b0
    u8 pad_0x3b8[0x3c8 - 0x3b8];
    UnkGhostAuraPoint_l309fd8* points;  // 0x3c8
    u32 point_count;                    // 0x3d0
    u8 pad_0x3d4[0x408 - 0x3d4];
    Vector3 direction;  // 0x408
    u8 pad_0x414[0x438 - 0x414];
    s32 side;  // 0x438
    u8 pad_0x43c[0x448 - 0x43c];
    s32 state;       // 0x448
    s32 next_state;  // 0x44c
    u8 pad_0x450[4];
    s32 field_0x454;
    u8 pad_0x458[0x498 - 0x458];
    bool field_0x498;
    u8 pad_0x499[5];
    bool ends_in_hang;    // 0x49e
    bool ends_on_magnet;  // 0x49f
    bool field_0x4a0;
};
static_assert(__builtin_offsetof(UnkGhostAuraSelf_l309fd8, field_0x4a0) == 0x4a0, "layout");

static inline const base::global::CStrId& GhostAuraId_l309fd8() {
    static base::global::CStrId s_id("GhostAura", true);
    return s_id;
}

// The movement's state with the given id, or null.
static inline UnkGhostAuraMoveState_l309fd8* StateOf_l309fd8(UnkGhostAuraMovement_l309fd8* movement, s32 id) {
    UnkGhostAuraMoveState_l309fd8** states = movement->states.begin();
    for (s64 i = 0; states + i != movement->states.end(); ++i) {
        if (states[i]->id == id)
            return states[i];
    }
    return nullptr;
}

// The same search, giving the slot.
static inline s64 IndexOf_l309fd8(UnkGhostAuraMovement_l309fd8* movement, s32 id) {
    for (s64 i = 0; movement->states.begin() + i != movement->states.end(); ++i) {
        if (movement->states.begin()[i]->id == id)
            return i;
    }
    return -1;
}

static inline UnkGhostAuraMoveState_l309fd8* StateAt_l309fd8(UnkGhostAuraMovement_l309fd8* movement, s32 id) {
    s64 index = IndexOf_l309fd8(movement, id);
    return index >= 0 ? movement->states.begin()[index] : nullptr;
}

static inline void Send_l309fd8(UnkGhostAuraMovement_l309fd8* movement, void* params) {
    fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), params);
}

// Unhooks the ability's link from what its handle refers to and drops the handle.
static inline void RemoveTrackLink_l309fd8(UnkGhostAuraSelf_l309fd8* self) {
    if (WeakHandle* handle = self->track_handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->track_link);
        ResetRef(&self->track_handle.handle);
    }
}

static inline void StopListening_l309fd8(UnkLinkList** slot) {
    if (*slot) {
        fn_71002aeb9c(*slot, slot);
        *slot = nullptr;
    }
}

// Moves the actor out of what it overlaps, unless it would move hardly or too far.
static inline void Unstick_l309fd8(UnkGhostAuraActor_l309fd8* actor, UnkGhostAuraMovement_l309fd8* movement) {
    UnkShape* shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(movement));
    if (!shape)
        return;
    Vector3 from = actor->xform.GetTranslation();
    Vector3 position = from;
    Vector3 offset(0.0f, 0.0f, 0.0f);
    u32 mask = movement->collision_mask;
    void* inner = shape->field_0x158;
    if (!movement->vtable->Unstick(movement, &position, &offset, mask, inner, 3))
        return;
    f32 dx = from.x - position.x;
    f32 dy = from.y - position.y;
    f32 dz = from.z - position.z;
    f32 distanceSq = dx * dx + dy * dy + dz * dz;
    bool still = distanceSq - 0.1f <= 0.0f && distanceSq + 0.1f >= 0.0f;
    if (!still && distanceSq < 10000.0f)
        actor->SetPosition(position);
}

void fn_7100309fd8(UnkGhostAura_A2_b70* aura, u32 state_arg, u32 apply) {
    UnkGhostAuraSelf_l309fd8* self = reinterpret_cast<UnkGhostAuraSelf_l309fd8*>(aura);
    s32 state = state_arg;
    self->next_state = state;
    if (!(apply & 1))
        return;
    fn_7100313234(reinterpret_cast<UnkGhostAura_l313234*>(self), state);
    UnkGhostAuraActor_l309fd8* actor = self->link ? self->link->actor : nullptr;
    if (actor) {
        if (UnkGhostAuraAim_l309fd8* aim = actor->aim) {
            s32 previous = self->state;
            if (state == 2 && previous != 2) {
                const UnkGhostAuraAimTunables_l309fd8& tunables =
                    reinterpret_cast<const UnkGhostAuraAimTunables_l309fd8&>(g_tunable_aim);
                fn_710035157c(aim, GhostAuraId_l309fd8(), tunables.field_0xa4, tunables.field_0xb0);
            } else if (state != 2 && previous == 2) {
                fn_71003515c4(aim, GhostAuraId_l309fd8());
            }
        }
        if (UnkGhostAuraMovement_l309fd8* movement = actor->movement) {
            fn_710030b448(reinterpret_cast<UnkGhostAura_b0040*>(self), self->next_state, movement->in_air);
            if (self->next_state == 5 || self->next_state == 6) {
                if (self->ends_in_hang) {
                    UnkGhostAuraMoveState_l309fd8* air = StateOf_l309fd8(movement, 1);
                    if (air && self->point_count) {
                        u64 last = self->point_count - 1;
                        UnkGhostAuraPoint_l309fd8* points = self->points;
                        UnkHangParams_l309fd8 params;
                        if (fn_710098afac(reinterpret_cast<UnkGloveState_l9a9784*>(air), &points[last], &self->direction,
                                          &params)) {
                            self->field_0x4a0 = true;
                            if (self->side == 2)
                                actor->SetAngle(Negated_l309fd8(actor->GetAngle()));
                            params.action = static_cast<s64>(0xdb6fd380362c51a3);
                            Send_l309fd8(movement, &params);
                            actor->SetPosition(params.position);
                        }
                    }
                } else if (self->ends_on_magnet) {
                    UnkGhostAuraMoveState_l309fd8* air = StateAt_l309fd8(movement, 1);
                    if (air && self->point_count) {
                        u64 last = self->point_count - 1;
                        UnkGhostAuraPoint_l309fd8* points = self->points;
                        UnkAirRequest_B71a6 request;
                        if (fn_710098abc0(reinterpret_cast<UnkAirState_l989278*>(air),
                                          reinterpret_cast<const UnkAirWords_B71a6*>(&points[last]), &request, true, true)) {
                            self->field_0x4a0 = true;
                            if (self->side == 2)
                                actor->SetAngle(Negated_l309fd8(actor->GetAngle()));
                            request.value = 0x41d4992df8ef06e;
                            Send_l309fd8(movement, &request);
                        }
                    }
                }
            }
            if (state == 0) {
                RemoveTrackLink_l309fd8(self);
                StopListening_l309fd8(&self->listener);
                if (fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(movement))) {
                    self->field_0x454 = 0;
                    self->field_0x498 = true;
                }
                Unstick_l309fd8(actor, movement);
            }
        }
    }
    self->state = self->next_state;
}
