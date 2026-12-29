// CCharClassStopAudioPresetEvent's unit (tools/tu_map.py unit 1870): fn_7100be4760 runs the event on an
// actor. Unless the event's preset ids (+0x18, with the resource they resolve to) are both set, they
// are resolved from the preset name (+0x10) as "audiopreset:system/snd/presets/<name>" (fn_710007f050,
// built into ids by fn_710001f074, assigned by fn_71000267f8). With both ids set, the preset is
// stopped on the actor (fn_7100d7c548) with the event's two times (+0x30, +0x34).
// fn_7100be45dc sets the preset name and resolves the ids from it the same way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPathIdsFromText.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkActor.h"
#include "game/UnkStrIdText_b40a3.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU57.h"
#include "types.h"

struct UnkStopAudioPresetEvent_ovb0134 {
    u8 pad_0x0[0x10];
    base::UnkStrIdMemberOf<g_string_pool> name;  // 0x10
    UnkStrIdText_b40a3* Name() const { return reinterpret_cast<UnkStrIdText_b40a3*>(name.data); }
    base::core::CAssetLink preset;   // 0x18
    f32 fade_out;                  // 0x30
    f32 delay;                     // 0x34
};

struct UnkActorRef_ovb0134_be45dc {
    UnkActor* actor;
};

static inline bool IsSet(const base::core::CAssetLink* preset) {
    return preset->ids.id.data != &g_string_pool->empty && preset->ids.path.data != &g_file_path_pool->empty;
}

// Resolves the preset ids from the name.
__attribute__((always_inline)) static inline void Resolve(UnkStopAudioPresetEvent_ovb0134* self,
                                                          base::core::CAssetLink* preset, UnkStrIdText_b40a3* name) {
    ++name->field_0x44;
    fn_71000267f8(preset,
                  UnkPathIdsFromText(CRntString_ConcatCStringFirst("audiopreset:system/snd/presets/", &self->Name()->str)).ids);
}

// Sets the preset name and resolves the ids from it.
void fn_7100be45dc(UnkStopAudioPresetEvent_ovb0134* self, const base::UnkStrIdMemberOf<g_string_pool>* name) {
    base::core::CAssetLink* preset = &self->preset;
    self->name = *name;
    if (self->Name() != reinterpret_cast<UnkStrIdText_b40a3*>(&g_string_pool->empty))
        Resolve(self, preset, self->Name());
}

void fn_7100be4760(UnkStopAudioPresetEvent_ovb0134* self, UnkActorRef_ovb0134_be45dc* ref) {
    base::core::CAssetLink* preset = &self->preset;
    if (!IsSet(preset)) {
        if (self->Name() != reinterpret_cast<UnkStrIdText_b40a3*>(&g_string_pool->empty))
            Resolve(self, preset, self->Name());
    }
    if (IsSet(preset))
        fn_7100d7c548(ref->actor, &preset->ids, self->fade_out, self->delay);
}
