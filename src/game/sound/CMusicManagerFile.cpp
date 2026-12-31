// From unit 2637 of tools/tu_map.py (0x7100fd1c7c-0x7100fdeaa4, the music manager and
// sound::CMusicManager::CTunableMusicManager by reflection; the constructor is
// src/game/sound/CMusicManager.cpp): reading the music manager's reflected object from its file.
// The file reader's types repeat src/game/sound/UnkMusicPresets.cpp's (the same names and
// layouts); names and layouts are placeholders.
// Holds fn_7100fd51a0 and fn_7100fd6f74 (whether a music request is already playing).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "base/UnkStrIdPathPair.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU56.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicBlock_7100fd73a4.h"
#include "types.h"
#include "base/UnkStrPair.h"
#include "base/UnkFileReader.h"

// The id and path pair (base/UnkStrIdPathPair.h) the reader opens.

// The file read into memory and two words the opener sets (+0x38 is zero after a good read).

// This unit's parser callbacks, the file's path and the object read with its type.
extern UnkParseCallbacks g_unk_71729f08d0 __attribute__((visibility("hidden")));
extern base::global::CFilePathStrId g_unk_71729f08a8 __attribute__((visibility("hidden")));

// Parses the file into the target, starting from its last entry's node.
static inline void Parse(UnkFileReader* reader, UnkReadTarget* target) {
    UnkParseContext ctx(g_unk_71729f08d0, reader, target);
    UnkReadEntry* end = target->entries + target->count;
    fn_710000f750(&ctx, target->count ? end[-1].field_0x0->field_0x10 : nullptr);
}

// Reads the music manager's tunables from their file.
void fn_7100fd51a0() {
    UnkFileReader reader;
    {
        UnkStrPair_0x10 s;
        fn_710008d2ec(&s, &g_unk_71729f08a8);
        fn_710007be8c(&reader.file, 0x16, nullptr);
        reader.field_0x38 = 3;
        reader.field_0x3c = 2;
        bool opened;
        {
            base::global::CRntString mode("rb");
            opened = fn_710007c1ac(&reader, &s, &mode);
        }
        if (opened)
            fn_710000ccd8(&reader);
        fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&s));
    }
    UnkReadTarget target;
    {
        base::reflection::UnkReflValue value;
        value.data = nullptr;
        value.type = nullptr;
        value.alloc_flags = 2;
        fn_71000a18d4(&value, &g_unk_7172756e50, g_unk_7172757530, true);
        fn_71000f0568(&target, &value, 5);
        fn_71000a1c60(&value);
    }
    if (reader.file.position < reader.file.size && reader.field_0x38 == 0)
        Parse(&reader, &target);
    for (u64 i = 0; i < target.count; ++i) {
        UnkReadEntry& e = target.entries[i];
        if (e.ops) {
            e.ops->destroy(e.storage);
            e.ops = nullptr;
        }
    }
    fn_710007c0e4(&reader.file);
}

// ---- fn_7100fd6f74: whether a music request is already playing ----

using base::global::CRntString;
using base::global::CStrId;

// The manager's playing request `index` (read from the array each time).
static inline const UnkMusicBlock_7100fd73a4& Playing(const UnkMusicManager* self, u32 index) {
    return reinterpret_cast<const UnkMusicBlock_7100fd73a4*>(self->entries.data)[index];
}

// Whether `mask` has the bit of `channel`.
inline bool HasChannel_7100fd6f74(const u32& mask, u32 channel) {
    return (mask & (1u << channel)) != 0;
}

// Whether the music `name` stands for is already what plays (on the channels in `mask`).
bool fn_7100fd6f74(void* music, const CRntString* name, const u32* mask) {
    auto* self = static_cast<UnkMusicManager*>(music);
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
            if (request.field_0x28.data[0].field_0x0.data == &g_file_path_pool->empty ||
                !HasChannel_7100fd6f74(*mask, playing.field_0x0) ||
                playing.field_0x28.data[0].field_0x0.data != request.field_0x28.data[0].field_0x0.data)
                return false;
            result = true;
        }
    }
    return result;
}
