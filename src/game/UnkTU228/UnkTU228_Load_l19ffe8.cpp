// Unit 228: builds the decal resource for a path (the resource type's extension is added when the path has none),
// or for the error path when there is no such resource and `use_error` is set; null when neither is registered.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU228.h"
#include "game/operator_new.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkMaterial_l1a5d20;
struct UnkUnit229Object;
struct UnkUnit229Resource;
void fn_71001a5d20(UnkMaterial_l1a5d20* self);
void fn_71001a65b8(UnkUnit229Object* self, UnkUnit229Resource* resource);

extern CFilePathStrId g_unk_716e352758 __attribute__((visibility("hidden")));  // the error path

// UnkResKey as the lookup keeps one: its parts can be replaced.
struct UnkResKeySlot_l19ffe8 {
    CStrId type;
    CFilePathStrId path;

    UnkResKeySlot_l19ffe8(const CStrId& t, const CFilePathStrId& p) : type(t), path(p) {}

    const UnkResKey* Key() const { return reinterpret_cast<const UnkResKey*>(this); }
    bool IsValid() const { return type.data != &g_string_pool->empty && path.data != &g_file_path_pool->empty; }
    // Takes a lookup's result, leaving it empty.
    void Take(UnkResKey&& found) {
        type.ReleaseAndTake(found.type);
        path = static_cast<CFilePathStrId&&>(reinterpret_cast<CFilePathStrId&>(found.path));
    }
};
static_assert(sizeof(UnkResKeySlot_l19ffe8) == sizeof(UnkResKey), "UnkResKeySlot_l19ffe8 layout");

struct UnkDecalSourceBase_l19ffe8 {
    virtual void vf_0x0();
    u8 pad_0x8[0x18];
};
struct UnkDecalSourceUser_l19ffe8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual s32 vf_0x20();
};
struct UnkDecalSource_l19ffe8 : UnkDecalSourceBase_l19ffe8, UnkDecalSourceUser_l19ffe8 {};

struct UnkDecalMaterial_l19ffe8 {
    u8 pad_0x0[0x390];
    UnkDecalSource_l19ffe8* source;  // 0x390
};

struct UnkDecalMgr_l19ffe8 {
    u8 pad_0x0[0x48];
    u8 pool[0x50];  // 0x48
    u64 free;       // 0x98, blocks left in the pool
    u8 pad_0xa0[0x1c];
    s32 field_0xbc;
    s32 in_use;  // 0xc0

    // A new resource from the pool; null when it has no block left.
    UnkDecalMaterial_l19ffe8* Create() {
        void* block = nullptr;
        if (free != 0) {
            --free;
            block = BlockFreeList_Pop(reinterpret_cast<UnkVoicePool_b56*>(pool));
        }
        if (block)
            fn_71001a5d20(static_cast<UnkMaterial_l1a5d20*>(block));
        return static_cast<UnkDecalMaterial_l19ffe8*>(block);
    }
};
static_assert(__builtin_offsetof(UnkDecalMgr_l19ffe8, in_use) == 0xc0, "UnkDecalMgr_l19ffe8 layout");

// The path id a string's text gives.
struct UnkPathId_l19ffe8 : base::global::FilePathStrIdBase {
    explicit UnkPathId_l19ffe8(const CRntString& text) { fn_710001a270(this, text, true); }
    ~UnkPathId_l19ffe8() { reinterpret_cast<CFilePathStrId*>(this)->~CFilePathStrId(); }

    const CFilePathStrId& Id() const { return reinterpret_cast<const CFilePathStrId&>(*this); }
};

// An id's string, counting the read.
template <class Id>
static inline const CRntString& StringOf(const Id& id) {
    ++id.data->reads;
    return id.data->string;
}

// A copy of a string on 0x80 bytes of inline storage.
struct UnkFileName_l19ffe8 : UnkBufferString<0x80, g_unk_7101a1b750> {
    explicit UnkFileName_l19ffe8(const CRntString& text) { CRntString_Assign(Str(), &text); }
};

UnkDecalResource* fn_710019ffe8(UnkDecalResourceMgr* mgr_, const CFilePathStrId* path, bool use_error) {
    UnkDecalMgr_l19ffe8* mgr = reinterpret_cast<UnkDecalMgr_l19ffe8*>(mgr_);
    UnkResKeySlot_l19ffe8 key(CStrId::Empty(), CFilePathStrId::Empty());
    key.type = g_unk_716e453f78.name;

    const char* extension = StringOf(g_unk_716e453f78.extensions.data[0]).data;
    const CRntString& name = StringOf(*path);
    if (path->data != &g_file_path_pool->empty && CRntString_Contains(&name, extension)) {
        key.path = *path;
    } else if (path->data != &g_file_path_pool->empty) {
        UnkFileName_l19ffe8 file(StringOf(*path));
        CRntString_Append(file.Str(), &StringOf(g_unk_716e453f78.extensions.data[0]));
        UnkResKey wanted(g_unk_716e453f78.name, UnkPathId_l19ffe8(*file.Str()).Id());
        key.Take(fn_71000ea448(g_unk_7101d472f8, &wanted, nullptr));
    }

    if (!key.IsValid() && use_error) {
        UnkResKey wanted(g_unk_716e453f78.name, g_unk_716e352758);
        key.Take(fn_71000ea448(g_unk_7101d472f8, &wanted, nullptr));
    }
    if (!key.IsValid())
        return nullptr;

    UnkResRef resource = fn_71000ead80(g_unk_7101d472f8, key.Key(), 1, nullptr);
    UnkDecalMaterial_l19ffe8* material = nullptr;
    if (resource.ptr) {
        material = mgr->Create();
        fn_71001a65b8(reinterpret_cast<UnkUnit229Object*>(material),
                      reinterpret_cast<UnkUnit229Resource*>(resource.ptr));
    }
    if (material->source->vf_0x20() == 1)
        mgr->field_0xbc++;
    mgr->in_use++;
    return reinterpret_cast<UnkDecalResource*>(material);
}
