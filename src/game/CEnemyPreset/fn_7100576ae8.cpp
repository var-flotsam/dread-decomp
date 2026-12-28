// A lazily looked-up value: while the cached value at 0x18 is negative and both string ids
// (0x20, 0x28) are set, asks the global registry (created on first use) for the value named by
// the two strings (each use counted on its string data at 0x44) and returns it; the default
// -1 stays when nothing is found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkTunableRegistry.h"
#include "game/UnkNamedString.h"
#include "types.h"

using base::global::StringPool;
using base::reflection::UnkTunableRegistry;

struct UnkSelf_576ae8 {
    u8 unk_0x0[0x18];
    f32 value;
    u8 unk_0x1c[4];
    UnkNamedString* group;
    UnkNamedString* name;
};

void fn_710013c7e0(UnkTunableRegistry* registry, const char* group, const char* name, f32* value);

f32 fn_7100576ae8(UnkSelf_576ae8* self) {
    f32 value = self->value;
    if (!(value < 0.0f))
        return value;
    UnkNamedString* group_data = self->group;
    u64 empty = (u64)&g_string_pool->empty;
    if ((u64)group_data == empty || (u64)self->name == empty)
        return value;
    f32 found = -1.0f;
    UnkTunableRegistry* registry = g_tunable_manager;
    if (!registry) {
        registry = static_cast<UnkTunableRegistry*>(AllocateObject(0x58, 0x3f));
        CTunableManager_Construct(registry);
        g_tunable_manager = registry;
    }
    ++self->group->uses;
    const char* group = self->group->text ? self->group->text : "";
    ++self->name->uses;
    const char* name = self->name->text ? self->name->text : "";
    fn_710013c7e0(registry, group, name, &found);
    return found;
}
