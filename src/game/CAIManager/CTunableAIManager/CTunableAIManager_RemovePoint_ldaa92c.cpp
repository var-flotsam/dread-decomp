// CAIManager::CTunableAIManager: removes the point with the given name from the point list stored
// under a key, if both are there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "types.h"
#include "../../../game_s7/UnkIter.h"

struct UnkNamedPoint_b0025;
void fn_7100dac138(base::global::CRntVector<UnkNamedPoint_b0025>* self, u32 index);

struct UnkPoint_ldaa92c {
    base::global::CStrId name;
    u8 pad_0x8[0x10];
};

struct UnkPointList_ldaa92c {
    using Iter = UnkIter<UnkPoint_ldaa92c>;

    UnkPoint_ldaa92c* data;  // 0x0
    u32 count;               // 0x8
    u8 pad_0xc[0x1c];

    Iter begin() { return {data}; }
    Iter end() { return {data + count}; }
    // The point called `name`, or end().
    Iter Find(const base::global::CStrId& name) {
        for (Iter it = begin(); it != end(); ++it)
            if ((*it).name == name)
                return it;
        return end();
    }
};

struct UnkPointMap_ldaa92c {
    UnkPointList_ldaa92c* values;
    u32* keys;
    u32 count;

    UnkPointList_ldaa92c* End() { return &values[count]; }
    UnkPointList_ldaa92c* Find(u32 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Has(u32 key) { return Find(key) != End(); }
    UnkPointList_ldaa92c& At(u32 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return values[i];
    }
};

struct UnkAIManager_ldaa92c {
    u8 pad_0x0[0xbc8];
    UnkPointMap_ldaa92c points;  // 0xbc8
};

void fn_7100daa92c(UnkManager_71726af468* self, base::global::CStrId name, u32 value) {
    UnkPointMap_ldaa92c& points = reinterpret_cast<UnkAIManager_ldaa92c*>(self)->points;
    if (!points.Has(value))
        return;
    UnkPointList_ldaa92c::Iter found = points.At(value).Find(name);
    if (found == points.At(value).end())
        return;
    UnkPointList_ldaa92c& target = points.At(value);
    fn_7100dac138(reinterpret_cast<base::global::CRntVector<UnkNamedPoint_b0025>*>(&target),
                  found - target.begin());
}
