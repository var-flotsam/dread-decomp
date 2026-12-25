#pragma once

// UnkTU108: functions and globals of this translation unit that other files use (tools/tu_map.py unit 108,
// 0x7100110c54-0x71001239b0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkPathCopy_b0255;
struct UnkUnit108List_A1_b73;
struct UnkUnit108Point_A1_b73;
struct UnkMatrix44_7100078c9c;
struct UnkStruct_0x48;
struct UnkPolygon108;
struct UnkPointSet_b61;
struct UnkShakernautArea_b65a4;
struct UnkArgObj;
struct UnkEntry;
struct UnkInsertTarget;
struct UnkPart0;
struct UnkPartsRecord;
struct UnkPolygon109;
struct UnkPolygon2D;
struct UnkPolygon_b61;
struct UnkTarget108;
struct UnkTileOutline;
struct UnkVec3;
struct UnkVec3_71003e6530;
void* fn_710011dac0(UnkPartsRecord* self, const UnkPartsRecord* other);
bool fn_7100116de0(UnkEntry* entry, void* arg, bool a, bool b, f32 scale);
void* fn_7100118b94(void* sink, UnkVec3_71003e6530* point);
void fn_710011d8b4(UnkPart0* self, const UnkPart0* other);
bool fn_7100117aa8(UnkPolygon109* polygon, void* query, f32 distance);
void ReversePolygonVertexXYOrder(UnkPolygon_b61* self);
void fn_7100119b88(UnkPolygon2D* self);
void ResolvePendingPolygonWinding(UnkTarget108* target);
void fn_7100119f98(UnkTileOutline* outline, bool);
void fn_7100122b2c(UnkInsertTarget* self, const UnkArgObj* point, u32 index);
bool fn_71001176e8(UnkShakernautArea_b65a4* area, const base::math::CVector2D* pos, u32* out, void* filter, u32 flags, f32 radius);
void fn_710011ddc0(base::reflection::CFunction* fn);
void* fn_7100118950(UnkPointSet_b61* self, u32 index);
extern base::reflection::CType g_type_base_spatial_SSegmentData;
u32 fn_71001186d8(const UnkPolygon108* poly, u32 index, const base::math::CVector2D* v);
// A probe's result point; copied through a user copy constructor, so it comes back in memory.
struct UnkProbePoint_l9e6684 {
    f32 x;
    f32 y;
    UnkProbePoint_l9e6684() {}
    UnkProbePoint_l9e6684(const UnkProbePoint_l9e6684& o) : x(o.x), y(o.y) {}
};
UnkProbePoint_l9e6684 fn_71001182bc(UnkStruct_0x48* polygon, f32 step, const base::math::CVector2D& origin, const base::math::CVector2D& dir, const UnkMatrix44_7100078c9c& xf);
f32 fn_7100110ca8(char* point, char* plane);
bool fn_7100118b1c(const UnkUnit108List_A1_b73* self, const UnkUnit108Point_A1_b73* p, f32 r);
bool fn_7100118ef0(UnkPathCopy_b0255* path, void* target);
bool fn_7100118d4c(const UnkPolygon2D* polygon);
