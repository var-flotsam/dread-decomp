// UnkTU1102 (CXParasiteAIComponent unit): the parasite's per-frame update. It dies early in some states,
// steps its timer, follows its prey, reports its motion to the animation, runs its state and the base
// update. Names and layouts are placeholders.
#include <math.h>
#include "../../game_s7/PropertyBagS7.h"
#include "base/math/Matrix44.h"
#include "base/UnkMatrix44Words.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkTU2702.h"
#include "game/UnkXParasiteAI.h"
#include "game/CBlackboard.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU341.h"
#include "game/UnkTU54.h"
#include "game/UnkTypedValue.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

u64 fn_710110f224(char* p0);
u64 fn_710110f230(char* p0);
void fn_71006e8a18(UnkXParasiteAI* self);
void fn_71006e8bd4(UnkXParasiteAI* self);
void fn_71006e9798(UnkXParasiteAI* self, void* target);
void fn_71006e8e8c(UnkXParasiteAI* self);
void fn_71006e808c(UnkXParasiteAI* self);
void fn_71006e9aa8(UnkXParasiteAI* self);

__attribute__((visibility("hidden"))) extern UnkPropertyName g_unk_717270b8e8;
// The animation values the motion is reported under: its amount and its angle.
__attribute__((visibility("hidden"))) extern CStrId g_unk_717270b8f8[2];

// What fn_71006e9384 is asked to do (only the kind is set here).
struct UnkXParasiteMode_A3_b75 {
    u32 kind;
    u32 unk_0x4;
    u64 unk_0x8;
};

struct UnkXParasiteGroup_l6e83dc {
    u8 pad_0x0[0x1b8];
    bool field_0x1b8;
};

struct UnkXParasiteGroupSrc_l6e83dc {
    u8 pad_0x0[0x10];
    void* src;  // 0x10
};

struct UnkXParasiteOwner_l6e83dc : UnkActor {
    u8 pad_0x380[0x18];
    UnkXParasiteGroupSrc_l6e83dc* field_0x398;
    u8 pad_0x3a0[0x10];
    bool field_0x3b0;
};
static_assert(__builtin_offsetof(UnkXParasiteOwner_l6e83dc, field_0x3b0) == 0x3b0, "layout");

// What the handle at +0x147a0 holds.
struct UnkXParasiteSpot_l6e83dc {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    bool field_0x1b0;
    u8 pad_0x1b1[3];
    bool field_0x1b4;
};

struct UnkXParasiteSpotHandle_l6e83dc {
    u8 pad_0x0[0x10];
    UnkXParasiteSpot_l6e83dc* spot;  // 0x10
};

// The movement's speed source at +0x146c8.
struct UnkXParasiteSpeed_l6e83dc {
    void** vtable;
    f32 Speed(UnkActor* owner) {
        return reinterpret_cast<f32 (*)(UnkXParasiteSpeed_l6e83dc*, UnkActor*)>(vtable[0xb0 / 8])(this, owner);
    }
};


struct UnkXParasiteSelf_l6e83dc {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkXParasiteOwner_l6e83dc* owner;  // 0x30
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x14f8 - 0x1350];
    f32 field_0x14f8;
    u8 pad_0x14fc[0x15c4 - 0x14fc];
    base::math::CVector3D field_0x15c4;
    bool field_0x15d0;
    u8 pad_0x15d1[0x146c8 - 0x15d1];
    UnkXParasiteSpeed_l6e83dc* speed;  // 0x146c8
    u8 pad_0x146d0[0x10];
    s32 state;  // 0x146e0
    s32 field_0x146e4;
    u8 pad_0x146e8[4];
    bool field_0x146ec;
    u8 pad_0x146ed[3];
    base::math::CVector3D motion;  // 0x146f0
    f32 timer;  // 0x146fc
    u8 pad_0x14700[0xc];
    f32 timer_limit;  // 0x1470c
    u8 pad_0x14710[0x14798 - 0x14710];
    WeakHandle* prey;  // 0x14798
    UnkXParasiteSpotHandle_l6e83dc* spot;  // 0x147a0
};
static_assert(__builtin_offsetof(UnkXParasiteSelf_l6e83dc, blackboard) == 0x1260, "layout");
static_assert(__builtin_offsetof(UnkXParasiteSelf_l6e83dc, speed) == 0x146c8, "layout");
static_assert(__builtin_offsetof(UnkXParasiteSelf_l6e83dc, motion) == 0x146f0, "layout");
static_assert(__builtin_offsetof(UnkXParasiteSelf_l6e83dc, timer_limit) == 0x1470c, "layout");
static_assert(__builtin_offsetof(UnkXParasiteSelf_l6e83dc, prey) == 0x14798, "layout");

// The address of a temporary, for the callees that take their matrix by pointer.
template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

// Stores the value at `value` (a string id) under `name` in the blackboard section `section` names (unless
// the blackboard is locked).
static inline void SetSectionStrId(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, void* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<CStrId>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

static inline UnkXParasiteAI* AsAI(UnkXParasiteSelf_l6e83dc* self) {
    return reinterpret_cast<UnkXParasiteAI*>(self);
}

static inline bool HasPrey(UnkXParasiteSelf_l6e83dc* self) {
    return self->prey && self->prey->target;
}

// The actor's position (the translation column of its transform).
static inline base::math::CVector3D Position(UnkActor* actor) {
    return base::math::CVector3D(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline void SetPosition(UnkXParasiteOwner_l6e83dc* owner, const base::math::CVector3D& pos) {
    base::math::CVector3D p = pos;
    owner->field_0x44 = p.x;
    owner->field_0x54 = p.y;
    owner->field_0x64 = p.z;
    owner->field_0x3b0 = true;
}

static inline PropertyBag* AnimationBag(UnkActor* owner) {
    return reinterpret_cast<PropertyBag*>(static_cast<UnkAnimationComponent*>(owner->field_0x220)->field_0x80);
}

void fn_71006e83dc(UnkXParasiteSelf_l6e83dc* self, f32 dt) {
    if (self->field_0x14f8 > 3.0f && (u32)(self->state - 1) <= 1) {
        fn_7100232c68(self->owner);
        return;
    }
    UnkXParasiteGroupSrc_l6e83dc* src = self->owner->field_0x398;
    if (src && src->src) {
        UnkXParasiteGroup_l6e83dc* group = reinterpret_cast<UnkXParasiteGroup_l6e83dc*>(fn_71011277a4(src->src));
        if (group && !group->field_0x1b8 && !HasPrey(self)) {
            if (!fn_710110c83c(self)) {
                fn_7100232c68(self->owner);
                return;
            }
            s32 state = self->state;
            if (!((u32)(state - 6) < 2 || state == 2)) {
                if (state == 8) {
                    fn_7100232c68(self->owner);
                    return;
                }
                fn_71006e808c(AsAI(self));
                fn_71006e892c(AsAI(self));
            }
        }
    }

    self->timer += dt;
    if (self->timer_limit >= 0.0f && self->timer >= self->timer_limit) {
        self->timer_limit = -1.0f;
        fn_71006e8a18(AsAI(self));
    }
    fn_71006e8bd4(AsAI(self));

    if (HasPrey(self)) {
        UnkActor* prey = reinterpret_cast<UnkActor*>(self->prey->target);
        if (!(self->state == 5 && self->field_0x146e4 == 4)) {
            UnkXParasiteHolder* holder = static_cast<UnkXParasiteHolder*>(self->owner->field_0x228);
            if (holder && holder->shape && holder->shape->field_0x114) {
                base::math::CVector3D pos = Position(prey);
                if (char* ai = static_cast<char*>(prey->field_0x240)) {
                    UnkEntity* model = static_cast<UnkEntity*>(prey->field_0x228);
                    CStrId* node = reinterpret_cast<CStrId*>(fn_710110f224(ai));
                    if (model && node->data != &g_string_pool->empty) {
                        base::math::Matrix44 m = {};
                        m.m[15] = 1.0f;
                        m.m[10] = 1.0f;
                        m.m[5] = 1.0f;
                        m.m[0] = 1.0f;
                        bool found;
                        {
                            u64 key = reinterpret_cast<CStrId*>(fn_710110f224(ai))->data->Key();
                            found = fn_71011735e8(model, &key, &m, 0);
                        }
                        if (found) {
                            f32 tx = m.m[3];
                            f32 tz = m.m[11];
                            f32 ty = m.m[7];
                            // The node's offset, turned by the node's rotation.
                            base::math::CVector3D offset = TransformPointByMatrixWithPerspectiveDivide(
                                reinterpret_cast<const UnkMat4f*>(AddressOf(
                                    CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&m)))),
                                reinterpret_cast<const base::math::CVector3D*>(fn_710110f230(ai)));
                            pos.x = tx + offset.x;
                            pos.y = ty + offset.y;
                            pos.z = tz + offset.z;
                        }
                    }
                }
                SetPosition(self->owner, pos);
                self->motion = base::math::CVector3D(0.0f, 0.0f, 0.0f);
            }
        }
    }

    if (self->owner->field_0x220) {
        f32 x = self->motion.x;
        f32 y = self->motion.y;
        f32 z = self->motion.z;
        f32 scale = self->state == 0 ? 0.75f : 2.0f;
        f32 length = sqrtf(x * x + y * y + z * z);
        f32 ratio = length / (scale * self->speed->Speed(self->owner));
        f32 amount = !(ratio <= 0.0f) ? (!(ratio >= 1.0f) ? ratio : 1.0f) : 0.0f;
        f32 angle = atan2f(y, x) * 180.0f / 3.14159265358979323846;
        fn_710033187c(AnimationBag(self->owner), g_unk_717270b8f8[0], amount);
        fn_710033187c(AnimationBag(self->owner), g_unk_717270b8f8[1], angle);
    }

    switch (self->state) {
    case 0:
        if (void* movement = self->owner->field_0x218) {
            base::math::CVector3D motion = self->motion;
            fn_71010d08d4(static_cast<UnkMovement_71010d08d4*>(movement),
                          reinterpret_cast<const UnkMovementVec_71010d08d4*>(&motion), true);
        }
        break;
    case 4:
        self->field_0x15d0 = true;
        self->field_0x15c4 = Position(self->owner);
        break;
    case 5:
        if (!HasPrey(self)) {
            UnkXParasiteSpotHandle_l6e83dc* handle = self->spot;
            if (handle && handle->spot) {
                UnkXParasiteSpot_l6e83dc* spot = handle->spot;
                if (!spot->field_0x1b4 || (spot->field_0x1b0 && !spot->field_0x1a8)) {
                    UnkXParasiteMode_A3_b75 mode;
                    mode.kind = 1;
                    fn_71006e9384(AsAI(self), &mode);
                    self->field_0x146e4 = 5;
                    self->timer = 0.0f;
                    self->timer_limit = 1.0f;
                } else {
                    fn_71006e9798(AsAI(self), spot);
                }
            }
        }
        fn_71006e9aa8(AsAI(self));
        break;
    case 6:
        if (UnkActor* actor = fn_7100d7c990(self->owner))
            SetSectionStrId(&self->blackboard, g_unk_71726b7cb8, &g_unk_717270b8e8, actor->field_0x30);
        break;
    case 8:
        fn_71006e8e8c(AsAI(self));
        break;
    }

    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);

    if (self->field_0x146ec && !HasPrey(self) && fn_7100d7c990(self->owner)) {
        UnkXParasiteOwner_l6e83dc* owner = self->owner;
        SetPosition(owner, Position(fn_7100d7c990(owner)));
    }
}
