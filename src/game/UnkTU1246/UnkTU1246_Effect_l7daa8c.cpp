// In the CEvacuationCountDown unit: fn_71007daa8c shapes the share of the countdown that has passed with the
// tunables' curve and sends the value it picks to the running effect, starting the effect when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkHyperBeamEffectHandle.h"
#include "game/UnkTU1246.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU53.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

struct UnkCountDownTunables_ovb0259 {
    u8 pad_0x0[0x24];
    f32 field_0x24;
    f32 field_0x28;
    u8 pad_0x2c[0x4];
    base::global::CStrId curve_0x30;
    f32 total;  // 0x38
    f32 field_0x3c;
    f32 field_0x40;
    u8 pad_0x44[0x4];
    base::global::CStrId curve_0x48;
    f32 stage_0x50;
    f32 stage_0x54;
    f32 stage_0x58;
    s32 first;   // 0x5c
    s32 second;  // 0x60
    s32 third;   // 0x64
    u8 pad_0x68[0x30];
    f32 field_0x98;
    f32 field_0x9c;
    base::global::CStrId curve_0xa0;
};

// The effect's file.
extern CFilePathStrId g_unk_717271e938 __attribute__((visibility("hidden")));

struct UnkUnit50Value_b65a1;
void fn_7100072428(UnkUnit50Value_b65a1* self, bool scaled, f32 target, f32 time);

struct UnkEffectWords_l7daa8c {
    u32 x, y, z;
};

// What the effect is created from (0x48 bytes), with its defaults.
struct UnkEffectParams_l7daa8c {
    CFilePathStrId path;
    u64 field_0x8;
    s32 field_0x10;
    UnkEffectWords_l7daa8c field_0x14;
    f32 field_0x20[4];
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    bool field_0x40;
    bool field_0x41;

    UnkEffectParams_l7daa8c()
        : path(g_empty_file_path_id), field_0x8(0), field_0x10(0x7fffffff),
          field_0x14(reinterpret_cast<const UnkEffectWords_l7daa8c&>(g_unk_710164779c)),
          field_0x20{0.0f, 0.0f, 1.0f, 1.0f}, field_0x30(0.5f), field_0x34(0.0f), field_0x38(0.0f),
          field_0x3c(1.0f), field_0x40(false), field_0x41(false) {}

    void SetPath(const CFilePathStrId& other) {
        StringPoolEntry* old = path.data;
        StringPoolEntry* d = other.data;
        if (d != old) {
            StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (old != &pool->empty) {
                if (--old->ref_count == 0)
                    StringPool_Release(pool, old);
            }
            path.data = d;
        }
    }
};

struct UnkEffectSlot_l7daa8c {
    UnkUnit50Value_b65a1* object;
    u64 serial;
};

struct UnkEffectHandle_l7daa8c {
    UnkEffectSlot_l7daa8c* slot;
    u64 serial;

    UnkUnit50Value_b65a1* Get() const {
        if (slot && slot->serial == serial && serial != ~0ull)
            return slot->object;
        return nullptr;
    }
};

struct UnkCountDown_l7daa8c {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
    u8 pad_0x38[0x78];
    UnkEffectHandle_l7daa8c effect;  // 0xb0
    f32 elapsed;                     // 0xc0
};

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return (1.0f - t) * from + t * to;
}

// The countdown (src/game/UnkTU1246/UnkTU1246_Countdown_ovb0259.cpp), seen as far as this function reads it.
struct UnkCountDown_ovb0259;

void fn_71007daa8c(UnkCountDown_ovb0259* countdown) {
    auto* self = reinterpret_cast<UnkCountDown_l7daa8c*>(countdown);
    UnkCountDownTunables_ovb0259* t = &g_tunable_evacuation_count_down;
    f32 share = self->elapsed / t->total;
    share = !(share <= 0.0f) ? (!(share >= 1.0f) ? share : 1.0f) : 0.0f;
    f32 shaped = fn_7100076020(share, t->curve_0x30.Text());
    f32 value = Lerp(t->field_0x24, t->field_0x28, shaped);
    if (UnkUnit50Value_b65a1* object = self->effect.Get()) {
        fn_7100072428(object, false, value, 0.2f);
        return;
    }
    UnkEffectParams_l7daa8c params;
    params.field_0x10 = 0;
    params.SetPath(g_unk_717271e938);
    params.field_0x41 = true;
    params.field_0x20[2] = 1.0f;
    params.field_0x20[0] = 0.0f;
    params.field_0x20[1] = 1.0f;
    UnkHyperBeamEffectHandle h = fn_7100d7c614(self->field_0x30, reinterpret_cast<const UnkHyperBeamEffectDesc*>(&params),
                                               &g_empty_str_id, 0, 1, 1);
    self->effect.slot = reinterpret_cast<UnkEffectSlot_l7daa8c*>(h.ref);
    self->effect.serial = h.serial;
}
