// navmesh::CDynamicSmartLinkGroup's unit (tools/tu_map.py unit 351): the begin and end functions
// (slots 0x160 and 0x168 in src/reflection/navmesh_CDynamicSmartLinkGroup.cpp) of a reflected
// collection of 0x10-byte entries (a file-path id and a counted resource reference); copies of
// fn_710000f164 / fn_710000f244 (CBlendSpaceResource_IterBeginEnd_b49.cpp) with smaller entries. The
// iterator's constructor and assignment re-point its cached value through fn_7100266c44, kept out of
// line.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/core/CAsset.h"
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "game/navmesh/CDynamicSmartLinkGroup.h"
#include "types.h"

// A counted reference released by its destructor.
struct UnkSmartLinkIterRef_b52 {
    base::core::CAsset* ptr;

    ~UnkSmartLinkIterRef_b52() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

struct UnkSmartLinkIterEntry_b52 {
    base::UnkStrIdMemberOf<g_file_path_pool> field_0x0;
    UnkSmartLinkIterRef_b52 field_0x8;
};
static_assert(sizeof(UnkSmartLinkIterEntry_b52) == 0x10, "UnkSmartLinkIterEntry_b52 layout");

struct UnkSmartLinkIterArray_b52 {
    UnkSmartLinkIterEntry_b52* data;
    u32 count;
};

struct UnkSmartLinkIter_b52 {
    u32 index;
    UnkSmartLinkIterEntry_b52* element;
    base::UnkIterValue<UnkSmartLinkIterEntry_b52, u32> current;

    UnkSmartLinkIter_b52(u32 index, UnkSmartLinkIterEntry_b52* element) : index(index), element(element) {
        fn_7100266c44(this);
    }
    UnkSmartLinkIter_b52& operator=(const UnkSmartLinkIter_b52& other) {
        if (this != &other) {
            index = other.index;
            element = other.element;
            fn_7100266c44(this);
        }
        return *this;
    }
};

void fn_7100268dd8(UnkSmartLinkIterArray_b52* self, UnkSmartLinkIter_b52* out) {
    *out = UnkSmartLinkIter_b52(0, self->data);
}

void fn_7100268eb8(UnkSmartLinkIterArray_b52* self, UnkSmartLinkIter_b52* out) {
    *out = UnkSmartLinkIter_b52(self->count, self->data + self->count);
}
