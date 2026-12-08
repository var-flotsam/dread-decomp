// base::animation::CSkeletalAnimation's unit: creates the animation instance for an animation file path
// (empty when the path is empty or the registry has no such resource). Names and layouts are placeholders.
#include <functional>
#include <memory>

#include "base/UnkAssetResRef.h"
#include "base/animation/CAnimationResource.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU27.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkAnimInstance;
using UnkAnimInstancePtr = std::unique_ptr<UnkAnimInstance, std::function<void(UnkAnimInstance*)>>;

// A counted reference to a resource known to be set: it takes a reference and gives it back.
struct UnkAnimAssetRef {
    base::core::CAsset* ptr;

    explicit UnkAnimAssetRef(base::core::CAsset* p) : ptr(p) { ++p->ref_count; }
    UnkAnimAssetRef(const UnkAnimAssetRef& other) : ptr(other.ptr) { ++ptr->ref_count; }
    ~UnkAnimAssetRef() {
        if (--ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

UnkAnimInstancePtr fn_7100013734(UnkAnimAssetRef resource);

// The animation category's id and a file path, as the registry looks a resource up.
struct UnkAnimFileIds {
    CStrId category;
    CFilePathStrId path;

    const base::core::AssetID* AsAssetID() const { return reinterpret_cast<const base::core::AssetID*>(this); }
};

UnkAnimInstancePtr fn_7100013484(const CFilePathStrId& path) {
    UnkAnimInstancePtr result;
    if (path.data == &g_file_path_pool->empty)
        return result;
    UnkAssetResRef resource = MakeResourceFromRegistryFactory(
        g_unk_7101d4bbc0, UnkAnimFileIds{*reinterpret_cast<const CStrId*>(g_unk_7101d4b418), path}.AsAssetID(),
        true, nullptr);
    if (resource.ptr)
        result = fn_7100013734(UnkAnimAssetRef(resource.ptr));
    return result;
}
