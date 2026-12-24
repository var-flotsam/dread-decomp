// A lookup in the CCameraComponent unit (unit 2691 of tools/tu_map.py): the camera controller an id
// names in the holder's map of parallel arrays at +0x80 (base/UnkParallelFind.h), or null.
#include "base/UnkParallelFind.h"
#include "game/CCameraComponent.h"
#include "game/UnkCameraCtrl.h"
#include "reflected/CCameraComponent.h"

UnkCameraCtrl* fn_71010e389c(CCameraComponent* holder, void* key) {
    return reinterpret_cast<UnkCameraCtrl*>(
        UnkParallelFind(&holder->field_0x80, *static_cast<const base::global::CStrId*>(key)));
}
