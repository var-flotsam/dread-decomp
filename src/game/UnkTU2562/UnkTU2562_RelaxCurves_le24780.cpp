// Dropped-item manager (unit 2562, hint CLogicDroppedItemManager::CTunableDroppableBillboard): registers the
// three "relax" movements of the small X-Parasites with the billboard manager. Each follows a closed curve
// through a list of points while its scale swings between the tunable's factors.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/UnkDroppableTunable.h"
#include "game/UnkTU2560.h"
#include "game/UnkTU2561.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::Vector3;

struct UnkRecord_b218;

// The record fn_7100e1cfec copies in: an id, a flag and one value per key in four arrays.
struct UnkRecord_e24780 {
    CStrId id;
    bool field_0x8;
    CRntVector<Vector3> offsets;  // 0x10
    CRntVector<f32> scales;       // 0x38
    CRntVector<u8> flags;         // 0x60
    CRntVector<f32> alphas;       // 0x88

    UnkRecord_e24780()
        : id(g_empty_text, true), field_0x8(false), offsets(0xf), scales(0xf), flags(0xf), alphas(0xf) {}
    ~UnkRecord_e24780() {
        alphas.Free();
        flags.Free();
        scales.Free();
        offsets.Free();
    }
};
static_assert(sizeof(UnkRecord_e24780) == 0xb0, "record layout");

// A curve through points: what fn_7100e2afe8 works out from them, in three arrays (their elements are not known).
struct UnkCurve_e24780 {
    u64 field_0x0;
    CRntVector<f32> field_0x8;
    CRntVector<f32> field_0x30;
    CRntVector<f32> field_0x58;

    UnkCurve_e24780() : field_0x8(0xf), field_0x30(0xf), field_0x58(0xf) {}
    ~UnkCurve_e24780() {
        field_0x58.Free();
        field_0x30.Free();
        field_0x8.Free();
    }
};
static_assert(sizeof(UnkCurve_e24780) == 0x80, "curve layout");

// The points a curve goes through.
struct UnkCurvePoints_e24780 {
    CRntVector<Vector3> points;

    UnkCurvePoints_e24780() : points(5) {}
    ~UnkCurvePoints_e24780() { points.Free(); }
};

// Builds the curve through the points; the position on it at `t` (0 to 1).
void fn_7100e2afe8(UnkCurve_e24780* self, const CRntVector<Vector3>* points, f32 tension);
Vector3 fn_7100e2be9c(const UnkCurve_e24780* self, f32 t);

static inline void* Singleton() {
    void* p = g_unk_71726da048;
    if (!p) {
        p = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(p);
        g_unk_71726da048 = p;
    }
    return p;
}

inline f32 LerpFactor_le24780(const f32& from, const f32& to, f32 t) {
    return (to - from) * t + from;
}

void fn_7100e24780() {
    const UnkDroppableTunable& tunable = g_tunable_droppable_billboard;
    const f32 minFactor = tunable.fMiniXScaleMinFactor;
    const f32 maxFactor = tunable.fMiniXScaleMaxFactor;
    const f32 frequency = tunable.fMiniXScaleFrequency;

    {
        UnkRecord_e24780 record;
        record.offsets.Reserve(300);
        record.scales.Reserve(300);
        record.id.ReleaseAndTake(CStrId("relax0", true));
        record.field_0x8 = true;

        UnkCurvePoints_e24780 path;
        path.points.Reserve(16);
        path.points.PushBackCopy(Vector3(0.0f, 0.0f, 0.0f));
        path.points.PushBackCopy(Vector3(5.0f, 2.0f, 0.0f));
        path.points.PushBackCopy(Vector3(6.0f, -2.0f, 0.0f));
        path.points.PushBackCopy(Vector3(5.0f, -5.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-6.0f, -4.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-6.0f, 0.0f, 0.0f));
        path.points.PushBackCopy(Vector3(0.0f, -2.0f, 0.0f));
        path.points.PushBackCopy(Vector3(4.0f, 7.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-5.0f, 5.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-5.0f, -2.0f, 0.0f));
        path.points.PushBackCopy(Vector3(2.0f, -2.0f, 0.0f));
        path.points.PushBackCopy(Vector3(2.0f, 6.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-2.0f, -6.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-5.0f, -2.0f, 0.0f));
        path.points.PushBackCopy(Vector3(0.0f, 0.0f, 0.0f));
        UnkCurve_e24780 curve;
        fn_7100e2afe8(&curve, &path.points, 0.25f);

        for (u32 i = 0; i < 300; ++i) {
            f32 t = i / 300.0f;
            *reinterpret_cast<Vector3*>(fn_71000cc374(&record.offsets, i)) = fn_7100e2be9c(&curve, t);
            record.scales.GrowAt(i) =
                LerpFactor_le24780(minFactor, maxFactor, (sinf(frequency * (t * 6.2831855f)) + 1.0f) * 0.5f) + 1.0f;
        }
        fn_7100e1cfec(Singleton(), &g_unk_71727c1088[6], reinterpret_cast<UnkRecord_b218*>(&record));
    }
    {
        UnkRecord_e24780 record;
        record.offsets.Reserve(300);
        record.scales.Reserve(300);
        record.id.ReleaseAndTake(CStrId("relax1", true));
        record.field_0x8 = true;

        UnkCurvePoints_e24780 path;
        path.points.Reserve(13);
        path.points.PushBackCopy(Vector3(0.0f, 0.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-5.0f, -6.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-7.0f, 0.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-2.0f, -3.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-5.0f, 6.0f, 0.0f));
        path.points.PushBackCopy(Vector3(2.0f, 3.0f, 0.0f));
        path.points.PushBackCopy(Vector3(3.0f, 6.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-2.0f, 2.0f, 0.0f));
        path.points.PushBackCopy(Vector3(5.0f, -5.0f, 0.0f));
        path.points.PushBackCopy(Vector3(0.0f, -4.0f, 0.0f));
        path.points.PushBackCopy(Vector3(7.0f, 3.0f, 0.0f));
        path.points.PushBackCopy(Vector3(2.0f, 2.0f, 0.0f));
        path.points.PushBackCopy(Vector3(0.0f, 0.0f, 0.0f));
        UnkCurve_e24780 curve;
        fn_7100e2afe8(&curve, &path.points, 0.23f);

        for (u32 i = 0; i < 300; ++i) {
            f32 t = i / 300.0f;
            *reinterpret_cast<Vector3*>(fn_71000cc374(&record.offsets, i)) = fn_7100e2be9c(&curve, t);
            record.scales.GrowAt(i) =
                LerpFactor_le24780(minFactor, maxFactor, (sinf(frequency * (t * 6.2831855f)) + 1.0f) * 0.5f) + 1.0f;
        }
        fn_7100e1cfec(Singleton(), &g_unk_71727c1088[6], reinterpret_cast<UnkRecord_b218*>(&record));
    }
    {
        UnkRecord_e24780 record;
        record.offsets.Reserve(400);
        record.scales.Reserve(400);
        record.id.ReleaseAndTake(CStrId("relax2", true));
        record.field_0x8 = true;

        UnkCurvePoints_e24780 path;
        path.points.Reserve(12);
        path.points.PushBackCopy(Vector3(0.0f, 0.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-3.0f, 3.0f, 0.0f));
        path.points.PushBackCopy(Vector3(2.0f, -3.0f, 0.0f));
        path.points.PushBackCopy(Vector3(3.0f, 3.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-6.0f, 5.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-4.0f, -3.0f, 0.0f));
        path.points.PushBackCopy(Vector3(5.0f, 6.0f, 0.0f));
        path.points.PushBackCopy(Vector3(4.0f, -7.0f, 0.0f));
        path.points.PushBackCopy(Vector3(0.0f, -3.0f, 0.0f));
        path.points.PushBackCopy(Vector3(-5.0f, -6.0f, 0.0f));
        path.points.PushBackCopy(Vector3(5.0f, -6.0f, 0.0f));
        path.points.PushBackCopy(Vector3(0.0f, 0.0f, 0.0f));
        UnkCurve_e24780 curve;
        fn_7100e2afe8(&curve, &path.points, 0.25f);

        for (u32 i = 0; i < 400; ++i) {
            f32 t = i / 400.0f;
            *reinterpret_cast<Vector3*>(fn_71000cc374(&record.offsets, i)) = fn_7100e2be9c(&curve, t);
            record.scales.GrowAt(i) =
                LerpFactor_le24780(minFactor, maxFactor, (sinf(frequency * (t * 6.2831855f)) + 1.0f) * 0.5f) + 1.0f;
        }
        fn_7100e1cfec(Singleton(), &g_unk_71727c1088[6], reinterpret_cast<UnkRecord_b218*>(&record));
    }
}
