#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkPoolBox.h"
#include "game/UnkTU270.h"
#include "game/UnkTU307.h"
#include "types.h"

struct UnkTreeNode_ovb0254 {
    alignas(8) u8 boxStorage[sizeof(UnkPoolBox)];
    s32 cellMin[3];  // 0x20
    s32 cellMax[3];  // 0x2c
    s32 link;  // 0x38
    u32 pad_0x3c;

    UnkPoolBox* Box() { return reinterpret_cast<UnkPoolBox*>(boxStorage); }

    UnkTreeNode_ovb0254(UnkTreeNode_ovb0254&& other) {
        UnkPoolBox* box = Box();
        {
            UnkPoolBox* source = other.Box();
            base::math::Vector3 min = source->GetMin();
            base::math::Vector3 max = source->GetMax();
            fn_7100215dcc(box, &min, &max);
        }
        *reinterpret_cast<const char**>(box) = g_unk_7101a20090 + 0x10;
        base::math::Vector3 min = box->GetMin();
        base::math::Vector3 max = box->GetMax();
        cellMin[0] = (s32)(min.x * 10.0f);
        cellMin[1] = (s32)(min.y * 10.0f);
        cellMin[2] = (s32)(min.z * 10.0f);
        cellMax[0] = (s32)(max.x * 10.0f);
        cellMax[1] = (s32)(max.y * 10.0f);
        cellMax[2] = (s32)(max.z * 10.0f);
        link = other.link;
    }
    ~UnkTreeNode_ovb0254() { fn_7100215e1c(Box()); }
};
static_assert(sizeof(UnkTreeNode_ovb0254) == 0x40, "node layout");
