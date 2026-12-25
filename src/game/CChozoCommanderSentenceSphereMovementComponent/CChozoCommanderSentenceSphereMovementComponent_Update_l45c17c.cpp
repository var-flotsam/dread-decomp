// CChozoCommanderSentenceSphereMovementComponent's unit: a per-frame update (fn_710045c17c). While held
// (state 0) the owner sits on the holder's point plus an offset; once the owner's life is over it sends its
// timeline the end's id and spawns its effect, once; and its height is eased back to zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCollisionComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkMovementComponent.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkXformNode.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "types.h"

struct UnkMatrix44Words {
    u32 m[16];

    UnkMatrix44Words() {}
    UnkMatrix44Words(const UnkMatrix44Words& other);
};

UnkMatrix44Words CopyMatrixWithoutTranslation(const UnkMatrix44Words* src);

extern const u64 g_unk_7101649750;
extern const u64 g_unk_7101649738;
__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_7101649740;
__attribute__((visibility("hidden"))) extern const u64 g_unk_71726ca0f8;

struct UnkSphereOwnerState_l45c17c {
    u8 pad_0x0[0x70];
    s32 mode;  // 0x70
};

struct UnkSphereOwner_l45c17c {
    void** vtable;
    u8 pad_0x8[0x30];
    u8 field_0x38[0xc];  // the transform, as in game/UnkActor.h
    f32 x;               // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x150];
    UnkSphereOwnerState_l45c17c* state;  // 0x1b8
    u8 pad_0x1c0[0xc0];
    void* field_0x280;  // 0x280
    u8 pad_0x288[0x18];
    UnkStruct_7100861148* collision;  // 0x2a0
    u8 pad_0x2a8[0x40];
    UnkTimelineComponent* timeline;  // 0x2e8
    u8 pad_0x2f0[0xc0];
    bool moved;  // 0x3b0

    Transform* Xform() { return reinterpret_cast<Transform*>(field_0x38); }
    base::math::Vector3 Position() const { return base::math::Vector3(x, y, z); }
    void vf_0xd0(const base::math::Vector3* position, bool teleport) {
        reinterpret_cast<void (*)(UnkSphereOwner_l45c17c*, const base::math::Vector3*, bool)>(vtable[0xd0 / 8])(
            this, position, teleport);
    }
};
static_assert(__builtin_offsetof(UnkSphereOwner_l45c17c, state) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkSphereOwner_l45c17c, collision) == 0x2a0, "layout");
static_assert(__builtin_offsetof(UnkSphereOwner_l45c17c, timeline) == 0x2e8, "layout");
static_assert(__builtin_offsetof(UnkSphereOwner_l45c17c, moved) == 0x3b0, "layout");

struct UnkSphereAnchor_l45c17c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x194];
    UnkEntity* model;  // 0x228
};
static_assert(__builtin_offsetof(UnkSphereAnchor_l45c17c, model) == 0x228, "layout");

struct UnkSphereHolder_l45c17c {
    u8 pad_0x0[0x10];
    UnkSphereAnchor_l45c17c* anchor;  // 0x10
};

struct UnkSentenceSphere_l45c17c {
    u8 pad_0x0[0x30];
    UnkSphereOwner_l45c17c* owner;  // 0x30
    u8 pad_0x38[0x1f8];
    UnkSphereHolder_l45c17c* holder;  // 0x230
    u8 pad_0x238[0x3a0];
    s32 state;       // 0x5d8
    f32 size;        // 0x5dc
    f32 base_size;   // 0x5e0
    u8 pad_0x5e4[4];
    bool end_started;  // 0x5e8
};
static_assert(__builtin_offsetof(UnkSentenceSphere_l45c17c, state) == 0x5d8, "layout");
static_assert(__builtin_offsetof(UnkSentenceSphere_l45c17c, end_started) == 0x5e8, "layout");

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Spawns the effect at `path` with the given placement, looping, played backwards.
static inline void SpawnEffect(UnkModelManager* manager, const void* path, base::math::Vector3 position, base::math::Vector3 rotation,
                               base::math::Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true);
    if (!fx)
        return;
    fx->vtable->set_position(fx, &position);
    fx->vtable->set_rotation(fx, &rotation);
    fx->vtable->set_scale(fx, &scale);
    fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
    fx->vtable->set_loop(fx, true);
    fx->vtable->set_speed(fx, -1.0f);
    fn_71011a9bb4(manager, fx);
}

// The address of a temporary, for the callees that take their matrix by pointer.
template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

void fn_710045c17c(UnkSentenceSphere_l45c17c* self, f32 dt) {
    fn_71010d1a90(reinterpret_cast<UnkMovementComponent*>(self), dt);

    if (self->state == 0) {
        base::math::Vector3 position = self->holder->anchor->xform.GetTranslation();
        base::math::Matrix44 m = {};
        m.m[15] = 1.0f;
        m.m[10] = 1.0f;
        m.m[5] = 1.0f;
        m.m[0] = 1.0f;
        if (fn_71011735e8(self->holder->anchor->model, &g_unk_7101649738, &m, 0)) {
            position = base::math::Vector3(m.m[3], m.m[7], m.m[11]);
            base::math::Vector3 offset = TransformPointByMatrixWithPerspectiveDivide(
                reinterpret_cast<const UnkMat4f*>(AddressOf(CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&m)))),
                &g_unk_7101649740);
            position.x = offset.x + position.x;
            position.y = offset.y + position.y;
            position.z = offset.z + position.z;
        }
        self->owner->vf_0xd0(&position, true);
    }

    if (!self->end_started) {
        UnkSphereOwner_l45c17c* owner = self->owner;
        UnkTimelineComponent* timeline;
        UnkStruct_7100861148* collision;
        if (owner->state && (timeline = owner->timeline) && (collision = owner->collision) &&
            owner->state->mode == 2) {
            self->end_started = true;
            {
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &g_unk_7101649750, &mask.id, false, -1.0f);
            }
            fn_7100861148(collision);
            if (self->owner->field_0x280) {
                f32 scale = self->size / self->base_size;
                SpawnEffect(ModelManager(), &g_unk_71726ca0f8, self->owner->Position(),
                            base::math::Vector3(0.0f, 0.0f, self->owner->Xform()->GetAngle().z), base::math::Vector3(scale, scale, scale));
            }
        }
    }

    // Ease the height back to zero at 200 units a second.
    UnkSphereOwner_l45c17c* owner = self->owner;
    base::math::Vector3 position = owner->Position();
    if (0.0f <= position.z + 0.001f && position.z - 0.001f <= 0.0f)
        return;
    f32 step = dt * 200.0f;
    if (position.z > 0.0f) {
        position.z = position.z - step;
        if (position.z <= 0.0f)
            position.z = 0.0f;
    } else {
        position.z = step + position.z;
        if (position.z >= 0.0f)
            position.z = 0.0f;
    }
    owner->Xform()->SetTranslation(position);
    owner->moved = true;
}
