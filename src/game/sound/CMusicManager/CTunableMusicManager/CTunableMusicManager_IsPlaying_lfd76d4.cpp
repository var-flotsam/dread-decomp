// sound::CMusicManager::CTunableMusicManager's unit: whether the music a name stands for is what the
// manager plays now, by the playing requests' names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicBlock_7100fd73a4.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The manager's playing request `index` (read from the array each time).
static inline const UnkMusicBlock_7100fd73a4& Playing(const UnkMusicManager* self, u32 index) {
    return reinterpret_cast<const UnkMusicBlock_7100fd73a4*>(self->entries.data)[index];
}

// Whether an id's text is `name` (its key compared; the text read is counted).
static inline bool IsNamed(const CStrId& id, const CRntString& name) {
    if (id.data == &g_string_pool->empty)
        return false;
    id.Text();
    return id.data->Key() == static_cast<u64>(name.key);
}

bool fn_7100fd76d4(void* manager, const CRntString* name) {
    auto* self = static_cast<UnkMusicManager*>(manager);
    UnkMusicBlock_7100fd73a4 requests[2];
    {
        CStrId id(*name, true);
        fn_7100fd73a4(self, &id, reinterpret_cast<UnkMusicRequest*>(&requests[0]),
                      reinterpret_cast<UnkMusicRequest*>(&requests[1]));
    }
    if (requests[0].field_0x28.count == 0 && requests[1].field_0x28.count == 0)
        return false;
    bool result = false;
    for (u32 i = 0; i < 2; ++i) {
        const UnkMusicBlock_7100fd73a4& request = requests[i];
        const UnkMusicBlock_7100fd73a4& playing = Playing(self, i);
        if (request.field_0x58.data != g_empty_str_id.data && request.field_0x58.data == playing.field_0x58.data)
            return true;
        if (request.field_0x28.count != 0 && playing.field_0x28.count != 0) {
            if (!IsNamed(playing.field_0x58, *name))
                return false;
            result = true;
        }
    }
    return result;
}
