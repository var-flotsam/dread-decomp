// CCharClassBillboardComponent's unit (tools/tu_map.py unit 1154): resolves a billboard's path into a
// billboard object (a material for ".bsmat" paths, a texture otherwise) and puts it on the render layer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkBillboardResource_l72f844;
struct UnkBillboardObject_ovb0113;
struct UnkWidgetArg;
using UnkBillboardSet_ovb0113 = base::global::CRntDictionary<u64, u64>;

UnkBillboardObject_ovb0113* fn_7100729eac(UnkBillboardSet_ovb0113* set, const UnkResKey* key,
                                          UnkBillboardObject_ovb0113** out, UnkWidgetArg* arg);

// The path's string, counting the read.
static inline const CRntString& PathString(const CFilePathStrId& path) {
    ++path.data->reads;
    return path.data->string;
}

// A counted copy of the name of what a billboard's path names: a material when it is a ".bsmat" file, else a
// texture.
struct UnkBillboardTypeId_l72fb50 {
    StringPoolEntry* data;

    explicit UnkBillboardTypeId_l72fb50(const CFilePathStrId& path) {
        const CRntString& text = PathString(path);
        if (path.data == &g_file_path_pool->empty)
            data = g_unk_716e4540f8.name.data;
        else
            data = !CRntString_Contains(&text, ".bsmat") ? g_unk_716e4540f8.name.data : g_unk_716e453f78.name.data;
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkBillboardTypeId_l72fb50() { reinterpret_cast<CStrId*>(this)->~CStrId(); }
};

// An UnkResKey whose type name is picked by the path.
struct UnkBillboardKey_l72fb50 {
    UnkBillboardTypeId_l72fb50 type;
    UnkResPathId path;

    explicit UnkBillboardKey_l72fb50(const CFilePathStrId& p) : type(p), path(p) {}
};

void fn_710072fb50(UnkNoArg, UnkBillboardResource_l72f844** out, const CFilePathStrId* path) {
    UnkBillboardObject_ovb0113* object;
    UnkBillboardKey_l72fb50 key(*path);
    UnkResKey found = fn_71000ea448(g_unk_7101d472f8, reinterpret_cast<const UnkResKey*>(&key), nullptr);
    UnkRenderManager* manager = g_unk_7101d47300;
    object = nullptr;
    fn_7100729eac(reinterpret_cast<UnkBillboardSet_ovb0113*>(manager->field_0x218), &found, &object,
                  reinterpret_cast<UnkWidgetArg*>(&g_empty_str_id));
    fn_7100219ae0(manager, reinterpret_cast<UnkSceneNode*>(object), 0);
    *out = reinterpret_cast<UnkBillboardResource_l72f844*>(object);
}
