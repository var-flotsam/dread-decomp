// CBillboardComponent's unit (tools/tu_map.py, unit 1152): after the base component's step, caches the
// owner as the billboard character class it should be and creates the two billboards its paths name (a
// material for a ".bsmat" path, a texture otherwise).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkComponent.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::reflection::ReflectedObject;

struct UnkBillboardObject_ovb0113;
struct UnkWidgetArg;
using UnkBillboardSet_ovb0113 = base::global::CRntDictionary<u64, u64>;
UnkBillboardObject_ovb0113* fn_7100729eac(UnkBillboardSet_ovb0113* set, const UnkResKey* key,
                                          UnkBillboardObject_ovb0113** out, UnkWidgetArg* arg);

struct UnkBillboardCharClass_l726ff4 : ReflectedObject {
    u8 pad_0x8[0x60];
    CFilePathStrId path_a;  // 0x68
    CFilePathStrId path_b;  // 0x70
};

struct UnkBillboardComponent_l726ff4 {
    u8 pad_0x0[0x10];
    ReflectedObject* owner;  // 0x10
    u8 pad_0x18[0x28];
    UnkBillboardCharClass_l726ff4* char_class;  // 0x40
    u8 pad_0x48[0xd8];
    UnkBillboardObject_ovb0113* billboard_a;  // 0x120
    UnkBillboardObject_ovb0113* billboard_b;  // 0x128
};
static_assert(__builtin_offsetof(UnkBillboardComponent_l726ff4, billboard_a) == 0x120, "layout");

// Whether a path's text contains `text`, counting the read; never for the empty path.
static inline bool Contains(const CFilePathStrId& path, const char* text) {
    ++path.data->reads;
    if (path.data == &g_file_path_pool->empty) {
        // Keeps the empty path's case a branch of its own.
        asm volatile("" : : : "memory");
        return false;
    }
    return CRntString_Contains(&path.data->String(), text);
}

// CLEANUP(steering): barrier: keeps the empty path's case, which picks the texture type, a branch of its own
bool fn_7100726ff4(UnkBillboardComponent_l726ff4* self, void* arg) {
    bool result = fn_71010c41bc(reinterpret_cast<UnkBaseComponent*>(self), arg);

    ReflectedObject* owner = self->owner;
    self->char_class = owner && fn_710009d50c(owner->refl_GetDynamicClass(), fn_710072be34())
                           ? static_cast<UnkBillboardCharClass_l726ff4*>(owner)
                           : nullptr;

    // Each path names a billboard to create: none for an empty path or one that is not registered.
    if (self->char_class->path_a.data != &g_file_path_pool->empty) {
        UnkBillboardObject_ovb0113* billboard;  // set just before the creation
        UnkResKey key((Contains(self->char_class->path_a, ".bsmat") ? g_unk_716e453f78 : g_unk_716e4540f8).name,
                      self->char_class->path_a);
        UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, nullptr);
        if (found.type.data != &g_string_pool->empty && found.path.data != &g_file_path_pool->empty) {
            UnkRenderManager* manager = g_unk_7101d47300;
            billboard = nullptr;
            fn_7100729eac(reinterpret_cast<UnkBillboardSet_ovb0113*>(manager->field_0x218), &found, &billboard,
                          reinterpret_cast<UnkWidgetArg*>(&g_empty_str_id));
            fn_7100219ae0(manager, reinterpret_cast<UnkSceneNode*>(billboard), 0);
            self->billboard_a = billboard;
        }
    }
    if (self->char_class->path_b.data != &g_file_path_pool->empty) {
        UnkBillboardObject_ovb0113* billboard;  // set just before the creation
        UnkResKey key((Contains(self->char_class->path_b, ".bsmat") ? g_unk_716e453f78 : g_unk_716e4540f8).name,
                      self->char_class->path_b);
        UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, nullptr);
        if (found.type.data != &g_string_pool->empty && found.path.data != &g_file_path_pool->empty) {
            UnkRenderManager* manager = g_unk_7101d47300;
            billboard = nullptr;
            fn_7100729eac(reinterpret_cast<UnkBillboardSet_ovb0113*>(manager->field_0x218), &found, &billboard,
                          reinterpret_cast<UnkWidgetArg*>(&g_empty_str_id));
            fn_7100219ae0(manager, reinterpret_cast<UnkSceneNode*>(billboard), 0);
            self->billboard_b = billboard;
        }
    }
    return result;
}
