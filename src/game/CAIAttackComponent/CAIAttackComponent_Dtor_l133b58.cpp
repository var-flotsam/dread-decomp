// CAIAttackComponent's unit (tools/tu_map.py unit 2705): the destructor of a member object with no vtable of
// its own: its three string ids (+0x100, +0xf8, +0xf0), its string (+0xb8) and its node list (+0x10, over a
// block pool).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "game/UnkNodeSet_b43a1.h"
#include "game/UnkTU604.h"
#include "types.h"

struct UnkAttackData_l133b58 {
    u8 pad_0x0[0x10];
    UnkNodeSetList_b43a1 list;
    u8 pad_0x80[0xb8 - 0x80];
    base::global::CRntString name;      // +0xb8
    u8 pad_0xe8[8];
    base::UnkStrIdMember id_0xf0;
    base::UnkStrIdMember id_0xf8;
    base::UnkStrIdMember id_0x100;
};
static_assert(__builtin_offsetof(UnkAttackData_l133b58, name) == 0xb8, "layout");
static_assert(__builtin_offsetof(UnkAttackData_l133b58, id_0x100) == 0x100, "layout");

void fn_7101133b58(UnkAttackData_l133b58* self) {
    self->id_0x100.~UnkStrIdMemberOf();
    self->id_0xf8.~UnkStrIdMemberOf();
    self->id_0xf0.~UnkStrIdMemberOf();
    CRntString_Destroy(&self->name);
    self->list.Destroy(g_unk_7101a32660, g_unk_7101a32680);
}
