#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkAltFlags_ovb0115.h"
#include "types.h"

struct UnkAltNamedRequest_ovb0115;
void fn_71007121e0(UnkAltNamedRequest_ovb0115* self, const base::global::CStrId& name, const UnkAltFlags_ovb0115& flags,
                   ActionBlendTime time, AnimTimeRef start);

// The fields of an ActionInsertRequest (game/ActionInsertRequest.h; spelled out, as fn_71007121e0 fills them in)
// followed by a string id.
struct UnkActionInsertRequest_71007121e0 {
    u64 action;
    ActionBlendTime time;  // 0x8
    AnimTimeRef start;     // 0x18
    u32 insertFlags;       // 0x24
    u32 layers;            // 0x28
    u8 pad_0x2c[4];
    union {
        base::global::CStrId field_0x30;
    };

    UnkActionInsertRequest_71007121e0(const base::global::CStrId& name, const UnkAltFlags_ovb0115& flags,
                                      ActionBlendTime time, AnimTimeRef start) {
        fn_71007121e0(reinterpret_cast<UnkAltNamedRequest_ovb0115*>(this), name, flags, time, start);
    }
    // The string id's release, decrement and test in two steps.
    ~UnkActionInsertRequest_71007121e0() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (field_0x30.data && field_0x30.data != &pool->empty) {
                --field_0x30.data->ref_count;
                if (field_0x30.data->ref_count == 0) {
                    StringPool_Release(pool, field_0x30.data);
                    pool = g_string_pool;
                }
            }
            field_0x30.data = &pool->empty;
        }
    }
};
static_assert(sizeof(UnkActionInsertRequest_71007121e0) == 0x38, "UnkActionInsertRequest_71007121e0 layout");
