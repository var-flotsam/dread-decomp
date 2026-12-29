#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkKeyedStrIds.h"
#include "base/global/CStrId.h"
#include "game/UnkCutSceneRecord_lc8bec8.h"
#include "types.h"

// The 0xa0-byte element of unit 2200's arrays: moved member by member, destroyed by fn_7100c886c0.
struct UnkElement_7100c886c0 {
    base::UnkStrIdMember field_0x0;
    base::UnkStrIdMemberOf<g_file_path_pool> field_0x8;
    base::UnkStrIdMember field_0x10;
    base::UnkStrIdMember field_0x18;
    u16 field_0x20;
    u32 field_0x24;
    UnkKeyedStrIds field_0x28;
    u64 field_0x50;
    base::UnkStrIdMember field_0x58;
    base::UnkStrIdMember field_0x60;
    u32 field_0x68;
    // Cleared by fn_7100c88920 when the element is destroyed; taken over on a move.
    UnkCutSceneRecordArrays_lc8bec8 field_0x70;
    base::UnkStrIdMemberOf<g_file_path_pool> field_0x98;

    UnkElement_7100c886c0(UnkElement_7100c886c0&& other)
        : field_0x0(static_cast<base::UnkStrIdMember&&>(other.field_0x0)),
          field_0x8(static_cast<base::UnkStrIdMemberOf<g_file_path_pool>&&>(other.field_0x8)),
          field_0x10(static_cast<base::UnkStrIdMember&&>(other.field_0x10)),
          field_0x18(static_cast<base::UnkStrIdMember&&>(other.field_0x18)), field_0x20(other.field_0x20),
          field_0x24(other.field_0x24), field_0x28(static_cast<UnkKeyedStrIds&&>(other.field_0x28)),
          field_0x50(other.field_0x50), field_0x58(static_cast<base::UnkStrIdMember&&>(other.field_0x58)),
          field_0x60(static_cast<base::UnkStrIdMember&&>(other.field_0x60)), field_0x68(other.field_0x68),
          field_0x70(static_cast<UnkCutSceneRecordArrays_lc8bec8&&>(other.field_0x70)),
          field_0x98(static_cast<base::UnkStrIdMemberOf<g_file_path_pool>&&>(other.field_0x98)) {}
};
static_assert(__builtin_offsetof(UnkElement_7100c886c0, field_0x70) == 0x70, "layout");
static_assert(sizeof(UnkElement_7100c886c0) == 0xa0, "layout");
