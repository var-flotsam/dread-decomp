// base::animation::CSkeletalAnimation's unit: creates the animation instance for an animation file path
// (empty when the path is empty or the registry has no such resource).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// The original has several copies of libc++'s std::__throw_bad_function_call; this unit calls the one at
// 0x7100014160, so it is declared under that address before <functional> defines it.
// Only the matching compiler needs the label: elsewhere one copy serves every unit.
#if defined(__clang__) && __clang_major__ <= 9
namespace std {
inline namespace __1 {
[[noreturn]] void __throw_bad_function_call() asm("fn_7100014160");
}  // namespace __1
}  // namespace std
#endif

#include <functional>
#include <memory>

#include "base/UnkAssetResRef.h"
#include "base/animation/CAnimationResource.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/animation/UnkAnimInstanceMaker.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU27.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// A counted reference to a resource known to be set: it takes a reference and gives it back.
struct UnkAnimAssetRef {
    base::core::CAsset* ptr;

    explicit UnkAnimAssetRef(base::core::CAsset* p) : ptr(p) { ++p->ref_count; }
    ~UnkAnimAssetRef() {
        if (--ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

// The resource as the instance's maker reads it: a reference that is not counted.
struct UnkAnimResourceHolder {
    base::core::CAsset* resource;
};

static inline const UnkAssetResRef& AsRef(const UnkAnimResourceHolder& holder) {
    return reinterpret_cast<const UnkAssetResRef&>(holder);
}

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
    if (resource.ptr) {
        const UnkAnimAssetRef asset(resource.ptr);
        result = fn_7100013734(AsRef(UnkAnimResourceHolder{asset.ptr}));
    }
    return result;
}
