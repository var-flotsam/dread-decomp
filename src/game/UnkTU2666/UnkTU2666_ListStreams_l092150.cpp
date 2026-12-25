// Unit 2666 (lua_bind): a script binding that returns the streamed sounds the sound system has, one name after the
// other with a '|' between them. It lists the files under "rom:sounds/streams" through the file registry
// (g_unk_7101d4b5a0, created on first use) and asks the sound system about each stream file's name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/UnkTunableLine.h"
#include "base/UnkVtableList.h"
#include "base/animation/CAnimationResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "game/UnkTU112.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU315.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::snd::UnkSoundSystemATK;

struct lua_State;

bool fn_7100100170(UnkSoundSystemATK* self, const char* name);

// A listed file: its id and its path.
struct UnkStreamFile_l092150 {
    CStrId id;
    CFilePathStrId path;
    UnkStreamFile_l092150* next;  // 0x10
};

struct UnkStreamFiles_l092150 : base::UnkVtableList<UnkStreamFile_l092150> {
    UnkStreamFiles_l092150() {
        vtable = reinterpret_cast<char*>(g_unk_7101a202e0) + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkStreamFiles_l092150() {
        vtable = reinterpret_cast<char*>(g_unk_7101a202e0) + 0x10;
        for (UnkStreamFile_l092150* file = head; file;) {
            UnkStreamFile_l092150* next = file->next;
            fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(file));
            allocator->Free(file);
            file = next;
        }
    }
};

struct UnkRegistryVtable_l092150 {
    void* slots[12];
    // Appends the files below `path` to `files` (0x60).
    void (*list_files)(UnkRegistry_0x70* self, const UnkStrPair_0x10* path, bool a, bool b, bool c,
                       UnkStreamFiles_l092150* files);
};

static inline UnkRegistry_0x70* Registry_l092150() {
    UnkRegistry_0x70* registry = g_unk_7101d4b5a0;
    if (!registry) {
        registry = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(registry);
        g_unk_7101d4b5a0 = registry;
    }
    return registry;
}

// Whether the path's text contains `text`, counting the read; never for the empty path.
static inline bool Contains(const CFilePathStrId& path, const char* text) {
    ++path.data->reads;
    if (path.data == &g_file_path_pool->empty)
        return false;
    return CRntString_Contains(&path.data->String(), text);
}

// The path's text, counting the read.
static inline const CRntString* Text(const CFilePathStrId& path) {
    ++path.data->reads;
    return &path.data->String();
}

// The sound manager and, behind its virtual table, its part that knows the loaded files.
struct UnkSoundManager_l092150 {
    void** vtable;
    u64 system[1];
};
static inline UnkSoundSystemATK* SoundSystem() {
    return reinterpret_cast<UnkSoundSystemATK*>(reinterpret_cast<UnkSoundManager_l092150*>(g_unk_7101d4d820)->system);
}

s32 fn_7101092150(lua_State* L) {
    UnkStreamFiles_l092150 files;
    {
        UnkRegistry_0x70* registry = Registry_l092150();
        UnkStrPair_0x10 folder;
        fn_710008d680(&folder, "rom:sounds/streams");
        static_cast<UnkRegistryVtable_l092150*>(registry->vtable)
            ->list_files(registry, &folder, true, false, true, &files);
        fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&folder));
    }

    UnkTunableLine names;
    for (const UnkStreamFile_l092150* file = files.head; file; file = file->next) {
        if (!Contains(file->path, ".dspadpcm.bfstm"))
            continue;
        const UnkTunableLine name = ReplaceAllSubstrings(
            ReplaceAllSubstrings(ReplaceAllSubstrings(ReplaceAllSubstrings(Text(file->path), ".dspadpcm.bfstm", ".wav")
                                                          .Str(),
                                                      "sounds/", g_empty_text)
                                     .Str(),
                                 "streams/", "streams/music/")
                .Str(),
            "rom:/", g_empty_text);
        if (fn_7100100170(SoundSystem(), name.Data())) {
            CRntString_Append(names.Str(), name.Str());
            CRntString_AppendCString(names.Str(), "|");
        }
    }
    // Drops the last separator.
    if (names.Length() != 0) {
        const u32 length = names.Length() - 1;
        names = UnkTunableLine(names.Data(), length);
    }
    return fn_71010c0b40(L, "s", names.CStr());
}
