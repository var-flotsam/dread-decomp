// From unit 32 of tools/tu_map.py (0x71000255c4-0x7100027774), base::core::CAssetLink's unit (its
// static initialiser is src/game_s1/fn_71000275b0.cpp): a string id, a file-path id and the
// resource the pair resolves to (base/UnkStrIdPathPair.h's base::core::CAssetLink). Assigning new
// ids resolves the resource again through the resource registry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAssetResRef.h"
#include "base/core/CAsset.h"
#include "base/UnkStrIdPathPair.h"
#include "base/animation/CBlendSpace1D.h"
#include "game/UnkTU27.h"
#include "types.h"

// The resource registry (src/game_s7/fn_7100d92158.cpp registers its descriptors; reached through
// the GOT).
struct UnkRegistry_7100d92158;

void fn_71000267f8(base::core::CAssetLink* self, const base::core::AssetID& other) {
    self->ids.id = other.id;
    self->ids.path = other.path;
    UnkAssetResRef res =
        self->ids.id.data != &g_string_pool->empty && self->ids.path.data != &g_file_path_pool->empty
            ? MakeResourceFromRegistryFactory(g_unk_7101d4bbc0, &self->ids, true, nullptr)
            : UnkAssetResRef();
    reinterpret_cast<UnkAssetResRef&>(self->resource) = res;
}
