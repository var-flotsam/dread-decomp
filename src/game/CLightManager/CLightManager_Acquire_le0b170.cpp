// CLightManager's unit (2556): looks up the entry a device path names in the manager's map of path-keyed
// entries and returns a handle to its resource, counting one more user; an empty handle when the path is
// empty or not in the map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkIdPathPair.h"
#include "base/UnkStrIdPathPair.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkLightManager.h"
#include "game/UnkPathPairTemp_b45a1.h"
#include "game/UnkTU25.h"
#include "game/UnkTU2528.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;

struct UnkDevicePath_ovb0109;

struct UnkLightManager_le0b170;

// A device path: the device's name and the path on it.
struct UnkLightPath_le0b170;

// A counted reference to an entry's resource, returned in memory.
struct UnkLightHandle_le0b170 {
    UnkLightValue_ovb0060* res;

    UnkLightHandle_le0b170() = default;
    explicit UnkLightHandle_le0b170(UnkLightValue_ovb0060* r) : res(r) {}
    UnkLightHandle_le0b170(const UnkLightHandle_le0b170& other);
};

// The id and path pair read as a device path.
inline const UnkDevicePath_ovb0109* AsDevicePath(const UnkPathPairTemp_b45a1& pair) {
    return reinterpret_cast<const UnkDevicePath_ovb0109*>(&pair);
}

// CLEANUP(steering): union: UnkPathId_ovb0109 holds its id in one, so the id is built and released as here.
UnkLightHandle_le0b170 fn_7100e0b170(UnkLightManager_le0b170* manager, UnkLightPath_le0b170* path) {
    UnkLightManager* self = reinterpret_cast<UnkLightManager*>(manager);
    const UnkIdPathPair* ids = reinterpret_cast<const UnkIdPathPair*>(path);
    if (ids->id.data == &g_string_pool->empty || ids->path.data == &g_file_path_pool->empty)
        return UnkLightHandle_le0b170();
    CFilePathStrId key = fn_7100d9b3e0(fn_710008dd5c(AsDevicePath(fn_710001ab24(path))));
    UnkLightNode_ovb0060* n = self->entries.Find(key.data);
    if (!n)
        return UnkLightHandle_le0b170();
    ++n->value.users;
    return UnkLightHandle_le0b170(&n->value);
}
