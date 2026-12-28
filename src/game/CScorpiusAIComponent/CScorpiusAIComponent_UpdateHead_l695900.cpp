// CScorpiusAIComponent unit: updates how far the head is raised. While one of the head timelines plays, its curve
// resource gives the blend (first curve) and the turn of the head node about z (second curve); on the update after
// it ends the blend goes to its phase's own value and the head keeps the timeline's last angle; otherwise the
// head's angle is only noted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/curves/CurveFile.h"
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CScorpiusAIComponentLayout.h"
#include "game/PropertyBag.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkScorpiusAI_l696570;
struct UnkScorpius_l696984;
struct UnkTimelineOwner;
struct UnkTimelineResourceEntry;
struct UnkWord_b0174;

bool fn_7100696570(UnkScorpiusAI_l696570* self);
s32 fn_71006966d0(CScorpiusAIComponent* self, u8* history_bytes);
void fn_71006920f8(CScorpiusAIComponent* component, s32 phase, s32* current, u8* history_bytes, bool notify);
UnkTimelineResourceEntry* fn_7100696984(UnkScorpius_l696984* self, u64* out);
f32 fn_7100a2d4d8(UnkTimelineOwner* self, const u64* key);
u32 fn_7100a2d54c(UnkTimelineOwner* self, const u64* key);
f32 fn_7100027910(void* entry, f32 value);
u32 fn_710117356c(char* p0, char* p1, char* p2);
void fn_71000cf1fc(base::global::CRntVector<UnkWord_b0174>* self, const base::global::CRntVector<UnkWord_b0174>* other);

extern const u64 g_unk_710164a558;  // the head node's id
extern const base::global::CStrId g_unk_71727041e8 __attribute__((visibility("hidden")));

// A growable array of words, copied out of line.
struct UnkWords_l695900 {
    void* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    UnkWords_l695900(const UnkWords_l695900& other) {
        fn_71000cf1fc(reinterpret_cast<base::global::CRntVector<UnkWord_b0174>*>(this),
                      reinterpret_cast<const base::global::CRntVector<UnkWord_b0174>*>(&other));
    }
    ~UnkWords_l695900() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};
static_assert(sizeof(UnkWords_l695900) == 0x28, "layout");

// A counted reference to the curve resource.
struct UnkCurveRef_l695900 {
    base::core::CAsset* ptr;

    UnkCurveRef_l695900(const UnkCurveRef_l695900& other) : ptr(nullptr) {
        base::core::CAsset* asset = other.ptr;
        if (asset) {
            ++asset->ref_count;
            Release();
            ptr = asset;
        }
    }
    ~UnkCurveRef_l695900() { Release(); }

    void Release() {
        base::core::CAsset* asset = ptr;
        if (asset && --asset->ref_count == 0)
            fn_710001737c(asset);
    }
};

// A timeline's curve record: a word, two arrays and the curve resource.
struct UnkCurveRecord_l695900 {
    u64 field_0x0;
    UnkWords_l695900 field_0x8;
    UnkWords_l695900 field_0x30;
    UnkCurveRef_l695900 curve;  // 0x58
};
static_assert(sizeof(UnkCurveRecord_l695900) == 0x60, "layout");

struct UnkTimelineResourceEntry {
    u8 pad_0x0[0x198];
    const UnkCurveRecord_l695900* records;  // 0x198
    u32 record_count;                       // 0x1a0
};

// base::curves::CCurveResource, as far as it is read here.
struct UnkCurveResource_l695900 {
    u8 pad_0x0[0x60];
    base::curves::CurveFile* curves;  // 0x60
};

// The resource if it is a curve resource, else null.
static inline UnkCurveResource_l695900* AsCurve(const UnkCurveRef_l695900& resource) {
    base::core::CAsset* asset = resource.ptr;
    if (!asset)
        return nullptr;
    auto* object = reinterpret_cast<base::reflection::ReflectedObject*>(asset);
    bool is_curve = fn_710009d50c(object->refl_GetDynamicClass(), fn_7100029a50());
    return is_curve ? reinterpret_cast<UnkCurveResource_l695900*>(asset) : nullptr;
}

// The curve at `index`: its offset counts from the address of the first offset.
static inline void* CurveAt(const base::curves::CurveFile* file, u32 index) {
    return reinterpret_cast<void*>(file->curve_offsets[index] + reinterpret_cast<u64>(file->curve_offsets));
}

// The curve's value on the timeline's last frame.
static inline f32 EvaluateLast(void* curve, UnkTimelineOwner* timeline, const u64* id) {
    s32 frames = fn_7100a2d54c(timeline, id);
    return fn_7100027910(curve, static_cast<f32>(frames) - 1.0f);
}

static inline f32 Clamp01(f32 value) {
    if (value <= 0.0f)
        return 0.0f;
    return value >= 1.0f ? 1.0f : value;
}

static inline f32 ToRadians(f32 degrees) {
    return degrees * 0.017453292f;
}

// Turns `m` by the angles.
static inline void Rotate(Matrix44* m, const Vector3& angles) {
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *m));
}

static inline void ReadHeadNode(CScorpiusAIComponent* self, Matrix44* m) {
    fn_71011735e8(static_cast<UnkEntity*>(self->entity->field_0x228), &g_unk_710164a558, m, 0);
}

static inline void WriteHeadNode(CScorpiusAIComponent* self, Matrix44* m) {
    fn_710117356c(static_cast<char*>(self->entity->field_0x228),
                  reinterpret_cast<char*>(const_cast<u64*>(&g_unk_710164a558)), reinterpret_cast<char*>(m));
}

static inline void SendBlend(CScorpiusAIComponent* self) {
    auto* animation = static_cast<UnkAnimationComponent*>(self->entity->field_0x220);
    fn_710033187c(reinterpret_cast<PropertyBag*>(animation->field_0x80), g_unk_71727041e8, self->blend);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100695900(CScorpiusAIComponent* self) {
    if (fn_7100696570(reinterpret_cast<UnkScorpiusAI_l696570*>(self))) {
        s32 mode = fn_71006966d0(self, self->field_0x14c48);
        if (mode != self->mode)
            self->field_0x14cb8 = 0;
        fn_71006920f8(self, mode, &self->mode, self->field_0x14c48, true);
    }

    u64 id = ~0ull;
    if (UnkTimelineResourceEntry* entry = fn_7100696984(reinterpret_cast<UnkScorpius_l696984*>(self), &id)) {
        if (entry->record_count == 1) {
            if (auto* timeline = static_cast<UnkTimelineOwner*>(self->entity->field_0x2e8)) {
                f32 time = fn_7100a2d4d8(timeline, &id);
                UnkCurveRecord_l695900 record = entry->records[0];
                UnkCurveResource_l695900* curve = AsCurve(record.curve);
                self->blend = fn_7100027910(CurveAt(curve->curves, 0), time);
                if (curve->curves->curve_count >= 2) {
                    void* turn = CurveAt(curve->curves, 1);
                    self->head_angle = self->head_start_angle + ToRadians(EvaluateLast(turn, timeline, &id));
                    f32 angle = fn_7100027910(turn, time);
                    angle = ToRadians(angle);
                    Matrix44 node;
                    ReadHeadNode(self, &node);
                    Vector3 angles = fn_7100076acc(reinterpret_cast<const Transform*>(&node));
                    angles.z = angle + self->head_start_angle;
                    Rotate(&node, angles);
                    WriteHeadNode(self, &node);
                }
            }
        }
        if (self->entity->field_0x220) {
            self->blend = Clamp01(self->blend);
            SendBlend(self);
        }
        self->head_posed = true;
    } else if (self->head_posed) {
        self->head_posed = false;
        if (self->entity->field_0x220) {
            f32 blend = 0.0f;
            if (self->mode == 2)
                blend = 0.5f;
            if (self->mode == 3)
                blend = 1.0f;
            self->blend = Clamp01(blend);
            SendBlend(self);
            Matrix44 node;
            ReadHeadNode(self, &node);
            Vector3 angles = fn_7100076acc(reinterpret_cast<const Transform*>(&node));
            angles.z = self->head_angle;
            Rotate(&node, angles);
            WriteHeadNode(self, &node);
        }
    } else {
        Matrix44 node;
        ReadHeadNode(self, &node);
        self->head_start_angle = fn_7100076acc(reinterpret_cast<const Transform*>(&node)).z;
    }
}
