// CCharClassWaterPoolComponent unit (tools/tu_map.py unit 1396): float getters reading entry +0xcf8 or +0xcfc of
// the per-frame float array at +0xd00 (fn_71000d4a50, the accessor from src/game/UnkFrameSource.cpp), or
// -1 when the array is empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU83.h"
#include "game/UnkWaterPool.h"
#include "types.h"

template <class T>
struct UnkFrameVector;

f32 fn_7100909ca4(UnkWaterPool1396* pool) {
    UnkWaterPool* self = reinterpret_cast<UnkWaterPool*>(pool);
    if (self->field_0xd00.count == 0)
        return -1.0f;
    return *fn_71000d4a50(reinterpret_cast<UnkFrameVector<f32>*>(&self->field_0xd00), self->field_0xcf8);
}

f32 fn_7100909e08(UnkWaterPool1396* pool) {
    UnkWaterPool* self = reinterpret_cast<UnkWaterPool*>(pool);
    if (self->field_0xd00.count == 0)
        return -1.0f;
    return *fn_71000d4a50(reinterpret_cast<UnkFrameVector<f32>*>(&self->field_0xd00), self->field_0xcfc);
}
