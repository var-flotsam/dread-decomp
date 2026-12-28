// msapi::material::SAlpha's unit (tools/tu_map.py unit 229): loads the render resource the source's
// name points at, keeps it, registers it with the program registry under its path and keeps the
// program the registry returns.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU204.h"
#include "game/UnkTU57.h"
#include "game/msapi/res/CRenderRes.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::FilePathStrIdBase;

// The program registry (reached through the GOT; src/game_lo/fn_710014c790.cpp).
struct UnkRegistry_710014c790;
extern UnkRegistry_710014c790* unk_710b372d68;

// Writes a resource key's path into a string (src/lifted/lifted_001.cpp).
char* fn_710001a838(char* p0, char* p1);

// What the material loads its resource from.
struct UnkShaderSource_l1a6b5c {
    u8 pad_0x0[0x10];
    CRntString name;  // 0x10
    u8 pad_0x40[0x4];
    u32 use_count;  // 0x44
};

struct UnkAlpha_l1a6b5c {
    u8 pad_0x0[0x20];
    UnkShaderSource_l1a6b5c* source;  // 0x20
    u8 pad_0x28[0x360];
    UnkResRef resource;  // 0x388
    void* program;       // 0x390
    CStrId program_name;  // 0x398
};
static_assert(__builtin_offsetof(UnkAlpha_l1a6b5c, program_name) == 0x398, "UnkAlpha_l1a6b5c layout");

// A file-path id built from a string, released as CFilePathStrId is.
struct UnkPathFromString_l1a6b5c : FilePathStrIdBase {
    explicit UnkPathFromString_l1a6b5c(const CRntString& str) { fn_710001a270(this, str, true); }
    ~UnkPathFromString_l1a6b5c() { Id().~CFilePathStrId(); }
    CFilePathStrId& Id() { return static_cast<CFilePathStrId&>(static_cast<FilePathStrIdBase&>(*this)); }
};

// An empty string built and destroyed out of line.
struct UnkEmptyString_l1a6b5c {
    alignas(8) u8 storage[sizeof(CRntString)];
    UnkEmptyString_l1a6b5c() { fn_710007e6c4(storage); }
    ~UnkEmptyString_l1a6b5c() { CRntString_Destroy(Str()); }
    CRntString* Str() { return reinterpret_cast<CRntString*>(storage); }
};

// UnkResRef's assignment with the other pointer read first.
static inline void Assign(UnkResRef* self, const UnkResRef& other) {
    base::core::CAsset* p = other.ptr;
    if (self->ptr != p) {
        if (p)
            ++p->ref_count;
        base::core::CAsset* old = self->ptr;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        self->ptr = p;
    }
}

struct UnkMaterial;

void fn_71001a6b5c(UnkMaterial* material) {
    UnkAlpha_l1a6b5c* self = reinterpret_cast<UnkAlpha_l1a6b5c*>(material);
    ++self->source->use_count;
    UnkResKey key(g_unk_716e453ef8.name, UnkPathFromString_l1a6b5c(self->source->name).Id());
    UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, nullptr);
    if (found.type.data == &g_string_pool->empty || found.path.data == &g_file_path_pool->empty)
        return;
    Assign(&self->resource, fn_71000ead80(g_unk_7101d472f8, &found, 1, nullptr));
    UnkEmptyString_l1a6b5c path;
    fn_710001a838(reinterpret_cast<char*>(&found), reinterpret_cast<char*>(path.Str()));
    {
        CStrId name(*path.Str(), true);
        self->program_name.ReleaseAndTake(name);
    }
    fn_7100169d28(unk_710b372d68, self->program_name, self->resource.ptr);
    self->program = fn_7100169be4(unk_710b372d68, &self->program_name);
}
