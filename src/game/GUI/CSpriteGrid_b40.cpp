// GUI::CSpriteGrid unit (tools/tu_map.py, the name from reflection): two reflected setters of the
// object at 8. One sets the file-path id at +0x198 (a counted copy); when it changes and the flag at
// +0x184 is clear, it sets the flag and runs the virtual at 0xa0. The other resolves a frame from the
// argument (fn_71011f8750; null when it has no type, INT_MAX for none), stores it at +0x1dc and
// passes it to fn_71001c39c8 on the model of the node at +0x190. Both return the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkSpriteNode.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkSpriteGrid_b40a3 {
    void** vtable;
    u8 pad_0x8[0x17c];
    bool dirty;  // 0x184
    u8 pad_0x185[0xb];
    UnkSpriteNode* node;  // 0x190
    CFilePathStrId path;  // 0x198
    u8 pad_0x1a0[0x3c];
    s32 frame;  // 0x1dc
};

UnkReflValue fn_71011fde48(void*, char* obj, UnkReflValue* const* args) {
    auto* target = static_cast<UnkSpriteGrid_b40a3*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    const CFilePathStrId* value = base::reflection::refl_ArgValue<CFilePathStrId>(args[0]);
    CFilePathStrId* path = &target->path;
    if (value->data != path->data) {
        StringPoolEntry* d = value->data;
        StringPool* pool = g_file_path_pool;
        if (d != &pool->empty)
            ++d->ref_count;
        if (path->data != &pool->empty) {
            --path->data->ref_count;
            if (path->data->ref_count == 0)
                StringPool_Release(pool, path->data);
        }
        path->data = d;
        if (!target->dirty) {
            target->dirty = true;
            reinterpret_cast<void (*)(UnkSpriteGrid_b40a3*)>(target->vtable[0xa0 / 8])(target);
        }
    }
    return base::reflection::refl_EmptyValue();
}

s32 fn_71011f8750(const base::global::CStrId& id);
void fn_71001c39c8(void* self, s32 frame);

static inline void* ArgPtr_b40a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71011fe48c(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    auto* target = static_cast<UnkSpriteGrid_b40a3*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    s32 frame = fn_71011f8750(*static_cast<const base::global::CStrId*>(ArgPtr_b40a3(a)));
    if (frame != 0x7fffffff) {
        UnkSpriteNode* node = target->node;
        target->frame = frame;
        if (node)
            fn_71001c39c8(node->model, frame);
    }
    return base::reflection::refl_EmptyValue();
}
