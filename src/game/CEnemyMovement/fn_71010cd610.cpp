// CEnemyMovement unit: the navigation cell of the segment the owner's second actor stands on in the
// owner's path; falls back to the base movement's lookup.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkPath442.h"
#include "game/UnkTU1122.h"
#include "types.h"

struct UnkCharacterMovementCell_ovb0021;
UnkNavMeshCell* fn_7100979b30(UnkCharacterMovementCell_ovb0021* self);

struct UnkSegmentOwner_l0cd610 {
    u8 pad_0x0[0x10];
    u32 kind;  // 0x10
};

struct UnkOwnerActor_l0cd610 {
    u8 pad_0x0[0x848];
    UnkSegmentOwner_l0cd610* field_0x848;
    u8 pad_0x850[0x134];
    u32 segment;  // 0x984
};

struct UnkOwner_l0cd610 {
    u8 pad_0x0[0x218];
    UnkOwnerActor_l0cd610* actor;  // 0x218
    u8 pad_0x220[0x20];
    UnkPathFollower_l702ec4* follower;  // 0x240
};

struct UnkEnemyMovement_l0cd610 {
    u8 pad_0x0[0x30];
    UnkOwner_l0cd610* owner;
};

static inline UnkNavMeshManager* NavManager() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

// NON_MATCHING(functional): Calls differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71010cd610(UnkEnemyMovement_l0cd610* self) {
    UnkNavMesh* mesh = NavManager()->navmesh;
    UnkOwner_l0cd610* owner = self->owner;
    UnkPathFollower_l702ec4* follower = owner->follower;
    if (mesh && follower) {
        UnkOwnerActor_l0cd610* actor = owner->actor;
        if (actor && actor->field_0x848 && actor->field_0x848->kind == 1) {
            UnkPath442* line = reinterpret_cast<UnkPath442*>(&follower->path);
            u32 index = actor->segment;
            if (index < line->SegmentCount()) {
                u16 cell = *reinterpret_cast<const u16*>(GetPathSegmentEntryOrFallback(line, index));
                if (cell != 0xffff) {
                    fn_710027a328(mesh, cell);
                    return;
                }
            }
        }
    }
    fn_7100979b30(reinterpret_cast<UnkCharacterMovementCell_ovb0021*>(self));
}
