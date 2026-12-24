// CShockWavePoolComponent's unit (tools/tu_map.py unit 1506): the shock wave's per-frame update. While the wave
// grows, its two ends move apart from the centre along its line, each stopping at its limit, and the outline and
// the model's shape and colour follow them; once it is full-grown (or has hit), the model fades out and the owner
// goes. The owner also follows a node of the source's model or drifts along x between two limits, and an effect is
// spawned at each step of the way the wave has come.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CComponent.h"
#include "game/CFXComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU108.h"
#include "game/UnkTU127.h"
#include "game/UnkTU341.h"
#include "game/UnkTU54.h"
#include "game/UnkTU55.h"
#include "game/UnkTileOutline.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::CVector4D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkWaveParamTarget_l9f6d40 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

// The material's vector parameters, each with the place it is copied to when there is one.
struct UnkWaveMaterial_l9f6d40 {
    u8 pad_0x0[0x14c];
    CVector4D first[10];                        // 0x14c
    UnkWaveParamTarget_l9f6d40* first_out[10];  // 0x1f0
    CVector4D second[10];                       // 0x240
    UnkWaveParamTarget_l9f6d40* second_out[10];  // 0x2e0

    void GetSecond(u32 index, CVector4D& out) const {
        out.x = second[index].x;
        out.y = second[index].y;
        out.z = second[index].z;
        out.w = second[index].w;
    }
    void SetFirst(u32 index, const CVector4D& value) {
        fn_710007b518(&first[index], &value);
        if (first_out[index])
            *first_out[index]->value = value;
    }
    void SetSecond(u32 index, const CVector4D& value) {
        fn_710007b518(&second[index], &value);
        if (second_out[index])
            *second_out[index]->value = value;
    }
};
static_assert(__builtin_offsetof(UnkWaveMaterial_l9f6d40, first_out) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkWaveMaterial_l9f6d40, second_out) == 0x2e0, "layout");

struct UnkWaveMaterialList_l9f6d40 {
    u8 pad_0x0[0x48];
    UnkWaveMaterial_l9f6d40** items;  // 0x48
};

struct UnkWaveMaterialSet_l9f6d40 {
    u8 pad_0x0[0x78];
    UnkWaveMaterialList_l9f6d40* list;  // 0x78
};

struct UnkWaveModel_l9f6d40 {
    u8 pad_0x0[0x8];
    u8 item[0x130];                         // 0x8: an UnkItemBase_71011a91c4
    UnkWaveMaterialSet_l9f6d40* materials;  // 0x138

    UnkWaveMaterial_l9f6d40* Material(u32 index) const { return materials->list->items[index]; }
};

struct UnkWaveOwner_l9f6d40 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkEntity* shape;  // 0x228
    u8 pad_0x230[0x280 - 0x230];
    char* fx;  // 0x280
    u8 pad_0x288[0x3b0 - 0x288];
    bool moved;  // 0x3b0
    u8 pad_0x3b1[0x3c0 - 0x3b1];
    bool turned;  // 0x3c0

    void SetPosition(const Vector3& position) {
        transform.SetTranslation(position);
        moved = true;
    }
    f32 GetX() const { return transform.m[0][3]; }
    // Moves `offset` along x from `from`; the new x.
    f32 MoveX(f32 from, f32 offset) {
        moved = true;
        return transform.m[0][3] = from + offset;
    }
    void SetAngle(const Vector3& angle) {
        transform.SetAngle(angle);
        turned = true;
    }
};
static_assert(__builtin_offsetof(UnkWaveOwner_l9f6d40, turned) == 0x3c0, "layout");

struct UnkWaveHandle_l9f6d40 {
    u8 pad_0x0[0x10];
    UnkWaveOwner_l9f6d40* target;  // 0x10
};

struct UnkWaveEffect_l9f6d40 {
    void** vtable;

    void SetRotation(const Vector3* rotation) {
        reinterpret_cast<void (*)(UnkWaveEffect_l9f6d40*, const Vector3*)>(vtable[0x18 / 8])(this, rotation);
    }
    void SetScale(const Vector3* scale) {
        reinterpret_cast<void (*)(UnkWaveEffect_l9f6d40*, const Vector3*)>(vtable[0x20 / 8])(this, scale);
    }
    void vf_0x40(bool flag) {
        reinterpret_cast<void (*)(UnkWaveEffect_l9f6d40*, bool)>(vtable[0x40 / 8])(this, flag);
    }
};

// A point of the plane, or the place of a 3D point in it.
struct UnkWavePoint_l9f6d40 : CVector2D {
    UnkWavePoint_l9f6d40(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    explicit UnkWavePoint_l9f6d40(const CVector3D& v) { fn_710007b430(this, &v); }
};

inline UnkWavePoint_l9f6d40 Sub_l9f6d40(const CVector2D& a, const CVector2D& b) {
    return UnkWavePoint_l9f6d40(a.x - b.x, a.y - b.y);
}

inline UnkWavePoint_l9f6d40 Add_l9f6d40(const CVector2D& a, const CVector2D& b) {
    return UnkWavePoint_l9f6d40(a.x + b.x, a.y + b.y);
}

inline UnkWavePoint_l9f6d40 Scale_l9f6d40(const CVector2D& v, f32 s) {
    return UnkWavePoint_l9f6d40(v.x * s, v.y * s);
}

inline f32 LengthSq_l9f6d40(const CVector2D& v) {
    return v.x * v.x + v.y * v.y;
}

inline f32 Length_l9f6d40(const CVector2D& v) {
    return sqrtf(LengthSq_l9f6d40(v));
}

// The 3D point's place in the plane, as seen from the centre.
inline f32 LimitDistanceSq_l9f6d40(const CVector2D& center, const CVector3D& limit) {
    const UnkWavePoint_l9f6d40 p(limit);
    return LengthSq_l9f6d40(Sub_l9f6d40(center, p));
}

inline f32 LimitDistance_l9f6d40(const CVector2D& center, const CVector3D& limit) {
    const UnkWavePoint_l9f6d40 p(limit);
    return Length_l9f6d40(Sub_l9f6d40(center, p));
}

inline f32 DistanceToLimit_l9f6d40(const CVector2D& center, const CVector3D& limit) {
    const UnkWavePoint_l9f6d40 p(limit);
    return Length_l9f6d40(Sub_l9f6d40(p, center));
}

struct UnkWaveSegment_l9f6d40 {
    CVector2D start;
    CVector2D end;

    // From the start to the end, of length 1 (zero when the two are the same point).
    UnkWavePoint_l9f6d40 Direction() const {
        UnkWavePoint_l9f6d40 d = Sub_l9f6d40(end, start);
        const f32 length = Length_l9f6d40(d);
        if (length != 0.0f) {
            const f32 inverse = 1.0f / length;
            d.x *= inverse;
            d.y *= inverse;
        }
        return d;
    }
};

inline UnkWavePoint_l9f6d40 Normalized_l9f6d40(UnkWavePoint_l9f6d40 v) {
    const f32 length = Length_l9f6d40(v);
    if (length != 0.0f) {
        v.x /= length;
        v.y /= length;
    }
    return v;
}

struct UnkShockWavePool_l9f6d40 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkWaveOwner_l9f6d40* owner;  // 0x30
    u8 pad_0x38[0x15c - 0x38];
    f32 max_size;  // 0x15c
    u8 pad_0x160[0x16c - 0x160];
    f32 fade_left;      // 0x16c
    f32 fade_time;      // 0x170
    bool stops_on_hit;  // 0x174
    u8 pad_0x175[3];
    CStrId node;             // 0x178: the node of the source's model to follow
    bool follows_position;  // 0x180
    bool follows_rotation;  // 0x181
    u8 pad_0x182[0x1c8 - 0x182];
    UnkWaveHandle_l9f6d40* source;  // 0x1c8
    u8 pad_0x1d0[0x208 - 0x1d0];
    f32 drift;           // 0x208
    f32 drift_speed;     // 0x20c
    f32 max_x;           // 0x210
    f32 min_x;           // 0x214
    CFilePathStrId effect;  // 0x218
    f32 effect_step;     // 0x220
    Vector3 effect_rotation;  // 0x224
    Vector3 effect_scale;     // 0x230
    u8 pad_0x23c[0x250 - 0x23c];
    UnkWaveSegment_l9f6d40 line;  // 0x250
    u8 pad_0x260[0x298 - 0x260];
    f32 time;   // 0x298
    f32 size;   // 0x29c
    f32 speed;  // 0x2a0
    u8 pad_0x2a4[2];
    bool hit;  // 0x2a6
    UnkTileOutline outline;  // 0x2a8
    CVector2D center;       // 0x2f0
    CVector3D left_limit;   // 0x2f8
    CVector3D right_limit;  // 0x304
    bool has_left_limit;    // 0x310
    bool has_right_limit;   // 0x311
    s32 effect_count;             // 0x314
    UnkWaveModel_l9f6d40* model;  // 0x318
    f32 timer;                    // 0x320

    Vector3 GetDirection() {
        return reinterpret_cast<Vector3 (*)(UnkShockWavePool_l9f6d40*)>(vtable[0x170 / 8])(this);
    }

    // Hides the model and takes it out of the renderer.
    void RemoveModel() {
        if (!model)
            return;
        fn_71001436a0(reinterpret_cast<UnkModel*>(model), 0);
        fn_710014364c(reinterpret_cast<UnkModel*>(model), 0);
        fn_71002199d8(g_unk_7101d47300, model ? reinterpret_cast<UnkItemBase_71011a91c4*>(model->item) : nullptr, 0);
        model = nullptr;
    }
};
static_assert(__builtin_offsetof(UnkShockWavePool_l9f6d40, outline) == 0x2a8, "layout");
static_assert(__builtin_offsetof(UnkShockWavePool_l9f6d40, center) == 0x2f0, "layout");
static_assert(__builtin_offsetof(UnkShockWavePool_l9f6d40, timer) == 0x320, "layout");

static inline void RemovePoint_l9f6d40(UnkTileOutline& outline, u32 index) {
    if (index < outline.points.count) {
        for (u32 i = index; i < outline.points.count - 1; ++i)
            outline.points.data[i] = outline.points.data[i + 1];
        --outline.points.count;
    }
    outline.field_0x2d = true;
}

static inline void AddPoint_l9f6d40(UnkTileOutline& outline, const CVector2D& p) {
    UnkTilePoint point = {p.x, p.y, 0.0f};
    fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

// Whether an end at squared distance `end` from the centre has come to a limit at squared distance `limit`.
static inline bool Reaches_l9f6d40(f32 end, f32 limit) {
    return end > limit || (end + 1.0f >= limit && end - 1.0f <= limit);
}

// The model fades out over its time, then it and the owner go.
static inline void Fade_l9f6d40(UnkShockWavePool_l9f6d40* self, f32 dt, CVector4D& color) {
    if (!(self->fade_left >= 0.0f))
        return;
    self->model->Material(0)->GetSecond(3, color);
    color.w = self->fade_left / self->fade_time;
    self->model->Material(0)->SetSecond(3, color);
    self->model->Material(0)->SetFirst(3, color);
    self->fade_left -= dt;
    if (self->fade_left <= 0.0f) {
        self->RemoveModel();
        self->fade_left = 0.0f;
        fn_7100232c68(self->owner);
    }
}

static inline void Grow_l9f6d40(UnkShockWavePool_l9f6d40* self, CVector4D& shape) {
    const f32 size = self->time * self->speed;
    self->size = size < self->max_size ? size : self->max_size;
    const UnkWavePoint_l9f6d40 direction = Normalized_l9f6d40(self->line.Direction());
    const UnkWavePoint_l9f6d40 offset = Scale_l9f6d40(direction, self->size * 0.5f);
    UnkWavePoint_l9f6d40 left = Sub_l9f6d40(self->center, offset);
    UnkWavePoint_l9f6d40 right = Add_l9f6d40(self->center, offset);
    f32 left_scale = self->size / self->max_size;
    f32 right_scale = left_scale;
    if (self->has_right_limit) {
        const f32 end = LengthSq_l9f6d40(Sub_l9f6d40(self->center, right));
        if (Reaches_l9f6d40(end, LimitDistanceSq_l9f6d40(self->center, self->right_limit))) {
            right_scale = DistanceToLimit_l9f6d40(self->center, self->right_limit) /
                          (self->max_size * 0.5f);
            fn_710007b444(&right, reinterpret_cast<const UnkVec3*>(&self->right_limit));
        }
    }
    if (self->has_left_limit) {
        const f32 end = LengthSq_l9f6d40(Sub_l9f6d40(self->center, left));
        if (Reaches_l9f6d40(end, LimitDistanceSq_l9f6d40(self->center, self->left_limit))) {
            left_scale = LimitDistance_l9f6d40(self->center, self->left_limit) /
                         (self->max_size * 0.5f);
            fn_710007b444(&left, reinterpret_cast<const UnkVec3*>(&self->left_limit));
        }
    }

    RemovePoint_l9f6d40(self->outline, 1);
    RemovePoint_l9f6d40(self->outline, 0);
    AddPoint_l9f6d40(self->outline, left);
    AddPoint_l9f6d40(self->outline, right);

    if (!self->model)
        return;
    self->model->Material(0)->GetSecond(0, shape);
    shape.x = Length_l9f6d40(Sub_l9f6d40(right, self->center));
    shape.y = -Length_l9f6d40(Sub_l9f6d40(left, self->center));
    shape.z = right_scale;
    shape.w = left_scale;
    CVector4D color;
    self->model->Material(0)->GetSecond(3, color);
    color.w = 1.0f;
    self->model->Material(0)->SetFirst(0, shape);
    self->model->Material(0)->SetSecond(0, shape);
    self->model->Material(0)->SetSecond(3, color);
    self->model->Material(0)->SetFirst(3, color);
}

static inline void UpdateModel_l9f6d40(UnkShockWavePool_l9f6d40* self, f32 dt) {
    CVector4D param;
    if (self->size < self->max_size && !(self->hit && self->stops_on_hit))
        Grow_l9f6d40(self, param);
    else
        Fade_l9f6d40(self, dt, param);
}

// Puts the owner at the node of the source's model.
static inline void FollowNode_l9f6d40(UnkShockWavePool_l9f6d40* self) {
    if (self->node.data == &g_string_pool->empty || !(self->follows_position || self->follows_rotation))
        return;
    UnkWaveOwner_l9f6d40* source = self->source ? self->source->target : nullptr;
    if (!source || !source->shape)
        return;
    Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    {
        u64 key = self->node.data->Key();
        fn_71011735e8(source->shape, &key, &m, 0);
    }
    if (self->follows_position) {
        const Vector3 position(m.m[3], m.m[7], m.m[11]);
        self->owner->SetPosition(position);
    }
    if (self->follows_rotation) {
        const Vector3 angle = fn_7100076acc(reinterpret_cast<const Transform*>(&m));
        self->owner->SetAngle(angle);
    }
}

// Puts the effect at `place`, turned by `rotation`.
static inline void PlaceEffect_l9f6d40(char* fx, char* effect, Vector3 rotation, Vector3 place) {
    fn_710115217c(fx, effect, 0, 0, &g_empty_str_id, reinterpret_cast<const CVector3D&>(place),
                  reinterpret_cast<const CVector3D&>(rotation), nullptr);
}

// Where the source's effects are played, or null when there is no effect to spawn.
static inline char* EffectSource_l9f6d40(const UnkShockWavePool_l9f6d40* self) {
    if (self->effect.data == &g_file_path_pool->empty)
        return nullptr;
    UnkWaveOwner_l9f6d40* source = self->source ? self->source->target : nullptr;
    return source ? source->fx : nullptr;
}

void fn_71009f6d40(UnkShockWavePool_l9f6d40* self, f32 dt) {
    fn_71010c4234(reinterpret_cast<char*>(self));
    self->time += dt;
    UpdateModel_l9f6d40(self, dt);
    FollowNode_l9f6d40(self);
    const f32 drift = self->drift;
    if (drift > 0.0f && self->size >= self->max_size) {
        const f32 step = self->drift_speed * dt;
        const f32 x = self->owner->MoveX(self->owner->GetX(), drift * step);
        if (x < self->min_x || x > self->max_x) {
            self->RemoveModel();
            fn_7100232c68(self->owner);
        }
    }
    char* fx = EffectSource_l9f6d40(self);
    if (fx) {
        Vector3 direction = self->GetDirection();
        s32 index = 0;
        for (f32 distance = 0.0f; distance <= self->size; distance += self->effect_step, ++index) {
            if (index < self->effect_count)
                continue;
            const Vector3 position = self->owner->transform.GetTranslation();
            const Vector3 offset(distance * direction.x, distance * direction.y, distance * direction.z);
            char* effect = fn_71011520a8(fx, 0, reinterpret_cast<char*>(&self->effect), 1);
            if (!effect)
                continue;
            PlaceEffect_l9f6d40(fx, effect, Vector3(0.0f, 0.0f, 0.0f),
                                Vector3(position.x + offset.x, position.y + offset.y, position.z + offset.z));
            fn_710115596c(reinterpret_cast<UnkRinkaControl_ruc*>(fx), effect);
            auto* spawned = reinterpret_cast<UnkWaveEffect_l9f6d40*>(effect);
            spawned->SetRotation(&self->effect_rotation);
            spawned->SetScale(&self->effect_scale);
            spawned->vf_0x40(true);
            self->effect_count = index + 1;
        }
    }
    if (self->timer > 0.0f) {
        self->timer -= dt;
        if (self->timer < 0.0f)
            self->timer = 0.0f;
    }
}
