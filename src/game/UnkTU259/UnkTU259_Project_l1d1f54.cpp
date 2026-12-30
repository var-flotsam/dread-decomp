// Unit 259: projects a position to pixels of a viewport, whose size takes the resolution scale first when asked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "engine/UnkGfxResolutionScale.h"
#include "game/UnkTU259.h"
#include "game/UnkViewport_l1bb1cc.h"
#include "types.h"

using base::math::Vector3;

struct UnkCamera_l1bb1cc;
void fn_71001bb1cc(const UnkCamera_l1bb1cc* self, const UnkViewport_l1bb1cc* viewport, const Vector3* pos,
                   s32* out_x, s32* out_y);

struct UnkFullViewport_l1d1f54 : UnkViewport_l1bb1cc {
    u32 field_0x10;
    u32 field_0x14;

    UnkFullViewport_l1d1f54(const UnkFullViewport_l1d1f54& other) {
        x = other.x;
        y = other.y;
        width = other.width;
        height = other.height;
        field_0x10 = other.field_0x10;
        field_0x14 = other.field_0x14;
    }
};

void fn_71001d1f54(UnkGlobal_710b372a98* self, const UnkCamera_l1bb1cc* camera,
                   const UnkFullViewport_l1d1f54* viewport, const Vector3* pos, s32* out_x, s32* out_y, bool scaled) {
    UnkFullViewport_l1d1f54 used(*viewport);
    if (scaled) {
        const f32 width = used.width;
        const f32 scale = g_unk_7101a1e75c.x;
        used.width = (u32)(scale * width);
        used.height = (u32)(scale * used.height);
    }
    fn_71001bb1cc(camera, &used, pos, out_x, out_y);
}
