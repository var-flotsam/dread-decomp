// The destructor of thirteen groups of three pointer arrays (one member of fn_7100de60b0's object):
// each group first clears the back pointers of the objects in its first array, then empties all
// three, then frees them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkArray.h"
#include "types.h"

namespace unk_link_groups {

struct UnkLink {
    void* target;
};

struct UnkLinkGroup {
    UnkArray<UnkLink*> links;
    UnkArray<void*> field_0x28;
    UnkArray<void*> field_0x50;
    u64 field_0x78;

    ~UnkLinkGroup() {
        for (UnkLink **p = links.data, **e = links.data + links.count; p != e; ++p)
            (*p)->target = nullptr;
        links.count = 0;
        field_0x28.count = 0;
        field_0x50.count = 0;
    }
};

// Separate members: an array of thirteen is destroyed in a loop.
struct UnkLinkGroups {
    UnkLinkGroup field_0x0;
    UnkLinkGroup field_0x80;
    UnkLinkGroup field_0x100;
    UnkLinkGroup field_0x180;
    UnkLinkGroup field_0x200;
    UnkLinkGroup field_0x280;
    UnkLinkGroup field_0x300;
    UnkLinkGroup field_0x380;
    UnkLinkGroup field_0x400;
    UnkLinkGroup field_0x480;
    UnkLinkGroup field_0x500;
    UnkLinkGroup field_0x580;
    UnkLinkGroup field_0x600;

    ~UnkLinkGroups();
};
static_assert(sizeof(UnkLinkGroups) == 0x680, "");

UnkLinkGroups::~UnkLinkGroups() = default;

}  // namespace unk_link_groups

extern "C" void fn_7100de7d88() __attribute__((alias("_ZN15unk_link_groups13UnkLinkGroupsD2Ev")));
