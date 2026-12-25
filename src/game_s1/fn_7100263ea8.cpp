// Appends two type descriptors to the array at +8, as the generated fn_7100ef0840
// (base::refl_PushPair) does: the getter's result, then a descriptor held in data. CStrId's type
// and g_unk_7101d4ec50: fn_7100263ea8; the unsigned integer type and g_unk_7108b6da30:
// fn_710011e050.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2201.h"
#include "game/UnkTU32.h"
#include "base/reflection/TypeObject.h"
namespace cutscene { enum class ETakePlayMode : s32; }
template <> base::reflection::CType base::reflection::TypeObject<cutscene::ETakePlayMode>::object asm("g_unk_7172794fb0");

struct UnkIdTypePair;
template <>
struct base::UnkPushPairTraits<UnkIdTypePair> {
    static void* first() { return const_cast<reflection::CType*>(base::reflection::ValueType<base::global::CStrId>()); }
    static void* second() { return &g_type_base_core_CAssetLink; }
};

struct UnkU32TypePair;
template <>
struct base::UnkPushPairTraits<UnkU32TypePair> {
    static void* first() { return const_cast<reflection::CType*>(base::reflection::ValueType<u32>()); }
    static void* second() { return &g_type_base_spatial_SSegmentData; }
};

__attribute__((flatten)) void fn_7100263ea8(char* self) { base::refl_PushPair<UnkIdTypePair>(self); }

__attribute__((flatten)) void fn_710011e050(char* self) { base::refl_PushPair<UnkU32TypePair>(self); }

// The unsigned integer type and base::reflection::TypeObject<cutscene::ETakePlayMode>::object (cutscene::ETakePlayMode's type, built by
// src/base/reflection/fn_7100b04900.cpp), in the CCutsceneComponent unit: fn_71007adc7c.
#include "game/UnkTUInit.h"

struct UnkU32TypePairB;
template <>
struct base::UnkPushPairTraits<UnkU32TypePairB> {
    static void* first() { return const_cast<reflection::CType*>(base::reflection::ValueType<u32>()); }
    static void* second() { return &base::reflection::TypeObject<cutscene::ETakePlayMode>::object; }
};

__attribute__((flatten)) void fn_71007adc7c(char* self) { base::refl_PushPair<UnkU32TypePairB>(self); }
