// Unit 2702 (CAIComponent): updates the effect parts the AI's owner shows: where the followed point lies goes to
// two parts' materials, and two more parts are placed ahead of the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkMatrix44Words.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CCollisionComponent.h"
#include "game/CFXComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2712.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector4D;
using base::math::UnkVector4D;
using base::math::Vector3;

struct UnkStartSelf_i;
void fn_710110e554(UnkStartSelf_i* self);

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172a06318;
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172a06320;

// The bounds fn_71008653c0 returns.
struct UnkSonarBounds_la0fbd8 {
    f32 min_x, min_y;
    f32 max_x, max_y;

    UnkSonarBounds_la0fbd8(const UnkSonarBounds_la0fbd8& o)
        : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}
};

struct UnkFxShaderConst_l104998 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

struct UnkFxMaterial_l104998 {
    u8 pad_0x0[0x240];
    CVector4D offset;  // 0x240
    u8 pad_0x250[0x10];
    CVector4D strength;  // 0x260
    u8 pad_0x270[0x2e0 - 0x270];
    UnkFxShaderConst_l104998* offsetConst;  // 0x2e0
    u8 pad_0x2e8[0x8];
    UnkFxShaderConst_l104998* strengthConst;  // 0x2f0

    void SetOffset(const CVector4D& v) {
        fn_710007b518(&offset, &v);
        if (offsetConst)
            *offsetConst->value = v;
    }
    void SetStrength(const CVector4D& v) {
        fn_710007b518(&strength, &v);
        if (strengthConst)
            *strengthConst->value = v;
    }
};
static_assert(__builtin_offsetof(UnkFxMaterial_l104998, strengthConst) == 0x2f0, "layout");

struct UnkFxMaterialList_l104998 {
    u8 pad_0x0[0x48];
    UnkFxMaterial_l104998** items;  // 0x48
};

struct UnkFxMaterialSet_l104998 {
    u8 pad_0x0[0x78];
    UnkFxMaterialList_l104998* list;  // 0x78
};

struct UnkFxTrail_l104998 {
    u8 pad_0x0[0x88];
    UnkFxMaterial_l104998* material;  // 0x88
};

struct UnkFxPart_l104998 {
    void** vtable;
    u8 pad_0x8[0x3];
    u8 index;  // 0xb
    u8 pad_0xc[0x150 - 0xc];
    UnkFxTrail_l104998* trail;  // 0x150
    u8 pad_0x158[0x8];
    UnkFxMaterialSet_l104998* materials;  // 0x160

    UnkFxMaterial_l104998* Material(u32 i) { return materials->list->items[i]; }
    void SetPosition(const Vector3& pos) {
        reinterpret_cast<void (*)(UnkFxPart_l104998*, const Vector3&)>(vtable[0x10 / 8])(this, pos);
    }
};
static_assert(__builtin_offsetof(UnkFxPart_l104998, materials) == 0x160, "layout");

struct UnkLifeState_l104998 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkAIEffectsData_l104998 {
    u8 pad_0x0[0x470];
    f32 strength;  // 0x470
};

struct UnkAIEffects_l104998 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x15c4 - 0x38];
    Vector3 pos;  // 0x15c4
    u8 pad_0x15d0[0x40];
    UnkAIEffectsData_l104998* data;  // 0x1610
    u8 pad_0x1618[0x1464c - 0x1618];
    Vector3 direction;  // 0x1464c
};
static_assert(__builtin_offsetof(UnkAIEffects_l104998, data) == 0x1610, "layout");
static_assert(__builtin_offsetof(UnkAIEffects_l104998, direction) == 0x1464c, "layout");

template <class T>
inline const T* AddressOf_l104998(const T& value) {
    return &value;
}

// The actor's position (the translation column of its transform).
inline Vector3 Position_l104998(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline Vector3 Scaled_l104998(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

inline UnkFxPart_l104998* FindPart_l104998(UnkObject* fx, u64 name) {
    return reinterpret_cast<UnkFxPart_l104998*>(fn_7101152b90(reinterpret_cast<UnkWorld*>(fx), name));
}

// The part with this name while it is shown, else null.
inline UnkFxPart_l104998* ShownPart_l104998(UnkObject* fx, u64 name) {
    UnkFxPart_l104998* part = FindPart_l104998(fx, name);
    return part && fn_710114e680(fx, part->index) ? part : nullptr;
}

// A third of the smaller half side of the owner's collision bounds, or its radius without collision.
inline f32 Reach_l104998(UnkActor* owner) {
    if (owner->field_0x2a0) {
        UnkSonarBounds_la0fbd8 bounds = fn_71008653c0(owner->field_0x2a0, 0x80, 0);
        f32 height = (bounds.max_y - bounds.min_y) * 0.5f;
        f32 width = (bounds.max_x - bounds.min_x) * 0.5f;
        return (width < height ? width : height) * 0.3f;
    }
    return owner->field_0x37c;
}

void fn_7101104998(UnkAIEffects_l104998* self) {
    UnkObject* fx = static_cast<UnkObject*>(self->owner->field_0x280);
    if (!fx)
        return;
    UnkLifeState_l104998* life = static_cast<UnkLifeState_l104998*>(self->owner->field_0x1b8);
    if (life && life->state == 2)
        fn_710110e554(reinterpret_cast<UnkStartSelf_i*>(self));

    Vector3 offset = self->pos - Position_l104998(self->owner);
    UnkFxPart_l104998* part = ShownPart_l104998(fx, 0xb99f2effa06adb03);
    if (!part)
        part = ShownPart_l104998(fx, 0x23a970176c6fce0e);
    if (part) {
        if (UnkFxMaterial_l104998* material = part->Material(0)) {
            material->SetOffset(UnkVector4D(offset.x, offset.y, offset.z, 0.0f));
            part->Material(0)->SetStrength(UnkVector4D(0.0f, 0.0f, 0.0f, self->data->strength));
        }
    }

    {
        Vector3 center = Position_l104998(self->owner);
        f32 reach = Reach_l104998(self->owner);
        if (UnkFxPart_l104998* front = ShownPart_l104998(fx, g_unk_7172a06318.data->Key()))
            front->SetPosition(Scaled_l104998(reach, self->direction) + center);
        if (UnkFxPart_l104998* front = ShownPart_l104998(fx, g_unk_7172a06320.data->Key()))
            front->SetPosition(Scaled_l104998(reach, self->direction) + center);
    }

    UnkFxPart_l104998* trail = FindPart_l104998(fx, 0x80d08776366e51ad);
    if (trail && fn_710114e674(fx, trail->index) && trail->trail->material) {
        // The offset in the owner's frame: through the inverse of the owner's rotation.
        offset = TransformPointByMatrixWithPerspectiveDivide(
            reinterpret_cast<const UnkMat4f*>(AddressOf_l104998(
                fn_7100078314(reinterpret_cast<const base::math::Matrix44*>(AddressOf_l104998(
                    CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&fn_710002614c(
                        reinterpret_cast<const base::math::Matrix44*>(&self->owner->field_0x38))))))))),
            &offset);
        trail->trail->material->SetOffset(UnkVector4D(offset.x, offset.y, offset.z, 0.0f));
        trail->trail->material->SetStrength(UnkVector4D(0.0f, 0.0f, 0.0f, self->data->strength));
    }
}
