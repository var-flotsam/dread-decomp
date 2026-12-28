#pragma once

// The nodes of a named tree (game/UnkNamedNode.h) by the key (CRC-64) of their names, and what holds
// that map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkNamedNode.h"
#include "types.h"

struct UnkNamedNodeMap {
    u8 pad_0x0[8];
    UnkNamedNode* values;  // 0x8
    u64* keys;             // 0x10
    u32 count;             // 0x18

    UnkNamedNode* End() { return &values[count]; }
    UnkNamedNode* Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    // The node with this key, or null.
    UnkNamedNode* Get(u64 key) {
        UnkNamedNode* node = Find(key);
        if (node == End())
            return nullptr;
        return node;
    }
    UnkNamedNode* Get(const base::global::CStrId& name) { return Get(name.data->Key()); }
};

// What holds a named tree's map: a skeleton (base::animation's transformers, the bone filter of unit
// 143) or a cutscene's tree.
struct UnkNamedNodeMapOwner {
    u8 pad_0x0[0x80];
    UnkNamedNodeMap* nodes;  // 0x80
};
