// Unit 259 (the graphics system): loads the render resource of every shader binary ("<name>_nx.bshdat") in a list of
// files, keeps each under its name and hands it to the program registry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkResKey.h"
#include "base/core/CAsset.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU204.h"
#include "game/UnkTU57.h"
#include "game/msapi/res/CRenderRes.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

// The program registry (reached through the GOT; src/game_lo/fn_710014c790.cpp).
struct UnkRegistry_710014c790;
extern UnkRegistry_710014c790* unk_710b372d68;

bool CRntString_EndsWith(const base::global::CRntString* self, const char* suffix);
bool fn_710008de50(const CFilePathStrId* path, CFilePathStrId* dir, CStrId* name, CStrId* ext);
void fn_71001d7b64(base::global::CRntVector<u8>* vector, u32 capacity);

// A file of the list: the device path fn_710008dd5c joins, and the next file.
struct UnkFileNode_l1d2148 {
    CStrId device;        // 0x0
    CFilePathStrId path;  // 0x8
    UnkFileNode_l1d2148* next;  // 0x10
};

struct UnkFileList_l1d2148 {
    u8 pad_0x0[0x10];
    UnkFileNode_l1d2148* first;  // 0x10
};

// A string id that moves by taking the other's string, leaving that one empty.
struct UnkMovedId_l1d2148 {
    StringPoolEntry* data;

    explicit UnkMovedId_l1d2148(const CStrId& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkMovedId_l1d2148(UnkMovedId_l1d2148&& other) {
        data = other.data;
        other.data = &g_string_pool->empty;
    }
    ~UnkMovedId_l1d2148() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// A loaded shader resource and its name.
struct UnkNamedShader_l1d2148 {
    UnkMovedId_l1d2148 name;
    UnkResRef resource;

    UnkNamedShader_l1d2148(const CStrId& name_, const UnkResRef& resource_) : name(name_) { resource = resource_; }
    UnkNamedShader_l1d2148(UnkNamedShader_l1d2148&& other)
        : name(static_cast<UnkMovedId_l1d2148&&>(other.name)) {
        resource = other.resource;
    }
};

struct UnkGfx_l1d2148 {
    u8 pad_0x0[0x88];
    CRntVector<UnkNamedShader_l1d2148> shaders;  // 0x88
};

using UnkText_l1d2148 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// A string built from another's text.
struct UnkTextCopy_l1d2148 : UnkText_l1d2148 {
    explicit UnkTextCopy_l1d2148(const CRntString& text) { CRntString_Assign(Str(), &text); }
};

// The first characters of a text.
struct UnkTextPart_l1d2148 : UnkText_l1d2148 {
    UnkTextPart_l1d2148(const char* text, u32 length) { CRntString_AssignPrefix(Str(), text, length); }
};

// An id's string, counting the read.
static inline const CRntString& StringOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// Appends an element (the array grows out of line; no room even then hangs, as in the original).
static inline void Append(CRntVector<UnkNamedShader_l1d2148>& vector, UnkNamedShader_l1d2148&& value) {
    u32 n = vector.count;
    u32 capacity = vector.capacity;
    if (capacity <= n && vector.step != 0)
        capacity = (n / vector.step + 1) * vector.step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_71001d7b64(reinterpret_cast<CRntVector<u8>*>(&vector), capacity);
    new (&vector.data[vector.count]) UnkNamedShader_l1d2148(static_cast<UnkNamedShader_l1d2148&&>(value));
    ++vector.count;
}

// The resource if it is a render resource (msapi::res::CRenderRes), else null.
static inline base::core::CAsset* AsRenderRes(base::core::CAsset* res) {
    if (!res)
        return nullptr;
    const base::reflection::ReflectedObject* obj = reinterpret_cast<const base::reflection::ReflectedObject*>(res);
    return fn_710009d50c(obj->refl_GetDynamicClass(), fn_71001b122c()) ? res : nullptr;
}

void fn_71001d2148(UnkGfx_l1d2148* self, const UnkFileList_l1d2148* files) {
    for (const UnkFileNode_l1d2148* file = files->first; file; file = file->next) {
        CFilePathStrId dir;
        CStrId base;
        CStrId ext;
        fn_710008de50(reinterpret_cast<const CFilePathStrId*>(
                          &static_cast<const UnkPathId_ovb0109&>(
                              fn_710008dd5c(reinterpret_cast<const UnkDevicePath_ovb0109*>(file)))),
                      &dir, &base, &ext);

        UnkTextCopy_l1d2148 text(StringOf(base));
        CRntString_AppendCString(text.Str(), ".");
        CRntString_Append(text.Str(), &StringOf(ext));

        CStrId suffix("_nx.bshdat", true);
        if (CRntString_EndsWith(text.Str(), suffix.Text())) {
            u32 length = text.Str()->length - suffix.data->string.length;
            if (length == u32(-1))  // no length: the whole string
                length = text.Str()->length;
            CStrId name(*UnkTextPart_l1d2148(text.Str()->data, length).Str(), true);
            CFilePathStrId path = fn_7100169c74(name);
            UnkResKey key(g_unk_716e453ef8.name, path);
            UnkResRef resource = fn_71000ead80(g_unk_7101d472f8, &key, 1, nullptr);
            Append(self->shaders, UnkNamedShader_l1d2148(name, resource));
            fn_7100169d28(unk_710b372d68, name, AsRenderRes(resource.ptr));
        }
    }
}
