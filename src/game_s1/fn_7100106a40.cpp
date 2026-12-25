// Static initialiser of an enum-type registration: builds the enum info object for
// "base::snd::ESoundGroupIds", registers its destructor with atexit and adds it to the registry, then
// fills two handler records (value pairs taken from the enum info and the first enum's info)
// and registers both.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/TypeConverter.h"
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

namespace base::snd { enum class ESoundGroupIds : s32; }
template <> UnkEnumInfo base::reflection::TypeObject<base::snd::ESoundGroupIds, UnkEnumInfo>::object asm("g_unk_7108b6c488");
extern u8 g_unk_7108b6c5a0[];
extern base::reflection::TypeConverter g_unk_7108b6c5a8;
extern base::reflection::TypeConverter g_unk_7108b6c5c8;

void fn_71001061f4();
void fn_71001069b4(void* dst, const void* src) HIDDEN;
void fn_71001069c0(void* dst, const void* src) HIDDEN;
void fn_71001066a0(UnkEnumInfo* obj, CStrId* name, void (*fn)(), void* a);

void RegisterESoundGroupIdsEnumType() {
    {
        CStrId name("base::snd::ESoundGroupIds", true);
        fn_71001066a0(&base::reflection::TypeObject<base::snd::ESoundGroupIds, UnkEnumInfo>::object, &name, fn_71001061f4, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &base::reflection::TypeObject<base::snd::ESoundGroupIds, UnkEnumInfo>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7108b6c5a0, &base::reflection::TypeObject<base::snd::ESoundGroupIds, UnkEnumInfo>::object);
    u64 a = base::reflection::TypeObject<base::snd::ESoundGroupIds, UnkEnumInfo>::object.desc_0x8->field_0x30;
    u64 b = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
    g_unk_7108b6c5a8.from = a;
    g_unk_7108b6c5a8.to = b;
    g_unk_7108b6c5a8.convert = fn_71001069b4;
    g_unk_7108b6c5a8.next = nullptr;
    fn_71000a16c4(&g_unk_7108b6c5a8);
    u64 c = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
    u64 d = base::reflection::TypeObject<base::snd::ESoundGroupIds, UnkEnumInfo>::object.desc_0x8->field_0x30;
    g_unk_7108b6c5c8.from = c;
    g_unk_7108b6c5c8.to = d;
    g_unk_7108b6c5c8.convert = fn_71001069c0;
    g_unk_7108b6c5c8.next = nullptr;
    fn_71000a16c4(&g_unk_7108b6c5c8);
}
