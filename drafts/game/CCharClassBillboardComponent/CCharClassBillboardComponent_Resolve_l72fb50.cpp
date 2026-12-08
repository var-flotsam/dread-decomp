// CCharClassBillboardComponent's unit (tools/tu_map.py unit 1154): resolves a billboard's path into a
// billboard object (a material for ".bsmat" paths, a texture otherwise) and puts it on the render layer.
// Names and layouts are placeholders.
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

void fn_710072fb50(UnkNoArg, UnkBillboardResource_l72f844** out, const CFilePathStrId* path) {
    UnkBillboardObject_ovb0113* object;
    const CRntString& text = PathString(*path);
    bool material = path->data != &g_file_path_pool->empty && CRntString_Contains(&text, ".bsmat");
    UnkResKey key(material ? g_unk_716e453f78.name : g_unk_716e4540f8.name, *path);
    UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, nullptr);
    UnkRenderManager* manager = g_unk_7101d47300;
    object = nullptr;
    fn_7100729eac(reinterpret_cast<UnkBillboardSet_ovb0113*>(manager->field_0x218), &found, &object,
                  reinterpret_cast<UnkWidgetArg*>(&g_empty_str_id));
    fn_7100219ae0(manager, reinterpret_cast<UnkSceneNode*>(object), 0);
    *out = reinterpret_cast<UnkBillboardResource_l72f844*>(object);
}
