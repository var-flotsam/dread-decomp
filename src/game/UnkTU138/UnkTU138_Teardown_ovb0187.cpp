// Unit 138: a holder's teardown.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "types.h"

void fn_71001c3894(char* self, void* owner);
void fn_710020af6c(char* self);

struct UnkHolder_b0187a {
    u8 unk_0x0[4];
    u32 magic;  // 0x4
    base::core::CAsset* resource;  // 0x8
    u8 unk_0x10[8];
    char member[0x108];  // 0x18
    char* child;  // 0x120
};
static_assert(__builtin_offsetof(UnkHolder_b0187a, child) == 0x120, "UnkHolder_b0187a layout");

void fn_7100147df4(UnkHolder_b0187a* self) {
    char* member = self->member;
    fn_71001c3894(self->child, nullptr);
    fn_710020af6c(member);
    base::core::CAsset* resource = self->resource;
    self->magic = 0xdeaddead;
    if (resource && --resource->ref_count == 0)
        fn_710001737c(resource);
}
