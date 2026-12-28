// Unit 2542: loads the animation tree resource (animtree::CAnimTreeRes) a file path names and builds a
// running tree (animtree::AnimTreeInstance) from it; null when the resource is missing or of another class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAssetResRef.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2542.h"
#include "game/UnkTU27.h"
#include "game/animtree/AnimTreeInstance.h"
#include "game/animtree/CAnimTreeRes.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

namespace {

struct UnkAnimTreeIds {
    CStrId category;
    CFilePathStrId path;

    UnkAnimTreeIds(CStrId category, const CFilePathStrId& path) : category(category), path(path) {}
};

// The resource (never null) if it is an animtree::CAnimTreeRes, else null.
inline base::core::CAsset* AsAnimTreeRes(base::core::CAsset* res) {
    const base::reflection::ReflectedObject* obj = reinterpret_cast<const base::reflection::ReflectedObject*>(res);
    return fn_710009d50c(obj->refl_GetDynamicClass(), fn_71002dfda8()) ? res : nullptr;
}

inline UnkAssetResRef Resolve(UnkRegistry_7100d92158* registry, const UnkAnimTreeIds& ids) {
    return MakeResourceFromRegistryFactory(registry, reinterpret_cast<const base::core::AssetID*>(&ids), true,
                                           nullptr);
}

}  // namespace

// A counted reference to an animtree::CAnimTreeRes: built from any resource reference, it is empty when the
// resource is of another class.
struct UnkAnimTreeResRef {
    base::core::CAsset* ptr;

    explicit UnkAnimTreeResRef(const UnkAssetResRef& other) : ptr(nullptr) {
        if (base::core::CAsset* res = other.ptr) {
            base::core::CAsset* tree = AsAnimTreeRes(res);
            if (ptr != tree) {
                base::core::CAsset* kept = nullptr;
                if (tree) {
                    ++tree->ref_count;
                    kept = res;
                }
                base::core::CAsset* old = ptr;
                if (old && --old->ref_count == 0)
                    fn_710001737c(old);
                ptr = kept;
            }
        }
    }
    ~UnkAnimTreeResRef() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

void fn_71002d4920(animtree::AnimTreeInstance* self, const UnkAnimTreeResRef& res);

std::unique_ptr<animtree::AnimTreeInstance> fn_7100db27a8(void* self, const CFilePathStrId& path) {
    UnkAnimTreeResRef res(
        Resolve(g_unk_7101d4bbc0, UnkAnimTreeIds{*reinterpret_cast<const CStrId*>(g_unk_71726aad48), path}));
    if (!res.ptr)
        return nullptr;
    animtree::AnimTreeInstance* tree = static_cast<animtree::AnimTreeInstance*>(AllocateObject(0x120, 0x40));
    fn_71002d4920(tree, res);
    return std::unique_ptr<animtree::AnimTreeInstance>(tree);
}
