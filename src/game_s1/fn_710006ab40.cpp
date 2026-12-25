// Static initialiser registering 2 enum types: for each, builds the enum info object, registers
// its destructor with atexit, adds it to the registry, then fills two handler records and
// registers both. Enums: base::global::timeline::ELayer, base::global::timeline::TLayers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/TypeConverter.h"
#include "game/UnkTU22.h"
#include "game/UnkTUInit.h"
#include "base/UnkEnumInfo.h"
#include "base/reflection/TypeObject.h"

#define HIDDEN __attribute__((visibility("hidden")))

using base::global::CStrId;

// The reflected int and unsigned types (base/reflection/ReflectedAttributes.h), seen through the
// placeholder.
template <const base::reflection::CType* (*Getter)()>
static inline UnkEnumInfo* TypeOf() {
    return reinterpret_cast<UnkEnumInfo*>(const_cast<base::reflection::CType*>(Getter()));
}

namespace base::global::timeline { enum class ELayer : s32; }
template <> UnkEnumInfo base::reflection::TypeObject<base::global::timeline::ELayer, UnkEnumInfo>::object asm("g_unk_7101d57f90");
namespace base::global::timeline { struct TLayers; }
template <> UnkEnumInfo base::reflection::TypeObject<base::global::timeline::TLayers, UnkEnumInfo>::object asm("g_type_timeline_TLayers");
extern base::reflection::TypeConverter g_unk_7101d580b0;
extern base::reflection::TypeConverter g_unk_7101d580d0;
extern base::reflection::TypeConverter g_unk_7101d581e8;
extern base::reflection::TypeConverter g_unk_7101d58208;
extern u8 g_unk_7101d580a8[];
extern u8 g_unk_7101d581e0[];
void fn_710006a428();
void fn_710006a754(UnkEnumInfo* obj, CStrId* name, void (*fn)(), void* a);
void fn_710006a8d4(UnkEnumInfo* obj, CStrId* name, void (*fn)());
void fn_710006aa24(void* dst, const void* src) HIDDEN;
void fn_710006aa30(void* dst, const void* src) HIDDEN;
void fn_710006aa3c(void* dst, const void* src) HIDDEN;
void fn_710006aa48(void* dst, const void* src) HIDDEN;
void InitStatics_TimelineLayerEnums() {
    {
        CStrId name("base::global::timeline::ELayer", true);
        fn_710006a754(&base::reflection::TypeObject<base::global::timeline::ELayer, UnkEnumInfo>::object, &name, fn_710006a428, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &base::reflection::TypeObject<base::global::timeline::ELayer, UnkEnumInfo>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d580a8, &base::reflection::TypeObject<base::global::timeline::ELayer, UnkEnumInfo>::object);
    {
        u64 a = base::reflection::TypeObject<base::global::timeline::ELayer, UnkEnumInfo>::object.desc_0x8->field_0x30;
        u64 b = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
        g_unk_7101d580b0.from = a;
        g_unk_7101d580b0.to = b;
        g_unk_7101d580b0.convert = fn_710006aa24;
        g_unk_7101d580b0.next = nullptr;
        fn_71000a16c4(&g_unk_7101d580b0);
        u64 c = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
        u64 d = base::reflection::TypeObject<base::global::timeline::ELayer, UnkEnumInfo>::object.desc_0x8->field_0x30;
        g_unk_7101d580d0.from = c;
        g_unk_7101d580d0.to = d;
        g_unk_7101d580d0.convert = fn_710006aa30;
        g_unk_7101d580d0.next = nullptr;
        fn_71000a16c4(&g_unk_7101d580d0);
    }
    {
        CStrId name("base::global::timeline::TLayers", true);
        fn_710006a8d4(&base::reflection::TypeObject<base::global::timeline::TLayers, UnkEnumInfo>::object, &name, nullptr);
    }
    fn_7100000250(fn_710009a368, &base::reflection::TypeObject<base::global::timeline::TLayers, UnkEnumInfo>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d581e0, &base::reflection::TypeObject<base::global::timeline::TLayers, UnkEnumInfo>::object);
    {
        u64 a = base::reflection::TypeObject<base::global::timeline::TLayers, UnkEnumInfo>::object.desc_0x8->field_0x30;
        u64 b = TypeOf<base::reflection::ValueType<u32>>()->desc_0x8->field_0x30;
        g_unk_7101d581e8.from = a;
        g_unk_7101d581e8.to = b;
        g_unk_7101d581e8.convert = fn_710006aa3c;
        g_unk_7101d581e8.next = nullptr;
        fn_71000a16c4(&g_unk_7101d581e8);
        u64 c = TypeOf<base::reflection::ValueType<u32>>()->desc_0x8->field_0x30;
        u64 d = base::reflection::TypeObject<base::global::timeline::TLayers, UnkEnumInfo>::object.desc_0x8->field_0x30;
        g_unk_7101d58208.from = c;
        g_unk_7101d58208.to = d;
        g_unk_7101d58208.convert = fn_710006aa48;
        g_unk_7101d58208.next = nullptr;
        fn_71000a16c4(&g_unk_7101d58208);
    }
}
