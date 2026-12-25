// Unit msapi::material::SAlpha: finds a parameter by id (own ones first, then each group's) and copies
// up to 16 bytes into its data.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "../../../../../src/game_s7/UnkIter.h"
#include "types.h"

struct UnkSAlphaParam {
    u8 pad_0x0[8];
    u64 id;
    u8 pad_0x10[4];
    u32 words;
    u8 pad_0x18[0x18];
    void* data;

    // The size of the data in bytes, 0 when there is none.
    s32 Size() const { return data ? words * 4 : 0; }
};

struct UnkSAlphaParamList {
    UnkSAlphaParam* data;
    u32 count;
    u32 capacity;

    UnkIter<UnkSAlphaParam> begin() const { return UnkIter<UnkSAlphaParam>{data}; }
    UnkIter<UnkSAlphaParam> end() const { return UnkIter<UnkSAlphaParam>{data + count}; }
    UnkIter<UnkSAlphaParam> Find(const u64& id) const {
        for (UnkIter<UnkSAlphaParam> it = begin(); it != end(); ++it)
            if ((*it).id == id)
                return it;
        return end();
    }
};

struct UnkSAlphaGroup {
    u8 pad_0x0[0x10];
    UnkSAlphaParamList params;
    u8 pad_0x20[0x40];
};

struct UnkSAlphaGroupList {
    UnkSAlphaGroup* data;
    u32 count;

    UnkIter<UnkSAlphaGroup> begin() const { return UnkIter<UnkSAlphaGroup>{data}; }
    UnkIter<UnkSAlphaGroup> end() const { return UnkIter<UnkSAlphaGroup>{data + count}; }
};

struct UnkSAlphaMaterial {
    u8 pad_0x0[0x330];
    UnkSAlphaParamList params;
    u8 pad_0x340[0x18];
    UnkSAlphaGroupList groups;

    UnkSAlphaParam* FindParam(const u64& id) const {
        UnkIter<UnkSAlphaParam> own = params.Find(id);
        if (own != params.end())
            return own.p;
        for (UnkIter<UnkSAlphaGroup> it = groups.begin(); it != groups.end(); ++it) {
            const UnkSAlphaGroup& group = *it;
            UnkIter<UnkSAlphaParam> found = group.params.Find(id);
            if (found != group.params.end())
                return found.p;
        }
        return nullptr;
    }
};

bool fn_71001a8ae4(void* target, const u64* name, const f32* value) {
    UnkSAlphaParam* param = static_cast<UnkSAlphaMaterial*>(target)->FindParam(*name);
    if (!param)
        return false;
    s32 size = param->Size();
    if (size >= 16)
        size = 16;
    memcpy(param->data, value, size);
    return true;
}
