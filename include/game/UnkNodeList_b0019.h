#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/sound/CMusicManager/CTunableMusicManager.h"

// The two types the declaration in CTunableMusicManager_Requests_ovb0019.cpp names.
struct UnkNodeList_b0019 {
    char* vtable;
    u32 count;
    UnkNode_0x68* head;
    UnkNode_0x68* tail;
    u32 flags;
    base::IAllocator* allocator;
    void* field_0x30;

    void Destroy(UnkNode_0x68* node) {
        fn_7100fde6c4(node);
        allocator->Free(node);
    }
};
