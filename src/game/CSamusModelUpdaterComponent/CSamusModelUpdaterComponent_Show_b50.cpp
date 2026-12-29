// CSamusModelUpdaterComponent unit (tools/tu_map.py, the name from reflection): resolves a part name
// for the entry (fn_710093a130, into a string with 0x40 bytes of inline storage) and, when the model
// updater has its model at +0x50, passes the name's hash to fn_7100199420 on the object at +0x78 of the
// model's data (+0x138), with the flag clear (fn_710093a6d4) or set (fn_710093a780).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkModel.h"
#include "game/UnkModelData.h"
#include "game/UnkModelUpdater_l171a08.h"
#include "game/UnkTU218.h"
#include "types.h"

using base::global::CRntString;

void CSamusModelUpdaterComponent_RemapMeshNameToCurrentSuit(char* self, char* entry, CRntString* out);

struct UnkModelPartEntry_b50 {
    u8 pad_0x0[0x10];
    base::global::CStrId field_0x10;
};

static inline __attribute__((always_inline)) void ShowPart(char* self, char* entry, bool value) {
    UnkBufferString<0x40, g_inline_string_64_allocator_vtable> name;
    CSamusModelUpdaterComponent_RemapMeshNameToCurrentSuit(
        self, reinterpret_cast<char*>(&reinterpret_cast<UnkModelPartEntry_b50*>(entry)->field_0x10), name.Str());
    if (UnkModel* model = reinterpret_cast<UnkModelUpdater_l171a08*>(self)->model) {
        u64 hash;
        CRntString copy(*name.Str());
        fn_7100066630(&hash, &copy);
        fn_7100199420(model->field_0x138->field_0x78, &hash, value);
    }
}

void fn_710093a6d4(char* self, char* entry) {
    ShowPart(self, entry, false);
}

void fn_710093a780(char* self, char* entry) {
    ShowPart(self, entry, true);
}
