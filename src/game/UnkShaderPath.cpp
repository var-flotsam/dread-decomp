// A unit of the shader loading code (tools/tu_map.py: unit 204): the path of a shader binary,
// "system/shd/<name>_nx.bshdat", as a file-path id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/UnkTU204.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

namespace {

const char* CStr(const CStrId& id) {
    ++id.data->reads;
    const char* str = id.data->string.data;
    return str ? str : "";
}

}  // namespace

CFilePathStrId fn_7100169c74(const CStrId& name) {
    char path[0x400];
    strcpy(path, "system/shd/");
    strcat(path, CStr(name));
    strcat(path, "_nx.bshdat");
    return CFilePathStrId(path, true);
}
