// CLightManager's unit (2556): removes the entry an object's file path names from the manager's map of
// path-keyed entries, when the entry is not in use: it is released (fn_7100019fc0), unlinked from its bucket
// chain and from the list of all entries, destroyed and freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCache.h"
#include "base/UnkStrIdPathPair.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CLightManager.h"
#include "game/UnkLightManager.h"
#include "game/UnkPathPairTemp_b45a1.h"
#include "game/UnkTU25.h"
#include "game/UnkTU2528.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::StringPoolEntry;

struct UnkDevicePath_ovb0109;

struct UnkLightManager_le0b2f8;

struct UnkLightSource_le0b2f8 {
    u8 pad_0x0[0x8];
    CFilePathStrId path;  // 0x8
};

// The id and path pair read as a device path.
inline const UnkDevicePath_ovb0109* AsDevicePath(const UnkPathPairTemp_b45a1& pair) {
    return reinterpret_cast<const UnkDevicePath_ovb0109*>(&pair);
}

// CLEANUP(steering): union: UnkPathId_ovb0109 holds its id in one, so the id is built and released as here.
void fn_7100e0b2f8(UnkLightManager_le0b2f8* manager, UnkLightSource_le0b2f8* source) {
    UnkLightManager* self = reinterpret_cast<UnkLightManager*>(manager);
    if (!source)
        return;
    CFilePathStrId key = fn_7100d9b3e0(fn_710008dd5c(AsDevicePath(fn_710001ab24(&source->path))));
    if (!self->entries.Contains(key.data))
        return;
    UnkLightNode_ovb0060* n = self->entries.At(key.data);
    if (n->value.users == 0) {
        fn_7100019fc0(&n->value, false);
        self->entries.Erase(key.data);
    }
}
