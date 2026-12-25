// Unit 2744 (gui/scripts/guimanager.lua): loads a render resource by path, keeps it and hands it to the
// frame source that reads its per-frame data.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "game/msapi/res/CRenderRes.h"
#include "types.h"

struct UnkFrameSource;
struct UnkFrameResource;
void fn_71001bcdf0(UnkFrameSource* self, UnkFrameResource* resource);

struct UnkFrameHolder {
    u8 pad_0x0[0x2];
    u8 flag;  // 0x2, passed to the resource lookup
    u8 pad_0x3[0x5];
    UnkResRef resource;  // 0x8
    u8 pad_0x10[0x8];
    u8 frames[0x8];  // 0x18, the frame source given the resource

    UnkFrameSource* Frames() { return reinterpret_cast<UnkFrameSource*>(frames); }
};

bool fn_71011bd500(UnkFrameHolder* self, const base::global::CFilePathStrId& path) {
    UnkResRef resource;
    u8 flag = self->flag;
    UnkResKey key(g_unk_716e4541f8.name, path);
    UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, nullptr);
    if (found.type.data == &g_string_pool->empty || found.path.data == &g_file_path_pool->empty)
        return false;
    resource = fn_71000ead80(g_unk_7101d472f8, &found, flag, nullptr);
    if (!resource.ptr)
        return false;
    self->resource = resource;
    fn_71001bcdf0(self->Frames(), reinterpret_cast<UnkFrameResource*>(self->resource.ptr));
    return true;
}
