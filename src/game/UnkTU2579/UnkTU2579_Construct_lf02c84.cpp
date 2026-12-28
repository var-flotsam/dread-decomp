// Unit 2579 (tools/tu_map.py): the sensor owner's constructor: an empty array of sensors, an empty array of
// shared objects, and a string-id dictionary with 11 empty buckets.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2579.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkSensorEntry_lf02c84 {
    char* vtable;
    CStrId id;  // 0x8
    u64 field_0x10;
};

struct UnkShared_lf02c84 {
    virtual void vf_0x0();
    u8 pad_0x8[0x30];
    u32 refs;  // 0x30
};

struct UnkHearingStimulusDefs_lf02c84 {
    char* vtable;
    base::global::CRntVector<ReflectedObject*> sensors;  // 0x8
    base::global::CRntVector<UnkShared_lf02c84*> shared;  // 0x30
    base::global::CRntDictionary<CStrId, UnkSensorEntry_lf02c84> entries;  // 0x58
};
static_assert(__builtin_offsetof(UnkHearingStimulusDefs_lf02c84, entries) == 0x58, "layout");

void fn_7100f02c84(UnkHearingStimulusDefs* base) {
    // The definition of the type lives in src/game/UnkHearingStimulusDefs.cpp with other member types; this unit
    // names the same memory by its own layout.
    UnkHearingStimulusDefs_lf02c84* self = reinterpret_cast<UnkHearingStimulusDefs_lf02c84*>(base);
    self->vtable = g_unk_7101caa278 + 0x10;
    new (&self->sensors) base::global::CRntVector<ReflectedObject*>(0xf);
    new (&self->shared) base::global::CRntVector<UnkShared_lf02c84*>(0xf);
    new (&self->entries) base::global::CRntDictionary<CStrId, UnkSensorEntry_lf02c84>(0xe);
    self->entries.ResizeBuckets(11);
}
