#pragma once

// CStandaloneFXComponent's effect instances (SFXInstanceData, 0x40 bytes each) and the engine array that holds
// them, as the unit's sources read them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CStandaloneFXComponent.h"
#include "types.h"

struct UnkFxHandle_ovb0103;
struct UnkFxDesc_ovb0103;

struct UnkFxScale_ovb0103 {
    f32 x, y, z;
    UnkFxScale_ovb0103(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkFxScale_ovb0103(const UnkFxScale_ovb0103& o) : x(o.x), y(o.y), z(o.z) {}
    f32& At(s32 i) { return (&x)[i]; }
};

// A file-path id (CFilePathStrId's pool) released in two steps, as base::UnkStrIdMemberOf. Moving it leaves the
// pool's empty entry behind.
struct UnkFxPath_ovb0103 {
    base::global::StringPoolEntry* data;

    UnkFxPath_ovb0103() {
        data = nullptr;
        if (!g_file_path_pool)
            base::global::EnsureFilePathPool();
        data = &g_file_path_pool->empty;
    }
    UnkFxPath_ovb0103(UnkFxPath_ovb0103&& other) : data(other.data) { other.data = &g_file_path_pool->empty; }
    UnkFxPath_ovb0103& operator=(UnkFxPath_ovb0103&& other) {
        base::global::StringPool* pool = g_file_path_pool;
        if (pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
        data = other.data;
        other.data = &g_file_path_pool->empty;
        return *this;
    }
    ~UnkFxPath_ovb0103() {
        if (base::global::StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
    const base::global::CFilePathStrId& Id() const {
        return reinterpret_cast<const base::global::CFilePathStrId&>(*this);
    }
};

struct UnkFxVec3_ovb0103 {
    f32 x, y, z;
    UnkFxVec3_ovb0103(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkFxVec3_ovb0103(const UnkFxVec3_ovb0103& o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkFxInstance_ovb0103 {
    UnkFxDesc_ovb0103* desc;  // 0x0
    UnkFxPath_ovb0103 path;  // 0x8
    u32 field_0x10;
    UnkFxVec3_ovb0103 offset;  // 0x14
    u32 field_0x20;
    u32 field_0x24;
    UnkFxScale_ovb0103 scale;  // 0x28
    UnkFxHandle_ovb0103* handle;  // 0x38

    explicit UnkFxInstance_ovb0103(UnkFxDesc_ovb0103* desc_)
        : desc(desc_), path(), field_0x10(0), offset(0.0f, 0.0f, 0.0f), field_0x20(0), field_0x24(0),
          scale(1.0f, 1.0f, 1.0f), handle(nullptr) {}
    UnkFxInstance_ovb0103(UnkFxInstance_ovb0103&& o)
        : desc(o.desc), path(static_cast<UnkFxPath_ovb0103&&>(o.path)), field_0x10(o.field_0x10), offset(o.offset),
          field_0x20(o.field_0x20), field_0x24(o.field_0x24), scale(o.scale), handle(o.handle) {}
    ~UnkFxInstance_ovb0103();

    UnkFxInstance_ovb0103& operator=(UnkFxInstance_ovb0103&& o) {
        desc = o.desc;
        path = static_cast<UnkFxPath_ovb0103&&>(o.path);
        field_0x10 = o.field_0x10;
        offset.x = o.offset.x;
        offset.y = o.offset.y;
        offset.z = o.offset.z;
        field_0x20 = o.field_0x20;
        field_0x24 = o.field_0x24;
        scale.x = o.scale.x;
        scale.y = o.scale.y;
        scale.z = o.scale.z;
        handle = o.handle;
        return *this;
    }
};
static_assert(sizeof(UnkFxInstance_ovb0103) == 0x40, "UnkFxInstance_ovb0103 layout");

struct UnkFxVector_ovb0103 {
    UnkFxInstance_ovb0103* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;

    UnkFxInstance_ovb0103& At(u32 index) {
        if (growable && count <= index) {
            u32 n = capacity;
            if (n <= index && step != 0)
                n = (index / step + 1) * step;
            fn_7100815758(this, n);
            fn_7100815758(this, index + 1);
            for (u32 i = count; i < index + 1; ++i)
                fn_7100815150(&data[i]);
            count = index + 1;
        }
        return data[index];
    }
};

// Moves the instance in at the index (out of line).
void fn_710081588c(UnkFxVector_ovb0103* self, UnkFxInstance_ovb0103* value, u32 index);
