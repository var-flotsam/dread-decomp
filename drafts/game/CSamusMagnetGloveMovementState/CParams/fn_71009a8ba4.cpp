// CSamusMagnetGloveMovementState::CParams unit: when Samus touches a magnet surface, either hands over to the fall
// request, or starts the hang transition (the actor's position moves to the grab point, the grab spin is chosen
// by the game manager's state) and passes the request to the target at +0x8. Names and layouts are placeholders.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/AnimTime.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSamusInputMovement.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkTrackBlend_ovb0082.h"
#include "game/UnkXformNode.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "types.h"

extern ActionBlendTime g_action_blend_time_default;
extern char g_unk_710164b3c8[];
extern void* g_unk_7101a22c88[];
struct UnkAirTarget_B71a6;
struct UnkAirRequest_B71a6;
struct UnkMagnetSamus_l9a8ba4;

bool fn_71009e9bb8(UnkMagnetSamus_l9a8ba4* samus);
u32 fn_71009e9fe0(UnkMagnetSamus_l9a8ba4* samus);
void fn_71009ebdfc(UnkMagnetSamus_l9a8ba4* samus, f32 time);
const base::reflection::CClass* fn_7100bfb658();
struct UnkMagnetFallState_ovb0082;
void fn_71009a9434(UnkMagnetFallState_ovb0082* self);
struct UnkPolygonCollection2D;
UnkSegment2D fn_710012436c(const UnkPolygonCollection2D* self, u32 handle);
struct UnkMagnetDirState_ovb0082;
struct UnkMagnetDirOut_ovb0082;
void fn_71009a9628(UnkMagnetDirState_ovb0082* self, const UnkVec3f* dir, UnkMagnetDirOut_ovb0082* out_2d,
                   base::math::CVector3D* out_back, UnkVec3f* out_rot, u64* out_id);

struct UnkMagnetTime_l9a8ba4 {
    u64 key;
    u64 time;
};

struct UnkMagnetParams_l9a8ba4 {
    s64 id;
    UnkMagnetTime_l9a8ba4 time;
    UnkTrackBlend_ovb0082 blend;
    u32 flags;
    u32 mask;

    UnkMagnetParams_l9a8ba4()
        : id(-1),
          time(reinterpret_cast<const UnkMagnetTime_l9a8ba4&>(g_action_blend_time_default)),
          blend(reinterpret_cast<const UnkTrackBlend_ovb0082&>(g_anim_time_ref_start)),
          flags(0),
          mask(base::reflection::refl_GetEnumNot8<0x7101d57cb8, 0x7101d57cc8>()) {}
};

// The hang request: base part (vtable g_unk_7101a22cb8) then the derived part (vtable g_unk_7101a22c88).
struct UnkMagnetHangRequest_l9a8ba4 {
    void* vtable;
    UnkMagnetParams_l9a8ba4 params;  // 0x8
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;
    f32 grab_pos[3];  // 0x48
    u8 pad_0x54[0x30];
    UnkSegment2D segment;  // 0x84
    s64 field_0x98;

};

static void InitHang(UnkMagnetHangRequest_l9a8ba4* h) {
    h->vtable = g_unk_7101a22cb8 + 2;
    h->field_0x38 = 3;
    __builtin_memset(&h->field_0x3c, 0, 8);
    h->field_0x44 = 0;
    h->vtable = g_unk_7101a22c88 + 2;
    __builtin_memset(&h->grab_pos, 0, 0x30 + 12);
    h->segment = UnkSegment2D(*reinterpret_cast<const base::math::CVector2D*>(g_unk_710164b3c8),
                              *reinterpret_cast<const base::math::CVector2D*>(g_unk_710164b3c8));
    h->field_0x98 = -1;
}

struct UnkMagnetFallRequest_l9a8ba4 {
    void* vtable;
    UnkMagnetParams_l9a8ba4 params;  // 0x8
    u32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
    u32 field_0x44;

    UnkMagnetFallRequest_l9a8ba4() {
        vtable = g_unk_7101a22cb8 + 2;
        field_0x38 = 3;
        __builtin_memset(&field_0x3c, 0, 8);
        field_0x44 = 0;
        vtable = g_unk_7101a22ce8 + 0x10;
    }
};

struct UnkMagnetTrack_l9a8ba4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkMagnetParams_l9a8ba4* params);
};

struct UnkMagnetTweak_l9a8ba4 {
    u8 pad_0x0[0x18];
    u32 kind;  // 0x18
};

struct UnkMagnetBody_l9a8ba4 {
    u8 pad_0x0[0x9ec];
    f32 x;  // 0x9ec
    f32 y;  // 0x9f0
};

struct UnkMagnetPos_l9a8ba4 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x5c[0xc];
    f32 z;  // 0x64
};

struct UnkMagnetAim_l9a8ba4 {
    u8 pad_0x0[0x360];
    bool field_0x360;
};

// The shape object of the platform the surface belongs to: type 0x10 holds the polygon collection at +0xa8.
struct UnkMagnetShape_l9a8ba4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
    u8 pad_0x8[0xa0];
};

struct UnkMagnetShapeHolder_l9a8ba4 {
    u8 pad_0x0[0x158];
    UnkMagnetShape_l9a8ba4* shape;  // 0x158
};

struct UnkMagnetPlatform_l9a8ba4 {
    u8 pad_0x0[0x10];
    UnkMagnetShapeHolder_l9a8ba4* holder;  // 0x10
};

struct UnkMagnetMover_l9a8ba4 {
    u8 pad_0x0[0x10];
    UnkMagnetPos_l9a8ba4* field_0x10;
};

struct UnkMagnetGrab_l9a8ba4 {
    u8 pad_0x0[0x4c];
    f32 x;  // 0x4c
    f32 y;  // 0x50
    f32 z;  // 0x54
    u8 pad_0x58[0x38];
    f32 ref_x;  // 0x90
    f32 ref_y;  // 0x94
    f32 ref_z;  // 0x98
};

struct UnkMagnetActor_l9a8ba4 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x5c[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1d8 - 0x68];
    UnkMagnetBody_l9a8ba4* body;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkMagnetAim_l9a8ba4* aim;  // 0x2b0
    u8 pad_0x2b8[0x3b0 - 0x2b8];
    bool field_0x3b0;
};

struct UnkMagnetSamus_l9a8ba4 {
    u8 pad_0x0[0x40];
    f32 move_x;  // 0x40
    u8 pad_0x44[0x396 - 0x44];
    bool field_0x396;
    u8 pad_0x397[0x2318 - 0x397];
    f32 field_0x2318;
    u8 pad_0x231c[0x2330 - 0x231c];
    f32 field_0x2330;
    f32 field_0x2334;
};

struct UnkMagnetGmFlags_l9a8ba4 {
    u8 pad_0x0[0xc4];
    u8 field_0xc4;
    u8 pad_0xc5;
    u8 field_0xc6;
    u8 pad_0xc7;
    u32 field_0xc8;
    u8 pad_0xcc[0x40];
    u8 field_0x10c;
};

struct UnkMagnetState_l9a8ba4 {
    u8 pad_0x0[0x8];
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x20];
    UnkMagnetActor_l9a8ba4* actor;  // 0x30
    UnkMagnetSamus_l9a8ba4* samus;  // 0x38
    u8 pad_0x40[0x148];
    UnkMagnetGrab_l9a8ba4* grab;  // 0x188
    f32 grab_time;  // 0x190
    u8 pad_0x194[0x18];
    u32 field_0x1ac;
    u8 pad_0x1b0[0x10];
    s32 surface;  // 0x1c0
    f32 dir[3];  // 0x1c4
    u8 pad_0x1d0[0x18];
    UnkMagnetMover_l9a8ba4* mover;  // 0x1e8
    UnkMagnetPlatform_l9a8ba4* platform;  // 0x1f0
    u8 pad_0x1f8[0x58];
    u32 handle;  // 0x250
};

bool fn_71009a9784(UnkMagnetState_l9a8ba4* self, const f32* pos, UnkMagnetHangRequest_l9a8ba4* request,
                   UnkMagnetParams_l9a8ba4* params, bool* flag);

template <typename F>
static inline F VSlot(void* object, u32 offset) {
    return reinterpret_cast<F>((*reinterpret_cast<void***>(object))[offset / 8]);
}

static inline void SetPush(UnkMagnetSamus_l9a8ba4* samus, const UnkVec3f* v) {
    VSlot<void (*)(void*, const UnkVec3f*)>(samus, 0x208)(samus, v);
}

static inline void SetRotation(UnkMagnetActor_l9a8ba4* actor, const UnkVec3f* rot) {
    VSlot<void (*)(void*, const UnkVec3f*, bool)>(actor, 0xd8)(actor, rot, true);
}

static inline f32 Sign(f32 v) {
    return (v > 0) - (v < 0);
}

static inline const UnkPolygonCollection2D* PlatformPolygons(UnkMagnetState_l9a8ba4* self) {
    UnkMagnetShape_l9a8ba4* shape = self->platform->holder->shape;
    if (shape && shape->vf_0x18() != 0x10)
        shape = nullptr;
    return reinterpret_cast<const UnkPolygonCollection2D*>(reinterpret_cast<const char*>(shape) + 0xa8);
}

void fn_71009a8ba4(UnkMagnetState_l9a8ba4* self) {
    if (!fn_71009e9bb8(self->samus))
        return;
    UnkMagnetAim_l9a8ba4* aim = self->actor->aim;
    if (aim && aim->field_0x360)
        return;

    s32 surface = self->surface;
    UnkTrackQuery query = {fn_7100c5db2c(), nullptr, -1.0f};
    if (fn_710117b08c(self->actor->animation, &query))
        surface = reinterpret_cast<UnkMagnetTweak_l9a8ba4*>(query.result)->kind;
    if (surface == 0) {
        UnkMagnetBody_l9a8ba4* body = self->actor->body;
        f32 angle = atan2f(body->y, fabsf(body->x));
        if (!(angle > *reinterpret_cast<const f32*>(reinterpret_cast<const char*>(&g_unk_71726b1438) + 0xb0))) {
            fn_71009a9434(reinterpret_cast<UnkMagnetFallState_ovb0082*>(self));
            return;
        }
    }

    UnkMagnetFallRequest_l9a8ba4 req;
    if (surface != 0) {
        u32 flags = 0;
        if (surface == 1 || surface == 2) {
            if (query.result) {
                UnkSegment2D seg = fn_710012436c(PlatformPolygons(self), self->handle);
                f32 sign = Sign((seg.start.x + seg.end.x) * 0.5f - self->actor->x);
                UnkVec3f push(sign, sign * 0.0f, sign * 0.0f);
                SetPush(self->samus, &push);
                UnkVec3f rot = fn_710007a7f0(push);
                SetRotation(self->actor, &rot);
                flags = 8;
            }
            req.params.id = self->samus->field_0x396 ? 0xbf7cd046ae83b513ull : 0xea0693966a28c0f0ull;
        }
        req.params.flags = flags | 1;
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&req));
        self->field_0x1ac = 0;
        return;
    }

    UnkVec3f dir(self->dir[0], self->dir[1], self->dir[2]);
    if (query.result) {
        UnkSegment2D seg = fn_710012436c(PlatformPolygons(self), self->handle);
        UnkVec2Result n = fn_7100125e78(&seg);
        dir = UnkVec3f(-n.x, -n.y, 0.0f);
    }

    f32 pos[3] = {self->actor->x, self->actor->y, self->actor->z};
    if (self->grab_time > 0) {
        UnkMagnetGrab_l9a8ba4* grab = self->grab;
        pos[0] = grab->x;
        pos[1] = grab->y;
        pos[2] = grab->z;
        UnkMagnetMover_l9a8ba4* mover = self->mover;
        if (mover && mover->field_0x10) {
            UnkMagnetPos_l9a8ba4* at = mover->field_0x10;
            pos[0] = (at->x - grab->ref_x) + grab->x;
            pos[1] = (at->y - grab->ref_y) + grab->y;
            pos[2] = (at->z - grab->ref_z) + grab->z;
        }
    }

    UnkVec3f back(0.0f, 0.0f, 0.0f);
    UnkVec3f rot(0.0f, 0.0f, 0.0f);
    UnkMagnetHangRequest_l9a8ba4 hang;
    InitHang(&hang);
    UnkMagnetParams_l9a8ba4 track;
    bool blocked = false;

    if (Sign(self->samus->move_x) == Sign(dir.x) && fn_71009a9784(self, pos, &hang, &track, &blocked)) {
        self->grab_time = 0;
        self->actor->field_0x3b0 = true;
        self->actor->x = hang.grab_pos[0];
        self->actor->y = hang.grab_pos[1];
        self->actor->z = hang.grab_pos[2];
        bool spin = fn_710117b348(self->actor->animation, fn_7100bfb658()) && fn_71009e9fe0(self->samus);
        if (spin) {
            UnkMagnetGmFlags_l9a8ba4* gm = reinterpret_cast<UnkMagnetGmFlags_l9a8ba4*>(g_unk_7101d47310);
            if (gm->field_0xc8 == 0 && gm->field_0x10c == 0)
                spin = true;
            else if (gm->field_0xc4 == 0)
                spin = true;
            else
                spin = gm->field_0xc6 != 0;
        }
        if (spin && !blocked) {
            UnkSamusInputSample sample;
            sample.x = 0;
            sample.y.value = 0;
            fn_71009ecf34(reinterpret_cast<UnkSamusInputMovement*>(self->samus), &sample, false);
            back = dir;
            req.field_0x3c = sample.x * dir.x;
            req.field_0x40 = sample.y.value;
            rot = fn_710007a7f0(dir);
            req.params.id = StringCrc64("hanginitspinjumpinit", 20);
            fn_71009ebdfc(self->samus, 0.2f);
            goto send_fall;
        }
        SetPush(self->samus, &(back = UnkVec3f(-dir.x, -dir.y, -dir.z)));
        UnkVec3f turned = fn_710007a7f0(back);
        SetRotation(self->actor, &turned);
        self->samus->field_0x396 = true;
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&hang));
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->actor->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&track), 0xf4061ff25a2163d6);
        VSlot<void (*)(void*)>(self->samus, 0x380)(self->samus);
        return;
    }

    {
        const f32* tunables = reinterpret_cast<const f32*>(reinterpret_cast<const char*>(&g_unk_717273c650));
        f32 t = fn_7100df5740(g_unk_7101d47310) ? tunables[0x5c / 4] : tunables[0x58 / 4];
        self->samus->field_0x2330 = dir.x;
        self->samus->field_0x2334 = t;
        self->samus->field_0x2318 = t;
        fn_71009a9628(reinterpret_cast<UnkMagnetDirState_ovb0082*>(self), &dir,
                      reinterpret_cast<UnkMagnetDirOut_ovb0082*>(&req.field_0x3c),
                      reinterpret_cast<base::math::CVector3D*>(&back), &rot,
                      reinterpret_cast<u64*>(&req.params.id));
    }
send_fall:
    req.params.flags |= 8;
    SetPush(self->samus, &back);
    SetRotation(self->actor, &rot);
    fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&req));
    self->field_0x1ac = 0;
}
