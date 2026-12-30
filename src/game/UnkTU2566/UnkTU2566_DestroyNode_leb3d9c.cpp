// Unit 2566 (tools/tu_map.py; hint CMinimapManager::CTunableMinimapManager): destroys a node of the hashed set
// of minimap parts: its value's id, its parts with their modifiers, then its key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkMinimapNodeItems.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

// A minimap part (0x578 bytes) with two vectors of modifiers.
struct UnkMinimapPart_leb3d9c {
    u8 pad_0x0[0x60];
    u8 alpha_modifiers[0x28c];  // 0x60
    u8 size_modifiers[0x28c];   // 0x2ec

    ~UnkMinimapPart_leb3d9c() {
        fn_7100ea9b04(reinterpret_cast<UnkMinimapModifiers*>(size_modifiers), 0);
        fn_7100ea9b04(reinterpret_cast<UnkMinimapModifiers*>(alpha_modifiers), 0);
    }
};
static_assert(sizeof(UnkMinimapPart_leb3d9c) == 0x578, "UnkMinimapPart_leb3d9c size");

// Up to four parts in raw storage, the count first.
struct UnkMinimapParts_leb3d9c : UnkMinimapNodeItems {
    UnkMinimapPart_leb3d9c* data() { return reinterpret_cast<UnkMinimapPart_leb3d9c*>(storage); }

    ~UnkMinimapParts_leb3d9c() {
        for (u64 i = 0; i < count; ++i)
            data()[i].~UnkMinimapPart_leb3d9c();
        count = 0;
    }
};

struct UnkMinimapNode_leb3d9c {
    CStrId key;
    UnkMinimapParts_leb3d9c parts;  // 0x8
    CStrId id;                      // 0x15f0
};
static_assert(__builtin_offsetof(UnkMinimapNode_leb3d9c, id) == 0x15f0, "UnkMinimapNode_leb3d9c layout");

void fn_7100eb3d9c(char* value) {
    UnkMinimapNode_leb3d9c* node = reinterpret_cast<UnkMinimapNode_leb3d9c*>(value);
    node->id.~CStrId();
    node->parts.~UnkMinimapParts_leb3d9c();
    node->key.~CStrId();
}
