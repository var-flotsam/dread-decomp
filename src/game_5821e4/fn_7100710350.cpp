// Static initialiser of the unit of the EAnimationTag, TAnimationTagFlagSet enums.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkStaticInit.h"
#include "game/UnkTUInit.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_7100710350 {
    HeaderIds ids;
};
extern UnkStatics_7100710350 g_unk_717270e480 __attribute__((visibility("hidden")));
enum class EAnimationTag : s32;
template <> UnkEnumType base::reflection::TypeObject<EAnimationTag, UnkEnumType>::object asm("g_type_EAnimationTag");
void fn_710070ff68(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_710070f99c();
extern char g_unk_717270e300[];
extern TypeConverter g_unk_717270e308;
extern TypeConverter g_unk_717270e328;
void fn_7100710238(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100710244(void* dst, const void* src) __attribute__((visibility("hidden")));
struct TAnimationTagFlagSet;
template <> UnkEnumType base::reflection::TypeObject<TAnimationTagFlagSet, UnkEnumType>::object asm("g_type_TAnimationTagFlagSet");
void fn_71007100e8(UnkEnumType* type, const CStrId& name, void* arg);
extern char g_unk_717270e438[];
extern TypeConverter g_unk_717270e440;
extern TypeConverter g_unk_717270e460;
void fn_7100710250(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710071025c(void* dst, const void* src) __attribute__((visibility("hidden")));

void InitEAnimationTagStatics() {
    InitHeaderIds(&g_unk_717270e480.ids);
    InitEnum(&base::reflection::TypeObject<EAnimationTag, UnkEnumType>::object, "EAnimationTag", fn_710070ff68, fn_710070f99c,
             g_unk_717270e300, &g_unk_717270e308, fn_7100710238, &g_unk_717270e328, fn_7100710244);
    InitFlagSet(&base::reflection::TypeObject<TAnimationTagFlagSet, UnkEnumType>::object, "TAnimationTagFlagSet", fn_71007100e8, fn_710009a368, g_unk_717270e438, TypeOf<base::reflection::ValueType<u32>>,
                &g_unk_717270e440, fn_7100710250, &g_unk_717270e460, fn_710071025c);
}
