// CModelUpdaterComponent's unit: loads the updater's model from a file path. The model already shown is dropped
// (unless the owner keeps it), the path is remembered, the model is created on the render manager's layer (under
// asset paths with another base path when one is given) and takes the owner's scale, its visibility and a bone's
// height. Returns whether a model was made.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "base/core/AssetPathTable.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CActorComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CSceneComponent.h"
#include "game/CSpittailMagmaBallMovementComponent.h"
#include "game/GetScaledBoneChainMatrixById.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkModel.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU127.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2572.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::core::AssetPathTable;
using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::FilePathStrIdBase;
using base::global::StringPool;

struct UnkBoneOwner;
struct UnkQueueOwner_b47;
void fn_71000ea3e8(UnkQueueOwner_b47* self);
void fn_71000ea374(UnkQueueOwner_b47* self, void* value);
UnkModel* fn_7100ecaa8c(UnkResourceCache_ca4ec* self, const CFilePathStrId* path);

// The scale of a model without an owner.
__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_710164d0a4;

// The resource registry as far as its current asset paths.
struct UnkResRegistry_l171a08 {
    u8 pad_0x0[0x118];
    AssetPathTable paths;  // 0x118
};

struct UnkModelOwner_l171a08 {
    u8 pad_0x0[0x94];
    base::math::Vector3 scale;  // 0x94
    u8 pad_0xa0[0x300];
    u32 keeps_model;  // 0x3a0
};

struct UnkModelUpdater_l171a08 {
    u8 pad_0x0[0x30];
    UnkModelOwner_l171a08* owner;  // 0x30
    u8 pad_0x38[0x8];
    s32 layer;                     // 0x40
    CFilePathStrId loaded_path;    // 0x48
    UnkModel* model;               // 0x50
    u8 pad_0x58[0x8];
    f32 height;  // 0x60

    const base::math::Vector3& Scale() const { return *(owner ? &owner->scale : &g_unk_710164d0a4); }
};
static_assert(__builtin_offsetof(UnkModelUpdater_l171a08, height) == 0x60, "UnkModelUpdater_l171a08 layout");

// The cache of loaded models, created on first use.
static inline UnkResourceCache_ca4ec* ModelCache() {
    UnkResourceCache_ca4ec* cache = g_unk_71727bed88;
    if (!cache) {
        cache = static_cast<UnkResourceCache_ca4ec*>(AllocateObject(0xd8, 0x3f));
        fn_7100eca4ec(cache);
        g_unk_71727bed88 = cache;
    }
    return cache;
}

namespace {

// A file path id built from a string.
struct UnkBuiltPath_l171a08 {
    FilePathStrIdBase id;

    explicit UnkBuiltPath_l171a08(const CRntString& str) { fn_710001a270(&id, str, true); }
    ~UnkBuiltPath_l171a08() {
        if (StringPool* pool = g_file_path_pool) {
            if (id.data && id.data != &pool->empty && --id.data->ref_count == 0) {
                StringPool_Release(pool, id.data);
                pool = g_file_path_pool;
            }
            id.data = &pool->empty;
        }
    }
    const CFilePathStrId& Path() const { return static_cast<const CFilePathStrId&>(id); }
};

// A copy of the asset paths, built out of line and torn down here.
struct UnkPathTableCopy_l171a08 {
    alignas(8) u8 storage[sizeof(AssetPathTable)];

    AssetPathTable* Get() { return reinterpret_cast<AssetPathTable*>(storage); }
    explicit UnkPathTableCopy_l171a08(const AssetPathTable& other) { fn_7100016cfc(Get(), &other); }
    ~UnkPathTableCopy_l171a08() {
        AssetPathTable* table = Get();
        table->base_path.~CFilePathStrId();
        if (table->types.keys) {
            for (u64 i = 0; i < table->types.count; ++i)
                table->types.keys[i].~CStrId();
        }
        if (table->types.values) {
            for (u64 i = 0; i < table->types.count; ++i)
                fn_7100017ce8(&table->types.values[i]);
        }
        table->types.count = 0;
        if (table->types.keys)
            table->types.allocator->Free(table->types.keys);
        if (table->types.values)
            table->types.allocator->Free(table->types.values);
    }
};

}  // namespace

// Takes the model off the render manager's layer and forgets its path.
static inline void DropModel(UnkModelUpdater_l171a08* self) {
    if (self->model) {
        fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(&self->model->field_0x8), self->layer);
        // The destructor leaves the empty path.
        self->loaded_path.~CFilePathStrId();
        self->model = nullptr;
    }
}

// Remembers the path of the model to load and returns the model the cache holds for it.
static inline UnkModel* SetPath(UnkModelUpdater_l171a08* self, const CRntString& path) {
    {
        UnkBuiltPath_l171a08 built(path);
        self->loaded_path = static_cast<CFilePathStrId&&>(built.id);
    }
    return fn_7100ecaa8c(ModelCache(), &self->loaded_path);
}

// Creates the model at `path` on the manager's layer, under `paths` when there are any.
static inline void CreateModel(UnkRenderManager* manager, const CFilePathStrId& path, s32 layer, AssetPathTable* paths,
                               UnkModel*& slot) {
    UnkModel* created = nullptr;
    if (paths)
        fn_71000ea374(reinterpret_cast<UnkQueueOwner_b47*>(g_unk_7101d472f8), paths);
    fn_71006cae2c(manager->field_0x218, path, &created, &g_empty_str_id);
    fn_7100219ae0(manager, created ? &created->field_0x8 : nullptr, layer);
    slot = created;
    if (paths)
        fn_71000ea3e8(reinterpret_cast<UnkQueueOwner_b47*>(g_unk_7101d472f8));
}

static inline u32 FindBone(UnkModel* model, const u64& key) {
    return fn_71001c14fc(reinterpret_cast<char*>(model->field_0x138), &key);
}

static inline void SetIdentity(base::math::Matrix44* m) {
    for (int i = 0; i < 16; ++i)
        m->m[i] = 0.0f;
    for (int i = 3; i >= 0; --i)
        m->m[i * 5] = 1.0f;
}

bool fn_7101171a08(UnkModelUpdater_ovb0032* updater, const void* path, const CRntString* extra) {
    auto* self = reinterpret_cast<UnkModelUpdater_l171a08*>(updater);
    if (self->owner->keeps_model && self->model)
        return false;
    DropModel(self);
    const s32 layer = fn_710024fbc8(self) ? self->layer : -1;
    UnkModel* cached = SetPath(self, *static_cast<const CRntString*>(path));

    if (extra->data && extra->data[0]) {
        UnkPathTableCopy_l171a08 paths(reinterpret_cast<UnkResRegistry_l171a08*>(g_unk_7101d472f8)->paths);
        {
            const UnkBuiltPath_l171a08 base_path(*extra);
            paths.Get()->base_path = base_path.Path();
        }
        CreateModel(g_unk_7101d47300, self->loaded_path, layer, paths.Get(), self->model);
    } else {
        CreateModel(g_unk_7101d47300, self->loaded_path, layer, nullptr, self->model);
    }
    if (cached)
        fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(&cached->field_0x8), 0);

    if (self->model) {
        const base::math::Vector3 scale = self->Scale();
        fn_71001435f0(self->model, &scale);
        const bool active = fn_710024fbc8(self);
        fn_710014364c(self->model, active);
        const bool visible = fn_71009f1988(self);
        fn_71001436a0(self->model, visible);
        const s32 bone = FindBone(self->model, GameManagerIdTable().field_0xd18.data->Key());
        if (bone != -1) {
            base::math::Matrix44 matrix;
            SetIdentity(&matrix);
            fn_71001c1c70(reinterpret_cast<UnkBoneOwner*>(self->model->field_0x138), bone, &matrix);
            self->height = -matrix.m[7];
        }
    }
    return self->model != nullptr;
}
