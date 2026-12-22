// CGoliathXBurstProjectionBombsAttack's unit: the attack's start. Drops the handles it holds, then walks the owner
// to a point beside it or sends an animation action, by how far it stands from the middle of the AI's range, and
// listens to the owner's animation. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CGoliathXBurstProjectionBombsAttack.h"
#include "game/UnkActionSend.h"
#include "game/UnkAttack.h"
#include "game/UnkShakernautId.h"
#include "game/UnkTimelineCalls.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

extern u64 g_unk_7101649fc0;
extern void* g_unk_7101a25b60[];
void fn_71005865c0();
void fn_71005865c4();

struct UnkBombsAttack_l584590;
void fn_7100584590(UnkBombsAttack_l584590* self);

struct UnkGoliathXRange_l583e74 {
    f32 left;
    f32 floor;
    f32 right;
};

struct UnkGoliathXAI_l583e74 : ReflectedObject {
    u8 pad_0x8[0x14c68];
    UnkGoliathXRange_l583e74 range;  // 0x14c70
};
static_assert(__builtin_offsetof(UnkGoliathXAI_l583e74, range) == 0x14c70, "layout");

struct UnkGoliathXActor_l583e74 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
    u8 pad_0x78[0x1a8];
    void* animation;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* navigation;  // 0x298
    u8 pad_0x2a0[0x48];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkGoliathXActor_l583e74, timeline) == 0x2e8, "layout");

struct UnkGoliathXVec_l583e74 {
    f32 x;
    f32 y;
    f32 z;
};

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkGoliathXPoint_l583e74 {
    void** vtable;
    UnkGoliathXVec_l583e74 point;
};

struct UnkGoliathXGotoParams_l583e74 {
    void** vtable;
    u8 dir[13];  // 0x8: a direction and its set flag
    u8 pad_0x15[0x7];
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    void* context;  // 0x20
    void (*callback)();  // 0x28
    bool has_callback;  // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    f32 field_0x38;
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool field_0x88;

    UnkGoliathXGotoParams_l583e74() {
        field_0x1c = false;
        context = nullptr;
        callback = nullptr;
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        __builtin_memset(dir, 0, sizeof(dir));
        value = base::reflection::refl_EmptyValue();
        field_0x58 = false;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
        field_0x88 = false;
        field_0x34 = 1;
    }
    ~UnkGoliathXGotoParams_l583e74() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    void SetDirection(f32 x, f32 y, f32 z) {
        UnkGoliathXVec_l583e74* out = reinterpret_cast<UnkGoliathXVec_l583e74*>(dir);
        out->x = x;
        out->y = y;
        out->z = z;
        dir[12] = 1;
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void SetValue(const CType* type, const void* object) {
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, object);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, object, false);
        }
    }
};

// The listener on the owner's animation: the callback with its context, and the weak handle of what it listens to.
struct UnkGoliathXAnimLink_l583e74 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    void Detach() {
        if (WeakHandle* handle = ref.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

struct UnkGoliathXBombsAttack_l583e74 {
    u8 pad_0x0[0x8];
    UnkGoliathXActor_l583e74* owner;
    u8 pad_0x10[0x4];
    bool started;  // 0x14
    u8 pad_0x15[0x1b];
    f32 offset_same;   // 0x30
    f32 offset_other;  // 0x34
    WeakHandle** handles;  // 0x38
    u32 handle_count;      // 0x40
    u8 pad_0x44[0x1c];
    u32 field_0x60;
    u8 pad_0x64[0xc];
    UnkGoliathXAnimLink_l583e74 link;  // 0x70
};

struct UnkGoliathXAnimName_l583e74 {
    u8 pad_0x0[0x30];
    u64 id;
};

static const u64 kTrack = 0xf4061ff25a2163d6;

static inline s32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

// The object as the Goliath X's AI component, or null when it is not one.
static inline UnkGoliathXAI_l583e74* AsGoliathX(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100587ee4()) ? static_cast<UnkGoliathXAI_l583e74*>(object)
                                                                          : nullptr;
}

void fn_7100583e74(UnkGoliathXBombsAttack_l583e74* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    for (u64 i = 0; i < self->handle_count; ++i) {
        if (WeakHandle* handle = self->handles[i]) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    self->handle_count = 0;
    self->field_0x60 = 0;
    self->started = false;

    ReflectedObject* object = self->owner->ai;
    UnkGoliathXAI_l583e74* ai = object ? AsGoliathX(object) : nullptr;
    void* animation = self->owner->animation;
    if ((ai != nullptr) & (animation != nullptr) && self->owner->timeline) {
        UnkTimelineComponent* timeline = self->owner->timeline;
        const UnkGoliathXRange_l583e74& range = ai->range;
        {
            u32 all = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_7101649fc0, &all, false, -1.0f);
        }
        f32 middle = range.left + (range.right - range.left) * 0.5f;
        UnkGoliathXActor_l583e74* owner = self->owner;
        f32 delta = middle - owner->xform.m[3];
        if (__builtin_fabsf(middle - owner->xform.m[3]) > 250.0f) {
            f32 side = Sign(delta);
            f32 y = owner->xform.m[7];
            f32 facing = Sign(fn_710002614c(&owner->xform).m[2]);
            f32 offset = side == facing ? self->offset_same : self->offset_other;
            UnkGoliathXActor_l583e74* mover = self->owner;
            f32 x = mover->xform.m[3];
            self->started = true;
            if (void* navigation = mover->navigation) {
                f32 goal = middle - offset * facing;
                if (side != Sign(goal - x))
                    goal = x + side * 20.0f;
                UnkGoliathXGotoParams_l583e74 params;
                const base::math::Matrix44& m = fn_710002614c(&mover->xform);
                params.SetDirection(m.m[2], m.m[6], m.m[10]);
                params.field_0x3f = false;
                params.field_0x40 = true;
                params.field_0x38 = 20.0f;
                params.field_0x3c = true;
                UnkGoliathXPoint_l583e74 point;
                point.vtable = g_unk_7101a25b60 + 2;
                point.point.x = goal;
                point.point.y = y;
                point.point.z = 0.0f;
                params.field_0x88 = true;
                params.SetValue(fn_7100701c54(), &point);
                params.context = self;
                params.callback = fn_71005865c0;
                params.has_callback = true;
                fn_71006f4b0c(navigation, &params, 1);
            }
        } else {
            if (!(__builtin_fabsf(delta) <= 150.0f)) {
                f32 side = Sign(delta);
                f32 facing = Sign(fn_710002614c(&owner->xform).m[2]);
                if (side == facing)
                    UnkSendAction(animation,
                                  reinterpret_cast<UnkGoliathXAnimName_l583e74*>(g_unk_71726e55b8)->id, kTrack, 1,
                                  base::global::timeline::AllLayers().bits);
                else
                    UnkSendAction(animation,
                                  reinterpret_cast<UnkGoliathXAnimName_l583e74*>(g_unk_71726e55c0)->id, kTrack, 1,
                                  base::global::timeline::AllLayers().bits);
            } else {
                UnkSendAction(animation, 0x800830e9bd22c437, kTrack, 1, base::global::timeline::AllLayers().bits);
            }
            fn_7100584590(reinterpret_cast<UnkBombsAttack_l584590*>(self));
        }
    }

    UnkShakernautId_b53 id;
    id.value = 0x40;
    fn_7101178564(static_cast<UnkShakernautCtrl_b53*>(animation), &id, true, true);

    self->link.context = self;
    self->link.callback = fn_71005865c4;
    self->link.Attach(static_cast<UnkWeakTarget*>(animation));
}
