// sound::CMusicManager::CTunableMusicManager's unit: whether the music a name stands for is what the
// manager plays now, by the playing requests' names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

// A track of a request: its file and two words (0x18 bytes).
struct UnkMusicTrack_fd90d8 {
    CFilePathStrId path;
    u64 field_0x8;
    u64 field_0x10;
};

struct UnkMusicTracks_fd90d8 : base::global::CRntVector<UnkMusicTrack_fd90d8> {
    explicit UnkMusicTracks_fd90d8(u32 flags) : base::global::CRntVector<UnkMusicTrack_fd90d8>(flags) {}
    ~UnkMusicTracks_fd90d8() { Free(); }
};

// A music request (0x60 bytes) as this function fills it.
struct UnkMusicRequest_fd90d8 {
    u32 channel = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    f32 field_0xc = 0.0f;
    f32 field_0x10 = 0.0f;
    f32 field_0x14 = 1.0f;
    u8 field_0x18[6] = {};
    u16 field_0x1e = 0;
    u32 field_0x20 = 0;
    u8 field_0x24[2] = {};
    bool field_0x26 = true;
    UnkMusicTracks_fd90d8 files{0xf};  // 0x28
    void* field_0x50 = nullptr;
    CStrId name{"", true};  // 0x58
};
static_assert(sizeof(UnkMusicRequest_fd90d8) == 0x60, "UnkMusicRequest_fd90d8 layout");

// The manager's playing request `index` (read from the array each time).
static inline const UnkMusicRequest_fd90d8& Playing(const UnkMusicManager* self, u32 index) {
    return reinterpret_cast<const UnkMusicRequest_fd90d8*>(self->entries.data)[index];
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
    UnkMusicRequest_fd90d8 requests[2];
    {
        CStrId id(*name, true);
        fn_7100fd73a4(self, &id, reinterpret_cast<UnkMusicRequest*>(&requests[0]),
                      reinterpret_cast<UnkMusicRequest*>(&requests[1]));
    }
    if (requests[0].files.count == 0 && requests[1].files.count == 0)
        return false;
    bool result = false;
    for (u32 i = 0; i < 2; ++i) {
        const UnkMusicRequest_fd90d8& request = requests[i];
        const UnkMusicRequest_fd90d8& playing = Playing(self, i);
        if (request.name.data != g_empty_str_id.data && request.name.data == playing.name.data)
            return true;
        if (request.files.count != 0 && playing.files.count != 0) {
            if (!IsNamed(playing.name, *name))
                return false;
            result = true;
        }
    }
    return result;
}
