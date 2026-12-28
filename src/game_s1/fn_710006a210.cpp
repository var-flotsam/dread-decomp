// Static initialiser registering 2 enum types: for each, builds the enum info object, registers
// its destructor with atexit, adds it to the registry, then fills two handler records and
// registers both. Enums: EEventProps, TEventPropsFlags.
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

enum class EEventProps : s32;
template <> UnkEnumInfo base::reflection::TypeObject<EEventProps, UnkEnumInfo>::object asm("g_unk_7101d57cf8");
struct TEventPropsFlags;
template <> UnkEnumInfo base::reflection::TypeObject<TEventPropsFlags, UnkEnumInfo>::object asm("g_unk_7101d57e58");
extern base::reflection::TypeConverter g_unk_7101d57e18;
extern base::reflection::TypeConverter g_unk_7101d57e38;
extern base::reflection::TypeConverter g_unk_7101d57f50;
extern base::reflection::TypeConverter g_unk_7101d57f70;
extern u8 g_unk_7101d57e10[];
extern u8 g_unk_7101d57f48[];
void fn_7100069a34();
void fn_7100069e20(UnkEnumInfo* obj, CStrId* name, void (*fn)(), void* a);
void fn_7100069fa0(UnkEnumInfo* obj, CStrId* name, void (*fn)());
void fn_710006a0f0(void* dst, const void* src) HIDDEN;
void fn_710006a0fc(void* dst, const void* src) HIDDEN;
void fn_710006a108(void* dst, const void* src) HIDDEN;
void fn_710006a114(void* dst, const void* src) HIDDEN;
void RegisterEEventPropsAndTEventPropsFlagsTypes() {
    {
        CStrId name("EEventProps", true);
        fn_7100069e20(&base::reflection::TypeObject<EEventProps, UnkEnumInfo>::object, &name, fn_7100069a34, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &base::reflection::TypeObject<EEventProps, UnkEnumInfo>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d57e10, &base::reflection::TypeObject<EEventProps, UnkEnumInfo>::object);
    {
        u64 a = base::reflection::TypeObject<EEventProps, UnkEnumInfo>::object.desc_0x8->field_0x30;
        u64 b = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
        g_unk_7101d57e18.from = a;
        g_unk_7101d57e18.to = b;
        g_unk_7101d57e18.convert = fn_710006a0f0;
        g_unk_7101d57e18.next = nullptr;
        fn_71000a16c4(&g_unk_7101d57e18);
        u64 c = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
        u64 d = base::reflection::TypeObject<EEventProps, UnkEnumInfo>::object.desc_0x8->field_0x30;
        g_unk_7101d57e38.from = c;
        g_unk_7101d57e38.to = d;
        g_unk_7101d57e38.convert = fn_710006a0fc;
        g_unk_7101d57e38.next = nullptr;
        fn_71000a16c4(&g_unk_7101d57e38);
    }
    {
        CStrId name("TEventPropsFlags", true);
        fn_7100069fa0(&base::reflection::TypeObject<TEventPropsFlags, UnkEnumInfo>::object, &name, nullptr);
    }
    fn_7100000250(fn_710009a368, &base::reflection::TypeObject<TEventPropsFlags, UnkEnumInfo>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d57f48, &base::reflection::TypeObject<TEventPropsFlags, UnkEnumInfo>::object);
    {
        u64 a = base::reflection::TypeObject<TEventPropsFlags, UnkEnumInfo>::object.desc_0x8->field_0x30;
        u64 b = TypeOf<base::reflection::ValueType<u32>>()->desc_0x8->field_0x30;
        g_unk_7101d57f50.from = a;
        g_unk_7101d57f50.to = b;
        g_unk_7101d57f50.convert = fn_710006a108;
        g_unk_7101d57f50.next = nullptr;
        fn_71000a16c4(&g_unk_7101d57f50);
        u64 c = TypeOf<base::reflection::ValueType<u32>>()->desc_0x8->field_0x30;
        u64 d = base::reflection::TypeObject<TEventPropsFlags, UnkEnumInfo>::object.desc_0x8->field_0x30;
        g_unk_7101d57f70.from = c;
        g_unk_7101d57f70.to = d;
        g_unk_7101d57f70.convert = fn_710006a114;
        g_unk_7101d57f70.next = nullptr;
        fn_71000a16c4(&g_unk_7101d57f70);
    }
}
