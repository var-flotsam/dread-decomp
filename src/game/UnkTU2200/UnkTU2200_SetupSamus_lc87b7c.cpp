// Unit 2200 (hint CCutSceneDef): sets a cutscene's frame step from its frame rate, refreshes it, then
// gives the first actor entry named "samus" with no id yet the game's samus id, skeleton and default
// animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;

struct UnkCutSceneActor {
    u8 pad_0x0[0x10];
    CStrId name;
    CStrId id;
    u8 pad_0x20[0x30];
    u64 skeleton;
    CStrId animation;
    u8 pad_0x60[0x40];
};
static_assert(sizeof(UnkCutSceneActor) == 0xa0, "UnkCutSceneActor size");

struct UnkCutSceneDef {
    u8 pad_0x0[0x58];
    s32 frame_rate;
    u8 pad_0x5c[0x34];
    UnkCutSceneActor* actors;
    u32 actor_count;
    u8 pad_0x9c[0x6c];
    f32 frame_step;
};
static_assert(__builtin_offsetof(UnkCutSceneDef, frame_step) == 0x108, "frame_step");

struct UnkCutSceneOwner_lc87958;
void fn_7100c87958(UnkCutSceneOwner_lc87958* self);

void fn_7100c87b7c(UnkCutSceneDef* def) {
    def->frame_step = 1.0f / (f32)def->frame_rate;
    fn_7100c87958(reinterpret_cast<UnkCutSceneOwner_lc87958*>(def));
    UnkCutSceneActor* end = def->actors + def->actor_count;
    for (UnkCutSceneActor* a = def->actors; a != end; ++a) {
        if (a->id.data != &g_string_pool->empty)
            continue;
        if (strlen(a->name.Text()) != 5 || strncmp(a->name.Text(), "samus", 5) != 0)
            continue;
        a->id = GameManagerIdTable().field_0x1f00;
        if (a->skeleton == (u64)-1)
            a->skeleton = StringCrc64("C01_Spine0_SKN", 14);
        if (a->animation == CStrId::Empty())
            a->animation.ReleaseAndTake(CStrId("relaxshot", true));
        return;
    }
}
