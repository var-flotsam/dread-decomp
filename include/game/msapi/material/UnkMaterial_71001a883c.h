#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../../src/game_s7/UnkIter.h"
#include "game/msapi/material/UnkSAlphaParam.h"
#include "types.h"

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

struct UnkMaterialElement_71001a883c {
    u8 pad_0x0[0x10];
    UnkSAlphaParamList params;
    u8 pad_0x20[0x40];
};

struct UnkMaterialElementList_71001a883c {
    UnkMaterialElement_71001a883c* data;
    u32 count;

    UnkIter<UnkMaterialElement_71001a883c> begin() const { return UnkIter<UnkMaterialElement_71001a883c>{data}; }
    UnkIter<UnkMaterialElement_71001a883c> end() const { return UnkIter<UnkMaterialElement_71001a883c>{data + count}; }
};

struct UnkMaterial_71001a883c {
    u8 pad_0x0[0x330];
    UnkSAlphaParamList params;
    u8 pad_0x340[0x18];
    UnkMaterialElementList_71001a883c field_0x358;

    UnkSAlphaParam* FindParam(const u64& id) const {
        UnkIter<UnkSAlphaParam> own = params.Find(id);
        if (own != params.end())
            return own.p;
        for (UnkIter<UnkMaterialElement_71001a883c> it = field_0x358.begin(); it != field_0x358.end(); ++it) {
            const UnkMaterialElement_71001a883c& entry = *it;
            UnkIter<UnkSAlphaParam> found = entry.params.Find(id);
            if (found != entry.params.end())
                return found.p;
        }
        return nullptr;
    }
};
