// CEmmyAIComponent unit (UnkTU811): sets the masks of the E.M.M.I.'s tunnel colliders and, when turned off, sends the
// action that ends the stagger or protector animation being played, or its "_1m" or "_turn" variant.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkTunableLine.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1122.h"
#include "game/UnkTU57.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkPathAI_b0193;
bool fn_71005540d8(UnkPathAI_b0193* self);

// The names of the three colliders used in tunnels, and of a fourth collider.
extern const CStrId g_unk_71726e1f88 __attribute__((visibility("hidden")));

// A collider, as far as its collision mask is set here.
struct UnkCollider_l553154 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void SetMask(u32 mask);  // 0x60
};

// The owner's part at +0x1f8: vf_0x2d8 answers a navigation-mesh hit.
struct UnkMover_l553154;
struct UnkMoverVtbl_l553154 {
    u8 pad_0x0[0x2d8];
    UnkNavMeshHit (*vf_0x2d8)(UnkMover_l553154* self);
};
struct UnkMover_l553154 {
    UnkMoverVtbl_l553154* vtable;
};

// The part of the AI component used here.
struct UnkEmmyAI_l553154 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkPath_l702ec4 path;  // 0x68
    u8 pad_after_path[0x2a6b8 - 0x68 - sizeof(UnkPath_l702ec4)];
    bool field_0x2a6b8;
    u32 field_0x2a6bc;
};
static_assert(__builtin_offsetof(UnkEmmyAI_l553154, path) == 0x68, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l553154, field_0x2a6bc) == 0x2a6bc, "layout");

// An optional value of the movement's parameter block.
template <class T>
struct UnkOpt_l553154 {
    T value;
    bool has;

    UnkOpt_l553154() : has(false) {}
};
struct UnkOptVec_l553154 {
    Vector3 value;
    bool has;

    UnkOptVec_l553154() : value(0.0f, 0.0f, 0.0f), has(false) {}
    void Set(const Vector3& v) {
        value = v;
        has = true;
    }
};

// The block sent to the movement (vtable g_unk_7101a24db8, kind 1).
struct UnkMoveRequest_l553154 {
    void** vtable;
    UnkOpt_l553154<f32> speed;  // 0x8
    UnkOpt_l553154<u32> field_0x10;
    UnkOptVec_l553154 field_0x18;
    UnkOptVec_l553154 dir;  // 0x28

    UnkMoveRequest_l553154() { vtable = g_unk_7101a24db8 + 2; }
};
struct UnkMoveParams_l553154 : UnkMoveRequest_l553154 {
    u32 kind;  // 0x38
    UnkOpt_l553154<bool> field_0x3c;
    UnkOpt_l553154<bool> field_0x3e;
    UnkOpt_l553154<bool> field_0x40;
    Vector3 field_0x44;
    bool has_0x44;
    UnkOpt_l553154<bool> field_0x51;

    UnkMoveParams_l553154() : field_0x44(0.0f, 0.0f, 0.0f), has_0x44(false) { kind = 1; }
};

inline UnkCollider_l553154* FindCollider_l553154(UnkCollisionContainer* collision, const CStrId& name) {
    return reinterpret_cast<UnkCollider_l553154*>(fn_71008640a4(collision, &name));
}

inline bool IsPlaying_l553154(const UnkActor* owner, const CStrId& name) {
    return CAnimationComponent_IsPlayingActionNameContaining(
        static_cast<UnkStruct_710117af10*>(owner->field_0x220),
        reinterpret_cast<UnkCls_710117af10**>(const_cast<CStrId*>(&name)), false);
}

inline bool IsInMode4_l553154(const UnkActor* owner) {
    void* movement = owner->field_0x218;
    return movement ? fn_71010cc3a4(movement) == 4 : false;
}

inline const Matrix44& MatrixOf_l553154(const UnkActor* owner) {
    return fn_710002614c(reinterpret_cast<const Matrix44*>(owner->field_0x38));
}

inline CVector3D PositionOf_l553154(const UnkActor* owner) {
    const Matrix44& matrix = MatrixOf_l553154(owner);
    return {matrix.m[2], matrix.m[6], matrix.m[10]};
}

inline Vector3 ForwardOf_l553154(const UnkActor* owner) {
    const Matrix44& matrix = MatrixOf_l553154(owner);
    return Vector3(matrix.m[2], matrix.m[6], matrix.m[10]);
}

inline Vector3 BackwardOf_l553154(const UnkActor* owner) {
    const Matrix44& matrix = MatrixOf_l553154(owner);
    return Vector3(-matrix.m[2], -matrix.m[6], -matrix.m[10]);
}

inline UnkNavMeshHit MeshHitOf_l553154(const UnkActor* owner) {
    UnkMover_l553154* mover = static_cast<UnkMover_l553154*>(owner->field_0x1f8);
    return mover->vtable->vf_0x2d8(mover);
}

inline bool IsSamePoint_l553154(const CVector2D& a, const UnkProbePoint_l9e6684& b) {
    return a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x && a.y - g_unk_7101647774 <= b.y &&
           a.y + g_unk_7101647774 >= b.y;
}

// The id's string, counting the read.
inline const base::global::CRntString& StringOf_l553154(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// Whether the owner's animations have the action, looked up under the "chasereachable" key or under none.
inline bool HasAction_l553154(const UnkActor* owner, const CStrId& name, bool reachable) {
    UnkStruct_7101176ea8* animation = static_cast<UnkStruct_7101176ea8*>(owner->field_0x220);
    u64 key = name.data->Key();
    if (reachable)
        return fn_7101176e0c(animation, key, StringCrc64("chasereachable", 14)) != nullptr;
    return fn_7101176e0c(animation, key, ~0ull) != nullptr;
}

bool fn_7100553154(UnkEmmyAI_l553154* self, bool on) {
    self->field_0x2a6b8 = false;
    self->field_0x2a6bc = 0;

    if (self->owner->field_0x2a0) {
        UnkCollider_l553154* left = FindCollider_l553154(self->owner->field_0x2a0, g_unk_71726e1f70[0]);
        UnkCollider_l553154* right = FindCollider_l553154(self->owner->field_0x2a0, g_unk_71726e1f70[2]);
        UnkCollider_l553154* middle = FindCollider_l553154(self->owner->field_0x2a0, g_unk_71726e1f70[1]);
        if (left && middle) {
            if (on) {
                left->SetMask(0x100000);
                right->SetMask(0);
                middle->SetMask(0);
            } else {
                left->SetMask(0);
                right->SetMask(0);
                middle->SetMask(0);
            }
        }
        if (UnkCollider_l553154* body = FindCollider_l553154(self->owner->field_0x2a0, g_unk_71726e1f88))
            body->SetMask(on ? 0x10002000 : 0);
    }

    if (self->owner->field_0x260 && fn_710113d83c(self->owner->field_0x260))
        return false;

    static const CStrId s_recovery("stagger-recovery", true);
    static const CStrId s_tunnel_recovery("emmytunnel-stagger-recovery", true);
    if (IsInMode4_l553154(self->owner) || on || !self->owner->field_0x220)
        return false;

    CStrId action(CStrId::Empty());
    static const CStrId s_ground_trigger("spr_groundprotectortrigger", true);
    if (IsPlaying_l553154(self->owner, s_ground_trigger)) {
        static const CStrId s_end("spr_groundprotectortriggerend", true);
        action = s_end;
    } else {
        static const CStrId s_ceiling_trigger("spr_ceilingprotectortrigger", true);
        if (IsPlaying_l553154(self->owner, s_ceiling_trigger)) {
            static const CStrId s_end("spr_ceilingprotectortriggerend", true);
            action = s_end;
        } else {
            static const CStrId s_ground_stagger("spr_groundstagger", true);
            if (IsPlaying_l553154(self->owner, s_ground_stagger)) {
                action = s_recovery;
            } else {
                static const CStrId s_ceiling_stagger("spr_ceilingstagger", true);
                if (IsPlaying_l553154(self->owner, s_ceiling_stagger)) {
                    static const CStrId s_end("spr_ceilingstaggerend", true);
                    action = s_end;
                } else {
                    static const CStrId s_ground_hot("groundstaggerheadprocthot", true);
                    if (IsPlaying_l553154(self->owner, s_ground_hot)) {
                        action = s_recovery;
                    } else {
                        static const CStrId s_ceiling_hot("ceilingstaggerhot", true);
                        if (IsPlaying_l553154(self->owner, s_ceiling_hot)) {
                            static const CStrId s_end("spr_ceilingstaggerend", true);
                            action = s_end;
                        } else {
                            static const CStrId s_grab_loop("grabemmysamus-stagger_loop", true);
                            if (IsPlaying_l553154(self->owner, s_grab_loop)) {
                                action = s_recovery;
                            } else {
                                static const CStrId s_grab_tunnel_loop("grabemmysamustunnel-stagger_loop", true);
                                if (IsPlaying_l553154(self->owner, s_grab_tunnel_loop))
                                    action = s_tunnel_recovery;
                            }
                        }
                    }
                }
            }
        }
    }

    if (action.data != &g_string_pool->empty) {
        const bool reachable = fn_7101178e6c(static_cast<UnkTakumakuComponent*>(self->owner->field_0x220), 10);

        CVector2D position;
        {
            CVector3D place = PositionOf_l553154(self->owner);
            fn_710007b430(&position, &place);
        }
        CVector2D at;
        {
            UnkNavMeshHit hit = MeshHitOf_l553154(self->owner);
            at.x = hit.point.x;
            at.y = hit.point.y;
        }
        UnkProbePoint_l9e6684 end = fn_71001182bc(reinterpret_cast<UnkStruct_0x48*>(&self->path), 0.03f, at, position,
                                                  reinterpret_cast<const UnkMatrix44_7100078c9c&>(g_unk_7101a1a680));
        const f32 dx = end.x - at.x;
        const f32 dy = end.y - at.y;
        const f32 distance = sqrtf(dx * dx + dy * dy);
        const f32 needed = IsSamePoint_l553154(self->path.points[0].pos, end) ||
                                   IsSamePoint_l553154(self->path.points[self->path.count - 1].pos, end)
                               ? 110.0f
                               : 200.0f;
        if (distance + 0.1f < needed) {
            UnkTunableLine text(StringOf_l553154(action));
            CRntString_AppendCString(&text, "_1m");
            CStrId shorter(*text.Str(), true);
            if (HasAction_l553154(self->owner, shorter, reachable))
                action = shorter;
        }

        if (fn_71005540d8(reinterpret_cast<UnkPathAI_b0193*>(self))) {
            UnkTunableLine text(StringOf_l553154(action));
            CRntString_AppendCString(&text, "_turn");
            CStrId turning(*text.Str(), true);
            if (HasAction_l553154(self->owner, turning, reachable)) {
                action = turning;
                UnkMoveParams_l553154 params;
                params.dir.Set(BackwardOf_l553154(self->owner));
                params.field_0x18.Set(BackwardOf_l553154(self->owner));
                fn_71010c7e6c(static_cast<UnkEffectSink*>(self->owner->field_0x218), &params, 0);
            }
        } else {
            UnkMoveParams_l553154 params;
            params.dir.Set(ForwardOf_l553154(self->owner));
            params.field_0x18.Set(ForwardOf_l553154(self->owner));
            fn_71010c7e6c(static_cast<UnkEffectSink*>(self->owner->field_0x218), &params, 0);
        }

        UnkSendAction(self->owner->field_0x220, action.data->Key(), 0xf4061ff25a2163d6, 0,
                      base::global::timeline::AllLayers().bits);
    }
    return false;
}
