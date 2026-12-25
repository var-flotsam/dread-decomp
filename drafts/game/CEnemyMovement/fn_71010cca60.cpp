// CEnemyMovement unit: ground check of the movement. Probes down (along the owner's -up axis, from the
// animation's anchor points when the state is 4, else from the owner's position) for ground; when none is found
// it falls back to a nav-mesh probe or starts the fall state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAIReach.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU376.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassCanFallTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

bool fn_710097a664(void* self, void* arg);

struct UnkRefCounted_l0cca60 {
    void** vtable;
    u32 count;  // 0x8
};

struct UnkRef_l0cca60 {
    UnkRefCounted_l0cca60* ptr = nullptr;
    ~UnkRef_l0cca60() {
        if (ptr && --ptr->count == 0)
            reinterpret_cast<void (*)(UnkRefCounted_l0cca60*)>(ptr->vtable[0x10 / 8])(ptr);
    }
};

struct UnkHit_l0cca60 {
    UnkRef_l0cca60 object;
    UnkRef_l0cca60 other;
    s32 id = -1;
    f32 data[13] = {};
};

struct UnkNavSource_l0cca60 {
    u8 pad_0x0[0x4f1];
    bool enabled;  // 0x4f1
};

struct UnkGroundAi_l0cca60 {
    u8 pad_0x0[0x1610];
    UnkNavSource_l0cca60* source;  // 0x1610
};

struct UnkGroundOwner_l0cca60 {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkGroundAi_l0cca60* ai;  // 0x240
    u8 pad_0x248[0x37c - 0x248];
    f32 probe_extra;  // 0x37c
};

// The animation payload with the two probe anchors the movement reads.
struct UnkAnchors_l0cca60 {
    u8 pad_0x0[0x4];
    f32 a_x;       // 0x4
    f32 a_y;       // 0x8
    f32 a_rot[3];  // 0xc
    u8 pad_0x18[0x20 - 0x18];
    f32 b_x;       // 0x20
    f32 b_y;       // 0x24
    f32 b_rot[3];  // 0x28
};

struct UnkGroundSub_l0cca60 {
    u8 pad_0x0[0xd0];
    UnkObject_0x100 payload;  // 0xd0
    bool has_payload;         // 0x1d0
};

struct UnkGroundState_l0cca60 {
    void** vtable;
    u8 pad_0x8[8];
    s32 kind;  // 0x10
};

struct UnkGroundMovement_l0cca60 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkGroundOwner_l0cca60* actor;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool active;  // 0xf9
    u8 pad_0xfa[0x3d0 - 0xfa];
    u32 collision_mask;  // 0x3d0
    u8 pad_0x3d4[0x848 - 0x3d4];
    UnkGroundState_l0cca60* state;  // 0x848
    u8 pad_0x850[0x17a0 - 0x850];
    UnkGroundSub_l0cca60 sub;  // 0x17a0

    base::math::Vector3 StateDir() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkGroundState_l0cca60*)>(state->vtable[0xb0 / 8])(state);
    }
    UnkCharacterMovement* Character() {
        return reinterpret_cast<UnkCharacterMovement* (*)(UnkGroundMovement_l0cca60*)>(vtable[0x2a8 / 8])(this);
    }
    void SetHit(UnkHit_l0cca60* hit) {
        reinterpret_cast<void (*)(UnkGroundMovement_l0cca60*, UnkHit_l0cca60*)>(vtable[0x218 / 8])(this, hit);
    }
    void Activate() { reinterpret_cast<void (*)(UnkGroundMovement_l0cca60*)>(vtable[0x260 / 8])(this); }
    bool InState4() const { return state && state->kind == 4; }
};

struct UnkSegment_l0cca60 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;
    UnkSegment_l0cca60(const CVector2D& a, const CVector2D& b) : start(a), end(b) {
        delta.x = b.x - a.x;
        delta.y = b.y - a.y;
    }
};

struct UnkNavResult_l0cca60 {
    u16 cell = 0xffff;
    u8 side = 0xff;
    u8 data[0x4c] = {};
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static const u64 kCanFallKey = 0xf4061ff25a2163d6;

void fn_71010cca60(UnkGroundMovement_l0cca60* self) {
    UnkHit_l0cca60 hit;
    CVector3D dir;
    dir.x = 0.0f;
    dir.y = -1.0f;
    dir.z = 0.0f;
    bool grounded = false;
    if (self->state) {
        base::math::Vector3 d = self->StateDir();
        dir.x = d.x;
        dir.y = d.y;
        dir.z = d.z;
    }
    if (self->InState4()) {
        UnkAnimationComponent* animation = self->actor->animation;
        u8* track = animation ? static_cast<u8*>(fn_7101177d2c(animation, kCanFallKey)) : nullptr;
        if (track) {
            bool playing = fn_710117b348(animation, CCharClassCanFallTrack::refl_GetClass());
            f32 time = fn_7101177f58(self->actor->animation, kCanFallKey);
            alignas(8) u8 storage[0x100];
            UnkObject_0x100* payload = reinterpret_cast<UnkObject_0x100*>(storage);
            UnkAnchors_l0cca60* anchors = reinterpret_cast<UnkAnchors_l0cca60*>(storage);
            fn_71002b57bc(payload);
            UnkGroundSub_l0cca60* sub = &self->sub;
            if (sub->has_payload)
                fn_71002b5c90(payload, &sub->payload);
            if (playing || time < static_cast<f32>(*reinterpret_cast<s32*>(track + 0x24)) * 0.5f) {
                bool ok;
                {
                base::math::Matrix44 m = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
                m = fn_71000127c8(fn_7100078e54(anchors->a_rot[0], anchors->a_rot[1], anchors->a_rot[2]), m);
                f32 ux = m.m[1];
                f32 uy = m.m[5];
                f32 uz = m.m[9];
                CVector3D down;
                down.x = -ux;
                down.y = -uy;
                down.z = -uz;
                f32 extra = self->actor->probe_extra;
                UnkCharacterMovement* character = self->Character();
                ok = false;
                if (character) {
                    CVector3D pos;
                    pos.x = anchors->a_x + extra * ux;
                    pos.y = anchors->a_y + extra * uy;
                    pos.z = extra * uz + 0.0f;
                    ok = fn_7100977e50(character, 1.0f, extra, 3.4028235e38f, 0.0f, self->collision_mask, &pos,
                                         nullptr, reinterpret_cast<UnkCollisionHit*>(&hit), &down);
                }
            }
                if (ok)
                    {
                base::math::Matrix44 m = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
                m = fn_71000127c8(fn_7100078e54(anchors->b_rot[0], anchors->b_rot[1], anchors->b_rot[2]), m);
                f32 ux = m.m[1];
                f32 uy = m.m[5];
                f32 uz = m.m[9];
                CVector3D down;
                down.x = -ux;
                down.y = -uy;
                down.z = -uz;
                f32 extra = self->actor->probe_extra;
                UnkCharacterMovement* character = self->Character();
                grounded = false;
                if (character) {
                    CVector3D pos;
                    pos.x = anchors->b_x + extra * ux;
                    pos.y = anchors->b_y + extra * uy;
                    pos.z = extra * uz + 0.0f;
                    grounded = fn_7100977e50(character, 1.0f, extra, 3.4028235e38f, 0.0f, self->collision_mask, &pos,
                                         nullptr, reinterpret_cast<UnkCollisionHit*>(&hit), &down);
                }
            }
            } else
                {
                base::math::Matrix44 m = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
                m = fn_71000127c8(fn_7100078e54(anchors->b_rot[0], anchors->b_rot[1], anchors->b_rot[2]), m);
                f32 ux = m.m[1];
                f32 uy = m.m[5];
                f32 uz = m.m[9];
                CVector3D down;
                down.x = -ux;
                down.y = -uy;
                down.z = -uz;
                f32 extra = self->actor->probe_extra;
                UnkCharacterMovement* character = self->Character();
                grounded = false;
                if (character) {
                    CVector3D pos;
                    pos.x = anchors->b_x + extra * ux;
                    pos.y = anchors->b_y + extra * uy;
                    pos.z = extra * uz + 0.0f;
                    grounded = fn_7100977e50(character, 1.0f, extra, 3.4028235e38f, 0.0f, self->collision_mask, &pos,
                                         nullptr, reinterpret_cast<UnkCollisionHit*>(&hit), &down);
                }
            }
            fn_71002b6094(payload);
        }
    } else if (UnkCharacterMovement* character = self->Character()) {
        base::math::Vector3 pos(self->actor->transform[0][3], self->actor->transform[1][3], self->actor->transform[2][3]);
        if (fn_7100977e50(character, 1.0f, 10.0f, 3.4028235e38f, 0.0f, self->collision_mask,
                          reinterpret_cast<const CVector3D*>(&pos), nullptr, reinterpret_cast<UnkCollisionHit*>(&hit),
                          &dir)) {
            UnkGroundAi_l0cca60* ai = self->actor->ai;
            UnkNavSource_l0cca60* source = ai ? ai->source : nullptr;
            if (source) {
                UnkNavMeshManager* manager = NavMeshManager();
                UnkNavResult_l0cca60 result;
                CVector3D from;
                from.x = self->actor->transform[0][3];
                from.y = self->actor->transform[1][3];
                from.z = self->actor->transform[2][3];
                CVector2D start;
                fn_710007b430(&start, &from);
                CVector2D step;
                fn_710007b430(&step, &dir);
                f32 length = fn_7100977bec(reinterpret_cast<UnkFlagged*>(self)) + 10.0f;
                CVector2D end;
                end.x = step.x * length + start.x;
                end.y = length * step.y + start.y;
                UnkSegment_l0cca60 segment(start, end);
                UnkAIReach reach = fn_7100977b90(self);
                f32 half = reach.radius * 0.5f;
                u32 flags = fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(source));
                if (fn_7100ebfa7c(manager, reinterpret_cast<const UnkSweep2D*>(&segment),
                                  reinterpret_cast<Result*>(&result), half, flags, -1.0f)) {
                    self->SetHit(&hit);
                    grounded = true;
                }
            }
        }
    }
    if (grounded)
        return;
    UnkGroundAi_l0cca60* ai = self->actor->ai;
    if (ai && ai->source && ai->source->enabled) {
        UnkHit_l0cca60 fallback;
        fn_710097a664(self, &fallback);
        if (!self->active) {
            self->active = true;
            self->Activate();
        }
        if (self->InState4())
            fn_7100974798(reinterpret_cast<UnkUnit1444_Event*>(&self->sub), 1);
    }
}
