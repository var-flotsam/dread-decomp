#pragma once

// CDynamicSmartLinkGroup: functions and globals of this translation unit that other files use (tools/tu_map.py unit 351,
// 0x71002647bc-0x71002696e0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkSmartLinkEntry_ovb0128;
struct UnkTU356LinkSource;

// Re-points a collection iterator's cached value at its (index, element), kept out of line by the iterators'
// constructors and assignments. The iterators' layouts differ by collection, so it takes the iterator untyped.
void fn_7100266c44(void* iter);
extern void* g_unk_7101a20cc0[];  // The object's vtable.
extern const base::reflection::CType g_unk_71726a2bf8 __attribute__((visibility("hidden")));
// The entries of the object the smart links come from.
const base::global::CRntVector<UnkSmartLinkEntry_ovb0128>* fn_710026626c(UnkTU356LinkSource* self);
void fn_71002681a8(base::global::CRntVector<UnkSmartLinkEntry_ovb0128>* self, const base::global::CRntVector<UnkSmartLinkEntry_ovb0128>* other);
