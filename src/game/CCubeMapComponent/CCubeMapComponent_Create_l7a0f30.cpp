// Unit 1207 (CCubeMapComponent): creates a 0x130-byte scene object (constructor fn_710014194c), prepares
// its node, hands it the resource (also to its node, which is then updated) and enters it in the pool's
// chained hash map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CRntDictionary.h"
#include "types.h"

// The scene object's node at +0x18 with a virtual update.
struct UnkCubeMapNode_l7a0f30 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
};

// A counted resource reference.
struct UnkResRef_l7a0f30 {
    base::core::CAsset* ptr;

    void Set(base::core::CAsset* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
    }
};

// The 0x130-byte scene object.
struct UnkCubeMapObject_l7a0f30 {
    void* vtable;
    UnkResRef_l7a0f30 resource;  // 0x8
    u8 pad_0x10[0x8];
    UnkCubeMapNode_l7a0f30 node;  // 0x18
    u8 pad_0x20[0x70];
    UnkResRef_l7a0f30 resource2;  // 0x90
    u8 pad_0x98[0x98];
};
static_assert(sizeof(UnkCubeMapObject_l7a0f30) == 0x130, "UnkCubeMapObject_l7a0f30 layout");

// Its constructor (the second argument is passed through).
struct UnkTaggedObject_l14194c;
struct UnkWidgetArg;
void fn_710014194c(UnkTaggedObject_l14194c* self, UnkWidgetArg* arg);

// Prepares the node.
void fn_71001f37b0(UnkCubeMapNode_l7a0f30* node);

// The scene objects by themselves.
using UnkCubeMapMap_l7a0f30 = base::global::CRntDictionary<UnkCubeMapObject_l7a0f30*, UnkCubeMapObject_l7a0f30*>;

UnkCubeMapObject_l7a0f30* fn_71007a0f30(UnkCubeMapMap_l7a0f30* map, base::core::CAsset* resource,
                                        UnkCubeMapObject_l7a0f30** out, UnkWidgetArg* arg) {
    auto* obj = static_cast<UnkCubeMapObject_l7a0f30*>(AllocateObject(sizeof(UnkCubeMapObject_l7a0f30), 0x38));
    fn_710014194c(reinterpret_cast<UnkTaggedObject_l14194c*>(obj), arg);
    UnkCubeMapObject_l7a0f30* result = nullptr;
    if (obj) {
        UnkCubeMapNode_l7a0f30* node = &obj->node;
        fn_71001f37b0(node);
        obj->resource.Set(resource);
        if (resource) {
            obj->resource2.Set(resource);
            node->vf_0x90();
        }
        result = obj;
        map->Insert(result, obj);
    }
    if (out)
        *out = obj;
    return result;
}
