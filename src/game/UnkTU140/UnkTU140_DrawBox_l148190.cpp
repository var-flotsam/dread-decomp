// Unit 140: builds the eight corners of a box centred on the origin and hands them, with a colour and
// a triangle or line index table, to the object's renderer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSceneObject.h"
#include "game/UnkTrailColor_ovb0137.h"
#include "game/UnkTU140.h"
#include "types.h"

struct UnkVec3_148190 {
    f32 x;
    f32 y;
    f32 z;
};

template <typename T>
struct UnkSpan_148190 {
    UnkSpan_148190(const T* data_, u64 count_) : data(data_), count(count_) {}

    const T* data;
    u64 count;
};

__attribute__((visibility("hidden"))) extern u8 g_unk_7101a1cc60[];
__attribute__((visibility("hidden"))) extern u8 g_unk_7101a1cc30[];

bool fn_71001be46c(UnkSceneObjectSub* renderer, u32 kind, u32 primitive,
                   UnkSpan_148190<UnkVec3_148190>* vertices,
                   UnkSpan_148190<UnkTrailColor_ovb0137>* colors, UnkSpan_148190<u8>* indices);

bool fn_7100148190(UnkSceneObject* self, u32 kind, UnkTrailColor_ovb0137 color, u32 mode, f32 sizeX,
                   f32 sizeY, f32 sizeZ) {
    const f32 minX = sizeX * -0.5f;
    const f32 minY = sizeY * -0.5f;
    const f32 maxX = sizeX * 0.5f;
    const f32 maxY = sizeY * 0.5f;
    const f32 maxZ = sizeZ * 0.5f;
    const f32 minZ = sizeZ * -0.5f;

    UnkVec3_148190 corners[8] = {
        {minX, minY, maxZ}, {maxX, minY, maxZ}, {maxX, maxY, maxZ}, {minX, maxY, maxZ},
        {minX, minY, minZ}, {maxX, minY, minZ}, {maxX, maxY, minZ}, {minX, maxY, minZ},
    };
    if (mode == 1) {
        UnkSpan_148190<UnkVec3_148190> vertices(corners, 8);
        UnkSpan_148190<UnkTrailColor_ovb0137> colors(&color, 1);
        UnkSpan_148190<u8> triangles(g_unk_7101a1cc60, 0x24);
        return fn_71001be46c(self->field_0x130, kind, 1, &vertices, &colors, &triangles);
    }
    UnkSpan_148190<UnkVec3_148190> vertices(corners, 8);
    UnkSpan_148190<UnkTrailColor_ovb0137> colors(&color, 1);
    UnkSpan_148190<u8> lines(g_unk_7101a1cc30, 0x18);
    return fn_71001be46c(self->field_0x130, kind, 4, &vertices, &colors, &lines);
}
