#pragma once

// UnkTU83: functions and globals of this translation unit that other files use (tools/tu_map.py unit 83,
// 0x71000a4598-0x71000e5f9c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkKeyedStrIds;
struct UnkPart48;
struct UnkStrVector;
struct UnkStruct_0x28;
struct UnkVec3_cs;
struct UnkVersionEntry;
struct UnkVersionRegistry;
UnkVersionEntry* fn_71000a5118(UnkVersionRegistry* self, const u64* id);
void* fn_71000ce19c(UnkStruct_0x28* self, const UnkStruct_0x28* other);
void fn_71000cbae4(UnkPart48* self_, const UnkPart48* other_);
UnkVec3_cs* fn_71000cc374(void* array, u32 index);
void fn_71000e0524(UnkStrVector* self, UnkStrVector* other);
void fn_71000bce50(void*);
void fn_71000be6c0(void*);
extern u32 g_unk_7101d5bdd8;  // The default of a class's "_EditorOnly" attribute (nonzero: true).
void fn_71000df22c(UnkKeyedStrIds* self, u32 capacity);
extern base::reflection::CType g_type_CRntVector_base_math_CVector3D;
base::global::CStrId* fn_71000ce604(base::global::CRntVector<base::global::CStrId>* self, base::global::CStrId* it);
template <class T>
struct UnkFrameVector;  // a vector whose element access grows it (game/UnkFrameSource.cpp)
f32* fn_71000d4a50(UnkFrameVector<f32>* v, u32 i);
template <class T>
struct UnkCopiedVector;
struct UnkThreeWords;
// Copies another vector of three-word values into this one (src/game_s1/fn_71000cbcf0.cpp).
UnkCopiedVector<UnkThreeWords>* fn_71000cbcf0(UnkCopiedVector<UnkThreeWords>* self,
                                              const UnkCopiedVector<UnkThreeWords>* other);

namespace unk_static_init {
struct UnkEnumType;  // game_5821e4/UnkStaticInit.h: a reflected enum type object
}  // namespace unk_static_init
extern unk_static_init::UnkEnumType g_type_CRntVector_bool;  // The reward and archive flags' type.
extern char g_unk_7101d5faa0[];
extern char g_unk_7101d60290[];
u64* fn_71000d3b38(base::global::CRntVector<u64>* self, u32 index);
