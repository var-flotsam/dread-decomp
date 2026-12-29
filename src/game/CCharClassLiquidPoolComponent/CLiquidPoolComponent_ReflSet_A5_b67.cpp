// CCharClassLiquidPoolComponent's unit (tools/tu_map.py): a reflected setter for the file-path id at +0xc18
// (copy-assigned from the argument, as CStrId's assignment on the file-path pool); when the owner (+0x30) has the
// object at +0x228 and the id is not empty, it bumps the counter at +0x44 of the id's data and passes the data's
// string (+0x10) and g_empty_rnt_string to that object (fn_7101174314). Answers the empty status {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CFilePathStrId.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::reflection::UnkReflValue;

void CModelUpdaterComponent_ReleaseModelAndApplyPath(void* object, const void* path, const CRntString* modifiers);

struct UnkPathData_A5_b67 {
    u8 pad_0x0[0x10];
    u8 path[0x34];
    union {
        s32 count;
    };
};

// CStrId's copy assignment (base/global/CStrId.h) on the file-path pool.
struct UnkPathId_A5_b67 : base::global::FilePathStrIdBase {
    UnkPathId_A5_b67& operator=(const UnkPathId_A5_b67& other) {
        if (data != other.data) {
            StringPoolEntry* d = other.data;
            StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }
};

struct UnkLiquidOwner_A5_b67 {
    u8 pad_0x0[0x228];
    void* object;
};

struct UnkLiquidPool_A5_b67 {
    u8 pad_0x0[0x30];
    UnkLiquidOwner_A5_b67* owner;
    u8 pad_0x38[0xbe0];
    UnkPathId_A5_b67 path;  // 0xc18
};

static inline void* ArgPtr_A5_b67(UnkReflValue* arg) {
    if (!arg->type) {
        void* null = nullptr;
        asm("" : "+r"(null));
        return null;
    }
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_710090396c(void*, char* obj, UnkReflValue* const* args) {
    auto* self = static_cast<UnkLiquidPool_A5_b67*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    const UnkPathId_A5_b67* value = static_cast<const UnkPathId_A5_b67*>(ArgPtr_A5_b67(args[0]));
    self->path = *value;
    if (self->owner) {
        if (void* object = self->owner->object) {
            if (value->data != &g_file_path_pool->empty) {
                ++reinterpret_cast<UnkPathData_A5_b67*>(value->data)->count;
                CModelUpdaterComponent_ReleaseModelAndApplyPath(object, reinterpret_cast<UnkPathData_A5_b67*>(value->data)->path, &g_empty_rnt_string);
            }
        }
    }
    return base::reflection::refl_EmptyValue();
}
