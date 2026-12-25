// Unit 2525 (base::reflection hint): the environment manager starts the music of a resource, unless the
// in-game state asks otherwise, and remembers it and its id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkMusicMode.h"
#include "game/UnkTU2553.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkMusicDef_fd95c4;
bool fn_7100fd95c4(f32 a, f32 b, void* music, UnkMusicDef_fd95c4* def, u32 channel, const UnkMusicMode* mode, u32 e,
                   u32 f, void* g);

// The same function taking the mode by value: a caller passes the address of a copy.
using UnkPlayMusicFn_d854 = bool (*)(f32, f32, void*, UnkMusicDef_fd95c4*, u32, UnkMask, u32, u32, void*);

struct UnkMusicEntry_d854 {
    u8 pad_0x0[8];
    CStrId id;  // 0x8
    f32 field_0x10;
    f32 field_0x14;
    u32 field_0x18;
    u8 pad_0x1c[4];
};

static_assert(sizeof(UnkMusicEntry_d854) == 0x20, "UnkMusicEntry_d854 layout");

// A position in the entries.
struct UnkMusicEntryIter_d854 {
    UnkMusicEntry_d854* entry;

    UnkMusicEntry_d854& operator*() const { return *entry; }
    UnkMusicEntry_d854* operator->() const { return entry; }
    UnkMusicEntryIter_d854& operator++() {
        ++entry;
        return *this;
    }
    bool operator==(const UnkMusicEntryIter_d854& other) const { return entry == other.entry; }
    bool operator!=(const UnkMusicEntryIter_d854& other) const { return entry != other.entry; }
};

// The entries of a resource, one per resource it can follow.
struct UnkMusicEntries_d854 {
    UnkMusicEntry_d854* data;
    u32 count;

    UnkMusicEntryIter_d854 begin() const { return {data}; }
    UnkMusicEntryIter_d854 end() const { return {data + count}; }
};

struct UnkMusicRes_d854 {
    CStrId id;  // 0x0
    u8 def[0x30];  // 0x8: the music's definition (fn_7100fd95c4)
    u32 bit;  // 0x38
    u32 pad_0x3c;
    UnkMusicEntries_d854 entries;  // 0x40
};
static_assert(__builtin_offsetof(UnkMusicRes_d854, entries) == 0x40, "UnkMusicRes_d854 layout");

struct UnkEnvMgr_d854 {
    u8 pad_0x0[0x488];
    CStrId current;  // 0x488
    UnkMusicRes_d854* music;  // 0x490
};

struct UnkInGame_d854 {
    u8 pad_0x0[0x260];
    u32 field_0x260;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100d8d854(UnkUnit2525_b51* manager, void* resource) {
    UnkEnvMgr_d854* self = reinterpret_cast<UnkEnvMgr_d854*>(manager);
    UnkMusicRes_d854* music = static_cast<UnkMusicRes_d854*>(resource);

    if (void* state = fn_7100deab70(g_unk_7101d47310, CRntString("INGAME"))) {
        if (static_cast<UnkInGame_d854*>(state)->field_0x260)
            return;
    }

    u32 mode = base::reflection::refl_GetZeroValue<0x717274f508>();
    f32 second = -1.0f;
    f32 first = -1.0f;
    u32 c = 0;
    if (music && self->music) {
        mode = 1u << self->music->bit;
        const base::global::StringPoolEntry* id = self->music->id.data;
        UnkMusicEntryIter_d854 it =
            std::find_if(music->entries.begin(), music->entries.end(),
                         [id](const UnkMusicEntry_d854& entry) { return entry.id.data->Key() == id->Key(); });
        if (music->entries.end() != it && it.entry) {
            second = it->field_0x10;
            first = it->field_0x14;
            c = it->field_0x18;
        }
    }

    void* mgr = g_unk_71726bc560;
    if (!mgr) {
        mgr = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(mgr);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(mgr);
    }
    if (!music)
        fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(mgr), UnkMask(2), UnkMask(4), -1.0f);
    else
        reinterpret_cast<UnkPlayMusicFn_d854>(&fn_7100fd95c4)(
            first, second, mgr, reinterpret_cast<UnkMusicDef_fd95c4*>(music->def), 2, UnkMask(mode), c, 0, nullptr);

    self->music = music;
    self->current = music ? music->id : g_empty_str_id;
}
