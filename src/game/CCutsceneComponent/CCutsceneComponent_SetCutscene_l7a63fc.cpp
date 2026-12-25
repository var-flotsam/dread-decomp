// CCutsceneComponent's unit (tools/tu_map.py unit 1208): sets the cutscene's name. A loaded scene of
// the old name is unloaded and dropped, then the path "cutscenes/<name>/<name>.bmscu" is rebuilt.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "types.h"

#include <stdio.h>

using base::global::CFilePathStrId;
using base::global::CStrId;

// The loaded scene: shared between threads, so its count is changed atomically.
struct UnkCutsceneScene_l7a63fc : base::RefCounted {
    u8 pad_0x10[0x300];
    base::UnkStrIdMemberOf<g_file_path_pool> path;  // 0x310

    bool IsAlive() { return __atomic_load_n(&ref_count, __ATOMIC_SEQ_CST) != 0; }
};
static_assert(__builtin_offsetof(UnkCutsceneScene_l7a63fc, path) == 0x310, "layout");

struct UnkSceneRef_l7a63fc {
    UnkCutsceneScene_l7a63fc* ptr;

    void Reset() {
        if (UnkCutsceneScene_l7a63fc* p = ptr) {
            __atomic_fetch_sub(&p->ref_count, 1, __ATOMIC_SEQ_CST);
            if (__atomic_load_n(&p->ref_count, __ATOMIC_SEQ_CST) == 0)
                p->Delete();
            ptr = nullptr;
        }
    }
};

struct UnkCutsceneComponent_l7a63fc {
    u8 pad_0x0[0x60];
    u32 field_0x60;
    u8 pad_0x64[0xe4];
    CStrId name;          // 0x148
    CFilePathStrId path;  // 0x150
    u8 pad_0x158[0x90];
    base::math::CVector3D field_0x1e8;
    u8 pad_0x1f4[0xc];
    UnkSceneRef_l7a63fc scene;  // 0x200
};
static_assert(__builtin_offsetof(UnkCutsceneComponent_l7a63fc, name) == 0x148, "layout");
static_assert(__builtin_offsetof(UnkCutsceneComponent_l7a63fc, field_0x1e8) == 0x1e8, "layout");
static_assert(__builtin_offsetof(UnkCutsceneComponent_l7a63fc, scene) == 0x200, "layout");

void fn_71007a63fc(UnkCutsceneComponent_l7a63fc* self, const CStrId* name) {
    if (*name == self->name)
        return;

    if (!(self->name == g_empty_str_id) && self->scene.ptr && self->scene.ptr->IsAlive()) {
        fn_710119a110(g_unk_7101d47330, &self->scene.ptr->path);
        self->scene.Reset();
    }
    self->scene.Reset();
    self->field_0x60 = 0;
    const base::math::CVector3D& zero = g_unk_710164779c;
    self->field_0x1e8.x = zero.x;
    self->field_0x1e8.y = zero.y;
    self->field_0x1e8.z = zero.z;
    self->path.~CFilePathStrId();

    self->name = *name;
    char buffer[0x200];
    sprintf(buffer, "cutscenes/%s/%s.bmscu", self->name.Text(), self->name.Text());
    self->path = CFilePathStrId(base::global::StrIdInline(), buffer, true);
}
