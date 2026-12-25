// The static initialiser of the unit that reflects the enums EInputAction and EWalkInputMode: the
// unit header, both enum types, and EWalkInputMode's converters to and from int.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/UnkTUInit.h"
#include "base/reflection/TypeObject.h"

extern UnkTUHeader g_unk_7172729e40 __attribute__((visibility("hidden")));
enum class EInputAction : s32;
template <> base::reflection::CType base::reflection::TypeObject<EInputAction>::object asm("g_type_EInputAction");
enum class EWalkInputMode : s32;
template <> UnkReflType base::reflection::TypeObject<EWalkInputMode, UnkReflType>::object asm("g_unk_7172729ce0");
void fn_71008751e4(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_7100875570(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_71008748b8(void* e);  // src/clones/clones_02.cpp
void fn_7100875364(void* e);  // src/clones/clones_02.cpp
extern char g_unk_7172729cd8;
extern char g_unk_7172729df8;
extern base::reflection::TypeConverter g_unk_7172729e00;
extern base::reflection::TypeConverter g_unk_7172729e20;
void fn_71008756f0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71008756fc(void* dst, const void* src) __attribute__((visibility("hidden")));

// The registration helpers see a type through the placeholder layout (UnkReflType).
static inline UnkReflType* AsUnk(base::reflection::CType* t) {
    return reinterpret_cast<UnkReflType*>(t);
}

void fn_71008757f0() {
    InitHeader(g_unk_7172729e40);
    InitEnum(AsUnk(&base::reflection::TypeObject<EInputAction>::object), "EInputAction", fn_71008751e4, reinterpret_cast<void (*)()>(fn_71008748b8));
    fn_710009ec00(&g_unk_7172729cd8, AsUnk(&base::reflection::TypeObject<EInputAction>::object));
    InitEnum(&base::reflection::TypeObject<EWalkInputMode, UnkReflType>::object, "EWalkInputMode", fn_7100875570, reinterpret_cast<void (*)()>(fn_7100875364));
    fn_710009ec00(&g_unk_7172729df8, &base::reflection::TypeObject<EWalkInputMode, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<EWalkInputMode, UnkReflType>::object, g_unk_7172729e00, fn_71008756f0, g_unk_7172729e20, fn_71008756fc);
}
