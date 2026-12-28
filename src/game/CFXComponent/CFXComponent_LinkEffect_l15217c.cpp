// CFXComponent's unit (tools/tu_map.py unit 2712): puts an effect where a link type says: placed once (the entity,
// its model, one of the model's nodes, the last hit, the AI's or the movement's choice, the camera) or attached.
// Returns whether it could.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "reflected/CCameraComponent.h"
#include "reflected/ELinkType.h"
#include "types.h"

#include <string.h>

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

extern CStrId g_unk_7172a098c0 __attribute__((visibility("hidden")));  // the name that stands for the player

// What an effect can be attached to.
struct UnkFxAnchor_l15217c {
    u8 pad_0x0[0x20];
    UnkXformNode node;  // 0x20
    u8 pad_0x130[0x8];
    char* parts;  // 0x138: finds the model's nodes by name
};
static_assert(__builtin_offsetof(UnkFxAnchor_l15217c, parts) == 0x138, "placeholder layout");

struct UnkFx_l15217c {
    void** vtable;

    void SetPosition(const Vector3& v) { reinterpret_cast<void (*)(UnkFx_l15217c*, const Vector3&)>(vtable[0x10 / 8])(this, v); }
    void SetRotation(const Vector3& v) { reinterpret_cast<void (*)(UnkFx_l15217c*, const Vector3&)>(vtable[0x18 / 8])(this, v); }
    void SetScale(const Vector3& v) { reinterpret_cast<void (*)(UnkFx_l15217c*, const Vector3&)>(vtable[0x20 / 8])(this, v); }
    void vf_0x120(u32 value) { reinterpret_cast<void (*)(UnkFx_l15217c*, u32)>(vtable[0x120 / 8])(this, value); }
    // Attaches the effect to `anchor`, at `matrix` from it; `part` is one of its nodes (-1: none).
    void Attach(void* anchor, const Matrix44& matrix, bool position_only, u32 part) {
        reinterpret_cast<void (*)(UnkFx_l15217c*, void*, const Matrix44&, bool, u32)>(vtable[0x168 / 8])(
            this, anchor, matrix, position_only, part);
    }
};

struct UnkFxMovement_l15217c {
    void** vtable;

    bool PlaceEffect(UnkFx_l15217c* effect, const Vector3& offset, const Vector3& rotation) {
        return reinterpret_cast<bool (*)(UnkFxMovement_l15217c*, UnkFx_l15217c*, const Vector3&, const Vector3&)>(
            vtable[0x168 / 8])(this, effect, offset, rotation);
    }
};

struct UnkFxAI_l15217c {
    void** vtable;

    void GetEffectPlace(Vector3* position, Vector3* rotation, Vector3* scale) {
        reinterpret_cast<void (*)(UnkFxAI_l15217c*, Vector3*, Vector3*, Vector3*)>(vtable[0x530 / 8])(
            this, position, rotation, scale);
    }
};

struct UnkFxDamage_l15217c {
    u8 pad_0x0[0x54];
    CVector3D last_hit;  // 0x54
};

struct UnkFxActorHead_l15217c {
    u8 pad_0x0[0x10];
};

struct UnkFxActorAnchor_l15217c {
    u8 pad_0x0[0x28];
    Transform transform;  // 0x38 of the actor
    u8 pad_0x84[0x1e0 - 0x84];
    UnkFxMovement_l15217c* movement;  // 0x1f0
    u8 pad_0x1e8[0x230 - 0x1e8];
    UnkFxAI_l15217c* ai;  // 0x240
    u8 pad_0x238[0x248 - 0x238];
    UnkFxDamage_l15217c* damage;  // 0x258
};

// The effects are attached to the actor's second base.
struct UnkFxActor_l15217c : UnkFxActorHead_l15217c, UnkFxActorAnchor_l15217c {};
static_assert(__builtin_offsetof(UnkFxActor_l15217c, movement) == 0x1f0, "placeholder layout");
static_assert(__builtin_offsetof(UnkFxActor_l15217c, damage) == 0x258, "placeholder layout");

struct UnkFxModel_l15217c {
    u8 pad_0x0[0x50];
    UnkFxAnchor_l15217c* anchor;  // 0x50
};

struct UnkFxComponent_l15217c {
    u8 pad_0x0[0x30];
    UnkFxActor_l15217c* owner;  // 0x30
};

static inline UnkFxAnchor_l15217c* ModelAnchor(UnkFxActor_l15217c* actor) {
    auto* model = reinterpret_cast<UnkFxModel_l15217c*>(fn_7100233684(reinterpret_cast<UnkStruct_7100233684*>(actor)));
    return model ? model->anchor : nullptr;
}

static inline UnkFxAnchor_l15217c* CameraAnchor() {
    return static_cast<UnkFxAnchor_l15217c*>(fn_7100decab0(g_unk_7101d47310)->field_0x248->camera);
}

static inline bool HasCamera() { return fn_7100decab0(g_unk_7101d47310) && CameraAnchor(); }

static inline u64 NameKey(const char* name) { return StringCrc64(name, strlen(name)); }

static inline u32 FindPart(UnkFxAnchor_l15217c* anchor, const char* name) {
    u64 key = NameKey(name);
    return fn_71001c14fc(anchor->parts, &key);
}

static inline bool GetPartMatrix(UnkFxAnchor_l15217c* anchor, const char* name, Matrix44* out) {
    u64 key = NameKey(name);
    return fn_71001c1694(anchor->parts, &key, out->m);
}

static inline void SetIdentity(Matrix44* m) {
    for (u32 i = 0; i < 16; ++i)
        m->m[i] = 0.0f;
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

static inline void SetTranslation(Matrix44* m, const Vector3& v) {
    Vector3 t = v;
    m->m[3] = t.x;
    m->m[7] = t.y;
    m->m[11] = t.z;
}

static inline Vector3 GetTranslation(const Matrix44& m) { return Vector3(m.m[3], m.m[7], m.m[11]); }

// The matrix of `offset` and `rotation` from a parent.
static inline Matrix44 LocalMatrix(const Vector3& offset, const Vector3& rotation) {
    Matrix44 matrix = fn_7100078fc8(rotation);
    SetTranslation(&matrix, offset);
    return matrix;
}

// Puts the effect where `matrix` is.
static inline void PlaceAt(UnkFx_l15217c* effect, const Matrix44& matrix) {
    effect->SetPosition(GetTranslation(matrix));
    effect->SetRotation(fn_7100076acc(reinterpret_cast<const Transform*>(&matrix)));
    effect->vf_0x120(0);
}

static inline const Vector3& AsVector3(const CVector3D& v) { return reinterpret_cast<const Vector3&>(v); }
static inline const CVector3D& AsCVector3D(const Vector3& v) { return reinterpret_cast<const CVector3D&>(v); }

// Puts the effect at `offset` and `rotation` from the place the AI gives.
static inline void PlaceByAI(UnkFx_l15217c* effect, UnkFxAI_l15217c* ai, const CVector3D& offset,
                             const CVector3D& rotation) {
    Vector3 ai_position(0.0f, 0.0f, 0.0f);
    Vector3 ai_rotation(0.0f, 0.0f, 0.0f);
    Vector3 ai_scale(0.0f, 0.0f, 0.0f);
    ai->GetEffectPlace(&ai_position, &ai_rotation, &ai_scale);
    effect->SetPosition(AsVector3(AsCVector3D(ai_position) + offset));
    effect->SetRotation(AsVector3(AsCVector3D(ai_rotation) + rotation));
    effect->SetScale(ai_scale);
}

// The object the manager holds under `name`, looked up with the flags `flags_value`.
static inline void* FindObject(UnkGameManager* manager, const CStrId& name, u32 flags_value) {
    u64 key;
    alignas(8) u32 flags;
    u32 value = flags_value;  // read before the key, stored after it
    key = name.data->Key();
    flags = value;
    return fn_7100deba8c(manager, &key, &flags);
}

bool fn_710115217c(void* object, void* fx, u32 value, u32 link_type, const CStrId* name, const CVector3D& offset_v,
                   const CVector3D& rotation_v, void* node_name) {
    UnkFxComponent_l15217c* self = static_cast<UnkFxComponent_l15217c*>(object);
    UnkFx_l15217c* effect = static_cast<UnkFx_l15217c*>(fx);
    const Vector3& offset = AsVector3(offset_v);
    const Vector3& rotation = AsVector3(rotation_v);
    const char* part = static_cast<const char*>(node_name);

    UnkFxActor_l15217c* actor;
    if (name->data == &g_string_pool->empty) {
        actor = self->owner;
    } else if (name->data == g_unk_7172a098c0.data) {
        actor = reinterpret_cast<UnkFxActor_l15217c*>(fn_7100dec788(g_unk_7101d47310));
    } else {
        actor = static_cast<UnkFxActor_l15217c*>(FindObject(g_unk_7101d47310, *name, g_unk_71727bebb8));
    }

    switch (static_cast<ELinkType>(link_type)) {
    case ELinkType::FXLINK_POSITION_FIXED:
        effect->vf_0x120(value);
        effect->SetPosition(offset);
        effect->SetRotation(rotation);
        effect->vf_0x120(0);
        return true;
    case ELinkType::FXLINK_POSITION_ENTITY: {
        if (!actor)
            return false;
        effect->vf_0x120(value);
        Matrix44 matrix;
        CopyMatrix(&matrix, actor->transform.GetMatrix());
        Matrix44 local = LocalMatrix(offset, rotation);
        CopyMatrix(&matrix, fn_71000127c8(matrix, local));
        PlaceAt(effect, matrix);
        return true;
    }
    case ELinkType::FXLINK_POSITION_MODEL: {
        if (!actor)
            return false;
        UnkFxAnchor_l15217c* anchor = ModelAnchor(actor);
        if (!anchor)
            return false;
        effect->vf_0x120(value);
        Matrix44 matrix = fn_7100078fc8(anchor->node.GetAngle());
        SetTranslation(&matrix, anchor->node.Xform()->GetTranslation());
        Matrix44 local = LocalMatrix(offset, rotation);
        CopyMatrix(&matrix, fn_71000127c8(matrix, local));
        PlaceAt(effect, matrix);
        return true;
    }
    case ELinkType::FXLINK_POSITION_MODEL_NODE: {
        if (!part || !actor)
            return false;
        UnkFxAnchor_l15217c* anchor = ModelAnchor(actor);
        if (!anchor)
            return false;
        Matrix44 matrix;
        SetIdentity(&matrix);
        if (!GetPartMatrix(anchor, part, &matrix))
            return false;
        effect->vf_0x120(value);
        Matrix44 local = LocalMatrix(offset, rotation);
        CopyMatrix(&matrix, fn_71000127c8(matrix, local));
        PlaceAt(effect, matrix);
        return true;
    }
    case ELinkType::FXLINK_ATTACH_ENTITY:
    case ELinkType::FXLINK_ATTACH_POSITION_ENTITY: {
        if (!self->owner)
            return false;
        bool position_only = static_cast<ELinkType>(link_type) == ELinkType::FXLINK_ATTACH_POSITION_ENTITY;
        Matrix44 matrix = fn_71000793c0(offset, rotation);
        effect->Attach(static_cast<UnkFxActorAnchor_l15217c*>(self->owner), matrix, position_only, -1);
        return true;
    }
    case ELinkType::FXLINK_ATTACH_MODEL: {
        if (!actor)
            return false;
        UnkFxAnchor_l15217c* anchor = ModelAnchor(actor);
        if (!anchor)
            return false;
        Matrix44 matrix = fn_71000793c0(offset, rotation);
        effect->Attach(anchor, matrix, false, -1);
        return true;
    }
    case ELinkType::FXLINK_ATTACH_MODEL_NODE: {
        if (!part || !actor)
            return false;
        UnkFxAnchor_l15217c* anchor = ModelAnchor(actor);
        if (!anchor)
            return false;
        u64 key = NameKey(part);
        u32 index = fn_71001c14fc(anchor->parts, &key);
        Matrix44 matrix = fn_71000793c0(offset, rotation);
        effect->Attach(anchor, matrix, false, index);
        return true;
    }
    case ELinkType::FXLINK_ATTACH_POSITION_MODEL_NODE:
    case ELinkType::FXLINK_ATTACH_POSITION_MODEL_NODE_LOCAL: {
        if (!part || !actor)
            return false;
        UnkFxAnchor_l15217c* anchor = ModelAnchor(actor);
        if (!anchor)
            return false;
        u64 key = NameKey(part);
        u32 index = fn_71001c14fc(anchor->parts, &key);
        Matrix44 matrix = fn_71000793c0(offset, rotation);
        effect->Attach(anchor, matrix, true, index);
        return true;
    }
    case ELinkType::FXLINK_POSITION_LAST_DAMAGE_DONE_HIT: {
        if (!self->owner || !self->owner->damage)
            return false;
        CVector3D hit = self->owner->damage->last_hit;
        effect->vf_0x120(value);
        effect->SetPosition(AsVector3(hit + offset_v));
        effect->SetRotation(rotation);
        effect->vf_0x120(0);
        return true;
    }
    case ELinkType::FXLINK_POSITION_AI_CUSTOM: {
        if (!self->owner || !self->owner->ai)
            return false;
        PlaceByAI(effect, self->owner->ai, offset_v, rotation_v);
        return true;
    }
    case ELinkType::FXLINK_MOVEMENT_CUSTOM:
        if (self->owner && self->owner->movement && self->owner->movement->PlaceEffect(effect, offset, rotation))
            return true;
        {
        effect->vf_0x120(value);
        Matrix44 matrix;
        CopyMatrix(&matrix, actor->transform.GetMatrix());
        Matrix44 local = LocalMatrix(offset, rotation);
        CopyMatrix(&matrix, fn_71000127c8(matrix, local));
        PlaceAt(effect, matrix);
        return true;
        }
    case ELinkType::FXLINK_POSITION_CAMERA: {
        if (!HasCamera())
            return false;
        UnkFxAnchor_l15217c* anchor = CameraAnchor();
        if (!anchor)
            return false;
        effect->vf_0x120(value);
        Matrix44 matrix;
        CopyMatrix(&matrix, g_unk_7101a1a680);
        SetTranslation(&matrix, fn_7100206154(&anchor->node));
        Matrix44 local = LocalMatrix(offset, rotation);
        CopyMatrix(&matrix, fn_71000127c8(matrix, local));
        PlaceAt(effect, matrix);
        return true;
    }
    case ELinkType::FXLINK_ATTACH_CAMERA:
    case ELinkType::FXLINK_ATTACH_POSITION_CAMERA: {
        if (!HasCamera())
            return false;
        UnkFxAnchor_l15217c* anchor = CameraAnchor();
        if (!anchor)
            return false;
        bool position_only = static_cast<ELinkType>(link_type) == ELinkType::FXLINK_ATTACH_POSITION_CAMERA;
        Matrix44 matrix = fn_71000793c0(offset, rotation);
        effect->Attach(anchor, matrix, position_only, -1);
        return true;
    }
    default:
        return false;
    }
}
