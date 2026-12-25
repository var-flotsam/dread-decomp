#pragma once

// UnkTU376: functions of this translation unit that other files call (tools/tu_map.py unit 376,
// 0x71002b57bc-0x71002b679c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkLinkKeys_l2b5aa8;
struct UnkLinkRecord_l2b5aa8;
struct UnkPoint2_l2b5aa8;
struct UnkObject_0x100;
void fn_71002b57bc(UnkObject_0x100* self);  // The payload's constructor.

// The payload's default constructor or its assignment (the pair fn_71002b57bc, fn_71002b5c90).
UnkObject_0x100* fn_71002b5c90(UnkObject_0x100* self, const UnkObject_0x100* other);
void fn_71002b5aa8(UnkLinkRecord_l2b5aa8* self, const u16* from_id, const u8* from_kind, const UnkPoint2_l2b5aa8* from_point, const base::math::Vector3* from_pos, u32 from_value, const u16* to_id, const u8* to_kind, const UnkPoint2_l2b5aa8* to_point, const base::math::Vector3* to_pos, u32 to_value, const base::global::CStrId* name, bool flag_a, f32 a, f32 b, bool flag_b, bool flag_c, f32 c, const base::global::CRntVector<u16>* entries, const UnkLinkKeys_l2b5aa8* keys_a, const UnkLinkKeys_l2b5aa8* keys_b, const UnkLinkKeys_l2b5aa8* keys_c);
