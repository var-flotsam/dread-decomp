// GUI::CScene3D: loads a camera animation resource by path, keeps it and hands it to the
// animation player that reads it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "game/msapi/res/CRenderRes.h"
#include "types.h"

struct UnkAnimPlayer;
struct UnkAnimResource;
void fn_71001b3fb8(UnkAnimPlayer* self, UnkAnimResource* resource);

bool fn_7100b74ce0(UnkResHolder2* self, const base::global::CFilePathStrId& path) {
    UnkResRef resource;
    u8 flag = self->flag;
    UnkResKey key(g_unk_716e454178.name, path);
    UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, nullptr);
    if (found.type.data == &g_string_pool->empty || found.path.data == &g_file_path_pool->empty)
        return false;
    resource = fn_71000ead80(g_unk_7101d472f8, &found, flag, nullptr);
    if (!resource.ptr)
        return false;
    self->first = resource;
    fn_71001b3fb8(reinterpret_cast<UnkAnimPlayer*>(self->notified),
                  reinterpret_cast<UnkAnimResource*>(self->first.ptr));
    return true;
}
