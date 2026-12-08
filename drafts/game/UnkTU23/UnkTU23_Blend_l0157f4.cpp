// Unit 23: blends every keyed matrix of a pose with the matching entries of two other poses.
// Names and layouts are placeholders.
#include "base/UnkCloneCalls.h"
#include "base/UnkKeyedEntry.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkKeyedPoseTag;

struct UnkKeyedPose {
    void* field_0x0;
    base::UnkKeyedArray<UnkKeyedPoseTag, u64, UnkKeyedEntry> by_key;  // 0x8
    u8 pad_0x20[0x10];
    UnkKeyedEntry* cursor;  // 0x30

    UnkKeyedEntry* Find(u64 key) {
        UnkKeyedEntry* entry = by_key.Find(key);
        return entry == by_key.End() ? nullptr : entry;
    }
};
static_assert(__builtin_offsetof(UnkKeyedPose, cursor) == 0x30, "layout");

void fn_71000157f4(void* out, const void* a, const void* b, f32 t) {
    UnkKeyedPose* pose = static_cast<UnkKeyedPose*>(out);
    UnkKeyedPose* from = static_cast<UnkKeyedPose*>(const_cast<void*>(a));
    UnkKeyedPose* to = static_cast<UnkKeyedPose*>(const_cast<void*>(b));

    UnkKeyedEntry* it = pose->by_key.values;
    pose->cursor = it;
    while (it != pose->by_key.End()) {
        u64 key = pose->by_key.keys[(u32)(it - pose->by_key.values)];
        pose->cursor = it + 1;
        UnkKeyedEntry* src = from->Find(key);
        UnkKeyedEntry* dst = to->Find(key);
        if (src && dst) {
            base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(it),
                                   fn_7100078834(src, reinterpret_cast<base::math::Matrix44*>(dst), t));
        }
        it = pose->cursor;
    }
    pose->cursor = it;
}
