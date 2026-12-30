#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRenderManager.h"
#include "types.h"

struct UnkSceneNode;
struct UnkSceneObject_b0181;

// An element (0x18 bytes) that owns a scene node: dropped from the render manager when destroyed.
struct UnkElement_7101068980 {
    UnkSceneObject_b0181* field_0x0;
    u32 field_0x8;
    u32 field_0xc;
    UnkSceneNode* node;  // 0x10

    UnkElement_7101068980(UnkElement_7101068980&& other) = default;
    ~UnkElement_7101068980() {
        fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(node), 0);
        node = nullptr;
    }
};
