// Unit 2579 (tools/tu_map.py): the sensor owner's constructor: an empty array of sensors, an empty array of
// shared objects, and a string-id dictionary with 11 empty buckets. Names and layouts are placeholders.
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

struct UnkSensorOwner_lf02c84 {
    char* vtable;
    base::global::CRntVector<ReflectedObject*> sensors;  // 0x8
    base::global::CRntVector<UnkShared_lf02c84*> shared;  // 0x30
    base::global::CRntDictionary<CStrId, UnkSensorEntry_lf02c84> entries;  // 0x58
};
static_assert(__builtin_offsetof(UnkSensorOwner_lf02c84, entries) == 0x58, "layout");

void fn_7100f02c84(UnkSensorOwner_lf02c84* self) {
    self->vtable = g_unk_7101caa278 + 0x10;
    new (&self->sensors) base::global::CRntVector<ReflectedObject*>(0xf);
    new (&self->shared) base::global::CRntVector<UnkShared_lf02c84*>(0xf);
    new (&self->entries) base::global::CRntDictionary<CStrId, UnkSensorEntry_lf02c84>(0xe);
    self->entries.ResizeBuckets(11);
}
