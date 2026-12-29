#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkRumbleWords3.h"
#include "types.h"

// What a rumble is played from (0x48 bytes), with its defaults: the object the rumble functions take as
// UnkRumbleParams.
struct UnkDefaultRumbleParams {
    base::global::CFilePathStrId path;
    u64 field_0x8;
    s32 field_0x10;
    UnkRumbleWords3 field_0x14;
    u64 field_0x20;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    u16 field_0x40;

    UnkDefaultRumbleParams()
        : path(g_empty_file_path_id), field_0x8(0), field_0x10(0x7fffffff),
          field_0x14(reinterpret_cast<const UnkRumbleWords3&>(g_unk_710164779c)), field_0x20(0),
          field_0x28(1.0f), field_0x2c(1.0f), field_0x30(0.5f), field_0x34(0.0f), field_0x38(0.0f),
          field_0x3c(1.0f), field_0x40(0) {}

    void SetPath(const base::global::CFilePathStrId& other) {
        base::global::StringPoolEntry* old = path.data;
        base::global::StringPoolEntry* d = other.data;
        if (d != old) {
            base::global::StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (old != &pool->empty) {
                if (--old->ref_count == 0)
                    StringPool_Release(pool, old);
            }
            path.data = d;
        }
    }
};
static_assert(sizeof(UnkDefaultRumbleParams) == 0x48, "UnkDefaultRumbleParams layout");
