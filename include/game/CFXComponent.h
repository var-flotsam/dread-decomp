#pragma once

// CFXComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2712,
// 0x710114d604-0x7101158410). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkFXEffectEntry_l153c6c;
struct UnkFXEffectList_l153c6c;
struct UnkFXComponent_ovb51;
struct UnkFXList_l1579c8;
void fn_71011579c8(UnkFXList_l1579c8* self, u32 capacity);  // Grows the list to `capacity` (fn_71011579c8.cpp).
extern void* g_unk_7101cb38a8[];  // A vtable of the unit's string-id lists (fn_7101157b48.cpp).

struct UnkFXComponent_b0052;
struct UnkPart;
struct UnkFxObject_ovb0041;
struct UnkObject;
struct UnkRinkaControl_ovb0090;
struct UnkRinkaControl_ruc;
struct UnkRinkaEntry_ruc;
struct UnkWorld;
bool fn_710114e680(UnkObject*, u8);
void fn_710115596c(UnkRinkaControl_ruc*, void*);
void fn_710114ffb8(UnkRinkaControl_ruc*, u64 hash, bool on, bool start);  // an effect by its name's hash
void fn_710115372c(UnkWorld* world);
char* fn_71011520a8(char* p0, u32 p1, char* p2, u32 p3);
void CFXComponent_AddNamedEffect(UnkRinkaControl_ovb0090* self, UnkFxObject_ovb0041* fx, UnkRinkaEntry_ruc** table, void* a, u32 b);
void fn_7101152c0c(UnkObject* self, void* effect, bool on, bool restart);
void fn_7101153c6c(void* object, void* effect);
extern void* g_unk_7101cb38e8[];
UnkPart* fn_7101152b90(UnkWorld* world, u64 hash);  // The part whose name has this hash, null when there is none.
void fn_710114fe8c(UnkWorld* world, u64 hash, bool on, bool restart);
bool fn_710114e668(UnkObject*, u8);
bool fn_710115217c(void* object, void* effect, u32 a, u32 b, const base::global::CStrId* name, const base::math::CVector3D& offset, const base::math::CVector3D& rotation, void* extra);
// fn_710115217c's counterpart for an effect whose place is not looked up by a name of its own.
void fn_7101154024(void* object, void* effect, u32 part, const base::math::CVector3D& offset, const base::math::CVector3D& rotation, const char* anchor);
void fn_71011531cc(UnkFXComponent_b0052* self, u32 flag, __attribute__((noescape)) void* arg, f32 value);
void fn_710115351c(UnkFXComponent_b0052* component);
void fn_710115399c(UnkFXComponent_ovb51* self, void* item, f32 value);
void* fn_7101156c6c(char* array, void* it);
void fn_710115649c(void* p);
// Erases an entry of the effect list (the last one takes its place) and returns its position.
UnkFXEffectEntry_l153c6c* fn_7101157dbc(UnkFXEffectList_l153c6c* self, UnkFXEffectEntry_l153c6c* entry);
void fn_7101150180(UnkFXComponent_ovb51* self);
void fn_7101152008(void* p, bool value);
