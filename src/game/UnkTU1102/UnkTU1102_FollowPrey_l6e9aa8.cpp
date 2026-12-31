// Unit 1102 (hint CXParasiteAIComponent): moves the parasite with its prey. While it holds a target point it
// pulls the prey toward the grabbed object and, once the point is spent and the prey is near the object, keeps
// the prey's position as the next point. Then it blends its own position toward the prey's (or the attachment
// point of the prey's model) by the timer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "game/UnkXParasiteAI.h"
#include "types.h"

using base::global::CStrId;

struct UnkMatrix44Words {
    u32 m[16];

    UnkMatrix44Words() {}
    UnkMatrix44Words(const UnkMatrix44Words& other);
};

UnkMatrix44Words CopyMatrixWithoutTranslation(const UnkMatrix44Words* src);

// An actor as this source sees it: its transform, a flag, its model and the flag that marks the transform
// changed.
struct UnkXParasiteBody_l6e9aa8 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x11e];
    bool field_0x1b2;
    u8 pad_0x1b3[0x75];
    UnkEntity* field_0x228;
    u8 pad_0x230[0x10];
    char* field_0x240;  // the model that names the attachment
    u8 pad_0x248[0x168];
    bool moved;  // 0x3b0: set when the transform changed
};
static_assert(__builtin_offsetof(UnkXParasiteBody_l6e9aa8, field_0x228) == 0x228, "layout");
static_assert(__builtin_offsetof(UnkXParasiteBody_l6e9aa8, moved) == 0x3b0, "layout");


// The word at +0x146fc is a time here.
static inline f32& Timer(UnkXParasiteAI* self) { return reinterpret_cast<f32&>(self->field_0x146fc); }

static inline UnkXParasiteBody_l6e9aa8* Body(const WeakHandle* handle) {
    return reinterpret_cast<UnkXParasiteBody_l6e9aa8*>(handle->target);
}

static inline bool IsAlive(const WeakHandle* handle) { return handle && handle->target; }

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (!(v >= hi) ? v : hi);
}

static inline void SetPosition(UnkXParasiteBody_l6e9aa8* body, const base::math::Vector3& pos) {
    body->transform.SetTranslation(pos);
    body->moved = true;
}

static inline base::math::Vector3 Scaled(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

static inline base::math::Vector3 Sum(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

// From `from` toward `to` by `t` (all the way when it reaches 1).
static inline base::math::Vector3 Lerp(const base::math::Vector3& from, const base::math::Vector3& to, f32 t) {
    if (t >= 1.0f)
        return to;
    base::math::Vector3 kept = Scaled(1.0f - t, from);
    return Sum(Scaled(t, to), kept);
}

static inline bool IsNonZero(const base::math::Vector3& v) {
    return UNK_CHANGED(v.x, 0.0f) || UNK_CHANGED(v.y, 0.0f) || UNK_CHANGED(v.z, 0.0f);
}

static inline bool IsZero(const base::math::Vector3& v) {
    return v.x - 0.001f <= 0.0f && v.x + 0.001f >= 0.0f && v.y - 0.001f <= 0.0f && v.y + 0.001f >= 0.0f &&
           v.z - 0.001f <= 0.0f && v.z + 0.001f >= 0.0f;
}

static inline f32 Square(f32 v) { return v * v; }

static inline f32 DistanceSquared(const base::math::Vector3& a, const base::math::Vector3& b) {
    return Square(a.x - b.x) + Square(a.y - b.y) + Square(a.z - b.z);
}

// Starts the state in which the prey is held at `point`.
static inline void Hold(UnkXParasiteAI* self, const base::math::Vector3& point) {
    self->field_0x146e4 = 4;
    self->field_0x14714 = point.x;
    self->field_0x14718 = point.y;
    self->field_0x1471c = point.z;
    Timer(self) = 0.0f;
    self->field_0x1470c = 0.7f;
}

// The address of a temporary, for the callees that take their matrix by pointer.
template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

static inline const CStrId& AttachmentName(char* model) {
    return *reinterpret_cast<const CStrId*>(fn_710110f224(model));
}

// CLEANUP(steering): barrier: keeps two float stores apart that the compiler would pair
void fn_71006e9aa8(UnkXParasiteAI* self) {
    if (!IsAlive(self->field_0x14798))
        return;
    UnkXParasiteBody_l6e9aa8* prey = Body(self->field_0x14798);
    f32 blend = Clamp(Timer(self) / 0.2f, 0.0f, 1.0f);

    if (self->field_0x14720 && IsAlive(self->link)) {
        const base::math::Vector3& pull = reinterpret_cast<base::math::Vector3&>(self->field_0x14714);
        if (IsNonZero(pull))
            SetPosition(prey, Lerp(pull, Body(self->link)->transform.GetTranslation(), blend));
        if (IsZero(pull) && Body(self->link)->field_0x1b2) {
            const Transform& held = Body(self->field_0x14798)->transform;
            base::math::Vector3 pos(held.m[0][3], held.m[1][3], held.m[2][3]);
            if (DistanceSquared(pos, Body(self->link)->transform.GetTranslation()) <= 62500.0f)
                Hold(self, pos);
        }
    }

    UnkXParasiteBody_l6e9aa8* body = Body(self->field_0x14798);
    base::math::Vector3 pos = body->transform.GetTranslation();
    if (char* model = body->field_0x240) {
        UnkEntity* entity = body->field_0x228;
        const CStrId& name = AttachmentName(model);
        if (entity && name.data != &g_string_pool->empty) {
            base::math::Matrix44 attachment = {};
            attachment.m[15] = 1.0f;
            attachment.m[10] = 1.0f;
            attachment.m[5] = 1.0f;
            attachment.m[0] = 1.0f;
            bool found;
            {
                u64 key = AttachmentName(model).data->Key();
                found = fn_71011735e8(entity, &key, &attachment, 0);
            }
            if (found) {
                f32 x = attachment.m[3];
                f32 y = attachment.m[7];
                f32 z = attachment.m[11];
                // The attachment's offset turned by its rotation.
                base::math::Vector3 offset = TransformPointByMatrixWithPerspectiveDivide(
                    reinterpret_cast<const UnkMat4f*>(AddressOf(
                        CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&attachment)))),
                    reinterpret_cast<const base::math::Vector3*>(fn_710110f230(model)));
                pos = base::math::Vector3(x + offset.x, y + offset.y, z + offset.z);
            }
        }
    }

    UnkXParasiteBody_l6e9aa8* owner = reinterpret_cast<UnkXParasiteBody_l6e9aa8*>(self->owner);
    SetPosition(owner, Lerp(owner->transform.GetTranslation(), pos, blend));
    // Counts as one instruction when the compiler decides whether two neighbour stores may be paired; emits none.
    asm("");
    self->field_0x146f0 = 0;
    self->field_0x146f8 = 0;
}
