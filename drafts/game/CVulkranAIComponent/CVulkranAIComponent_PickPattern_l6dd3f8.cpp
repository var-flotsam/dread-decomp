// CVulkranAIComponent's unit: picks the attack pattern for the current distance: the first pattern whose
// either range holds it, else the one whose range ends lie nearest.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

extern "C" float fabsf(float);

struct UnkPart_2ccbe0;
UnkPart_2ccbe0* fn_71002cbddc(UnkPart_2ccbe0* dst, UnkPart_2ccbe0* src);

struct UnkVulkranEntry_l6dd3f8 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
};

// The entries' array, assigned out of line.
struct UnkVulkranEntries_l6dd3f8 : base::global::CRntVector<UnkVulkranEntry_l6dd3f8> {
    UnkVulkranEntries_l6dd3f8& operator=(const UnkVulkranEntries_l6dd3f8& other) {
        fn_71002cbddc(reinterpret_cast<UnkPart_2ccbe0*>(this),
                      reinterpret_cast<UnkPart_2ccbe0*>(const_cast<UnkVulkranEntries_l6dd3f8*>(&other)));
        return *this;
    }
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

struct UnkVulkranOwner_l6dd3f8 {
    u8 pad_0x0[0x218];
    void* field_0x218;
};

struct UnkVulkranAI_l6dd3f8 {
    u8 pad_0x0[0x30];
    UnkVulkranOwner_l6dd3f8* owner;  // 0x30
    u8 pad_0x38[0x14690];
    UnkVulkranPatterns_l6dd3f8* patterns;  // 0x146c8
};
static_assert(__builtin_offsetof(UnkVulkranAI_l6dd3f8, patterns) == 0x146c8, "layout");

bool fn_71006dd640(UnkVulkranAI_l6dd3f8* self, f32* distance, bool* flag);

static inline bool InRange(f32 value, f32 lo, f32 hi) {
    return value >= lo && value <= hi;
}

static inline f32 Min(f32 a, f32 b) {
    return a < b ? a : b;
}

bool fn_71006dd3f8(UnkVulkranAI_l6dd3f8* self, UnkVulkranPattern_l6dd3f8* out, bool* outFlag) {
    void* target = self->owner ? self->owner->field_0x218 : nullptr;
    f32 distance = -1.0f;
    bool flag = false;
    if (!target || !fn_71006dd640(self, &distance, &flag))
        return false;
    *outFlag = !flag;

    UnkVulkranPatterns_l6dd3f8* patterns = self->patterns;
    bool found = false;
    f32 best = 3.4028235e+38f;
    const f32 dist = distance;
    for (UnkVulkranPattern_l6dd3f8* p = patterns->data; p != patterns->data + patterns->count; ++p) {
        const UnkVulkranRanges_l6dd3f8& r = p->ranges;
        if (InRange(dist, r.min_a, r.max_a) || InRange(dist, r.min_b, r.max_b)) {
            *out = *p;
            return true;
        }
        f32 gap = Min(Min(fabsf(r.min_a - dist), fabsf(r.max_a - dist)),
                      Min(fabsf(r.min_b - dist), fabsf(r.max_b - dist)));
        if (gap < best) {
            *out = *p;
            best = gap;
            found = true;
        }
    }
    return found;
}
