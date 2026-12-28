#pragma once

// UnkTU32: functions and globals of this translation unit that other files use (tools/tu_map.py unit 32,
// 0x71000255c4-0x7100027774). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkIdPair;
struct UnkLinkTarget127_b66a1;
struct UnkStrIdPathRecord_b48;
namespace base::core { class CAssetLink; }
struct UnkUnit32Object_b65a1;
void fn_7100025d10(UnkUnit32Object_b65a1* self);  // Updates a transform node whose flag at +0xcd is set.
void fn_71000255c4(void* member);  // A member's constructor.
void fn_7100025884(void* member, void* owner);  // Registers the owner with the member.

// Assigns `other` to `self` (move assignment).
base::core::CAssetLink* fn_7100027118(base::core::CAssetLink* self, base::core::CAssetLink* other);

bool fn_710002589c(void* link, UnkLinkTarget127_b66a1* target, u32 mode, void* extra);
void fn_7100027464(UnkStrIdPathRecord_b48* self, const UnkStrIdPathRecord_b48* other);  // Copy constructor.
void DetachTreeNodeFromParentAndChildren(void* member);  // A member's destructor (shared by several classes).
void ResetXformToIdentity(void* record);
void fn_7100026f70(UnkIdPair* pair);  // An id pair's destructor: releases both ids.
extern base::reflection::CType g_type_base_core_CAssetLink;
