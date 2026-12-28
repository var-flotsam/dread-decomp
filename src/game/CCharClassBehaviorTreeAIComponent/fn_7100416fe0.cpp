// Runs fn_7100413ef8 and, when it succeeds and the path id at 0x500 isn't the empty one,
// passes that id to the global registry (created on first use).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkPathRegistry.h"
#include "types.h"
#include "base/global/CStrId.h"

struct UnkSelf_416fe0 {
    u8 unk_0x0[0x500];
    u64 field_0x500;
};

bool fn_7100413ef8(UnkSelf_416fe0* self, void* arg);
void fn_7100db3adc(UnkPathRegistry* registry, u64* id);

// `arg` (x1) reaches the base step untouched in the original (tools/forwarded_args.py).
bool fn_7100416fe0(UnkSelf_416fe0* self, void* arg) {
    bool ok = fn_7100413ef8(self, arg);
    if (ok && self->field_0x500 != (u64)&g_file_path_pool->empty) {
        UnkPathRegistry* registry = g_unk_71726b3240;
        if (!registry) {
            registry = static_cast<UnkPathRegistry*>(AllocateObject(0x70, 0x3f));
            fn_7100db37ec(registry);
            g_unk_71726b3240 = registry;
        }
        fn_7100db3adc(registry, &self->field_0x500);
    }
    return ok;
}
