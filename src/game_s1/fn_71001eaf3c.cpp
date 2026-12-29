// Places one entry of a large pool (entries between +0x30d48 and +0x588048 of the owner) with a
// transform matrix: copies the matrix to the entry (+8), passes its translation and its largest
// scale component to the entry's sphere at +0x48 (fn_7100216978, fn_7100216d30), then latches
// the owner's flag at +0x5e9b87 (set, or set from whether the entry's +0xd8 is zero). Returns
// false for a null or out-of-pool entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEntryPool270.h"
#include "game/UnkSphere.h"
#include "game/UnkXformNode.h"

struct UnkPoolEntry {
    u8 pad_0x0[0x8];
    base::math::Matrix44 matrix;
    UnkSphere sphere_0x48;
    u8 pad_0x98[0x40];
    u32 field_0xd8;
};

bool fn_71001eaf3c(char* self, UnkPoolEntry* entry, Transform* x) {
    if (!entry)
        return false;
    UnkEntryPool270* pool = reinterpret_cast<UnkEntryPool270*>(self);
    UnkEntryPoolItem270* item = reinterpret_cast<UnkEntryPoolItem270*>(entry);
    if (pool->entries > item || pool->entries + UnkEntryPool270::kSize <= item)
        return false;
    base::math::CopyMatrix(&entry->matrix, *reinterpret_cast<const base::math::Matrix44*>(x->m));
    {
        base::math::Vector3 t = x->GetTranslation();
        fn_7100216978(&entry->sphere_0x48, &t);
    }
    {
        base::math::Vector3 s = fn_7100076cec(x);
        f32 m = s.x < s.y ? s.y : s.x;
        m = m < s.z ? s.z : m;
        fn_7100216d30(&entry->sphere_0x48, m);
    }
    pool->changed = pool->changed ? true : entry->field_0xd8 == 0;
    return true;
}
