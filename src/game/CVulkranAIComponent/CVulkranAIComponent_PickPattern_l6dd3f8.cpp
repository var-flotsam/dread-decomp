// CVulkranAIComponent's unit: picks the attack pattern for the target's angle: the first pattern with a
// range that holds it, else the one whose range ends lie nearest (fn_71006dd3f8), and the angle in degrees
// between the owner's up axis and the target's, with its side (fn_71006dd640).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU55.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

extern "C" float acosf(float);
extern "C" float fabsf(float);
extern "C" float fminf(float, float);
extern "C" float sqrtf(float);

extern const CVector2D g_unk_71016478d0 __attribute__((visibility("hidden")));
extern const CVector2D g_unk_7101647920 __attribute__((visibility("hidden")));

struct UnkVulkranEntry_l6dd3f8 {
    f32 angle;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
};

// The entries' array, assigned out of line.
struct UnkVulkranEntries_l6dd3f8 : base::global::CRntVector<UnkVulkranEntry_l6dd3f8> {
    UnkVulkranEntries_l6dd3f8& operator=(const UnkVulkranEntries_l6dd3f8& other) asm("fn_71002cbddc");
};

struct UnkVulkranRanges_l6dd3f8 {
    f32 field_0x0;
    f32 field_0x4;
    f32 min_a;  // 0x8
    f32 max_a;  // 0xc
    f32 min_b;  // 0x10
    f32 max_b;  // 0x14
};

struct UnkVulkranPattern_l6dd3f8 {
    UnkVulkranEntries_l6dd3f8 entries;
    base::global::CStrId id;  // 0x28
    UnkVulkranRanges_l6dd3f8 ranges;  // 0x30
};
static_assert(sizeof(UnkVulkranPattern_l6dd3f8) == 0x48, "layout");

struct UnkVulkranPatterns_l6dd3f8 {
    u8 pad_0x0[0x690];
    UnkVulkranPattern_l6dd3f8* data;  // 0x690
    u32 count;  // 0x698
};

struct UnkVulkranTarget_l6dd3f8 {
    void** vtable;
    u8 pad_0x8[0x68];
    u8 field_0x70[0xc];

    Vector3 vf_0x280() {
        return reinterpret_cast<Vector3 (*)(UnkVulkranTarget_l6dd3f8*)>(vtable[0x280 / 8])(this);
    }
};

struct UnkVulkranOwner_l6dd3f8 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1a0];
    UnkVulkranTarget_l6dd3f8* target;  // 0x218
};
static_assert(__builtin_offsetof(UnkVulkranOwner_l6dd3f8, target) == 0x218, "layout");

struct UnkVulkranAI_l6dd3f8 {
    u8 pad_0x0[0x30];
    UnkVulkranOwner_l6dd3f8* owner;  // 0x30
    u8 pad_0x38[0x14690];
    UnkVulkranPatterns_l6dd3f8* patterns;  // 0x146c8

    UnkVulkranTarget_l6dd3f8* Target() const { return owner ? owner->target : nullptr; }
};
static_assert(__builtin_offsetof(UnkVulkranAI_l6dd3f8, patterns) == 0x146c8, "layout");

bool fn_71006dd640(UnkVulkranAI_l6dd3f8* self, f32* angle, bool* side);

static inline bool InRange(f32 value, f32 lo, f32 hi) {
    return value >= lo && value <= hi;
}

// Returns whether a pattern was picked (the flag's lowest bit).
bool fn_71006dd3f8(UnkVulkranAI_l6dd3f8* self, UnkVulkranPattern_l6dd3f8* out, bool* mirrored) {
    UnkVulkranTarget_l6dd3f8* target = self->Target();
    f32 angle = -1.0f;
    bool side = false;
    if (!target || !fn_71006dd640(self, &angle, &side))
        return false;
    *mirrored = !side;

    UnkVulkranPatterns_l6dd3f8* patterns = self->patterns;
    u32 found = 0;
    f32 best = 3.4028235e+38f;
    for (UnkVulkranPattern_l6dd3f8* p = patterns->data; p != patterns->data + patterns->count; ++p) {
        const UnkVulkranRanges_l6dd3f8& r = p->ranges;
        if (InRange(angle, r.min_a, r.max_a) || InRange(angle, r.min_b, r.max_b)) {
            *out = *p;
            found = true;
            break;
        }
        f32 gap = fminf(fminf(fabsf(r.min_a - angle), fabsf(r.max_a - angle)),
                        fminf(fabsf(r.min_b - angle), fabsf(r.max_b - angle)));
        if (gap < best) {
            *out = *p;
            best = gap;
            found = true;
        }
    }
    return found & 1;
}

static inline CVector3D Axis(const Matrix44& m, int i) {
    CVector3D v;
    v.x = m.m[i];
    v.y = m.m[4 + i];
    v.z = m.m[8 + i];
    return v;
}

static inline bool NearlyEqual(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

static inline f32 Dot(const CVector2D& a, const CVector2D& b) {
    return a.x * b.x + a.y * b.y;
}

bool fn_71006dd640(UnkVulkranAI_l6dd3f8* self, f32* angle, bool* side) {
    UnkVulkranTarget_l6dd3f8* target = self->Target();
    if (!target)
        return false;

    CVector2D up;
    {
        CVector3D axis = Axis(fn_710002614c(&self->owner->transform), 2);
        fn_710007b430(&up, &axis);
    }
    if (self->owner) {
        UnkVulkranTarget_l6dd3f8* current = self->owner->target;
        if (current && NearlyEqual(up.x, 0.0f) && NearlyEqual(up.y, 0.0f))
            fn_710007b444(&up, reinterpret_cast<const UnkVec3*>(current->field_0x70));
    }

    CVector2D pose;
    {
        Vector3 position = target->vf_0x280();
        fn_710007b430(&pose, reinterpret_cast<const CVector3D*>(&position));
    }

    const CVector2D right = {1.0f, 0.0f};
    const CVector2D left = {-1.0f, 0.0f};
    const CVector2D upward = {0.0f, 1.0f};

    f32 pose_y = Dot(pose, upward);
    f32 up_right = Dot(up, right);

    // The target's direction picks the component of up that decides; its vertical part outranks the
    // horizontal one.
    bool positive;
    if (pose_y > 0.001f) {
        positive = up_right > 0.001f;
    } else if (pose_y < -0.001f) {
        positive = up_right < -0.001f;
    } else {
        f32 pose_x = Dot(pose, right);
        f32 up_y = Dot(up, upward);
        bool above = up_y > 0.001f;
        bool below = up_y < -0.001f;
        positive = pose_x > 0.001f ? below : above;
    }

    *side = positive;
    f32 up_left = Dot(up, left);
    f32 along = positive ? up_right : up_left;
    f32 result = acosf(along / sqrtf(up.x * up.x + up.y * up.y));

    const CVector2D& facing = *side ? g_unk_71016478d0 : g_unk_7101647920;
    if (Dot(pose, facing) > 0.001f)
        result = -result;
    *angle = result * 57.29578f;
    return true;
}
