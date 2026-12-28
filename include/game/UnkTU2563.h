#pragma once

// UnkTU2563: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2563,
// 0x7100e31c18-0x7100e65204). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRecord60_7100e5493c;
struct UnkRec60IdArray_b0223;
struct UnkArraysRecord;
struct UnkDashMesh;
struct UnkPolyValues;
struct UnkPolyVector;
struct UnkRecord60;
struct UnkRecord60Array;
void fn_7100e4a1d0(UnkRecord60* record);  // Destructor.
UnkArraysRecord* fn_7100e4f444(UnkArraysRecord* self, const UnkArraysRecord* other);  // operator=.
UnkPolyVector* fn_7100e4e898(UnkPolyVector* self, const UnkPolyVector* other);
void fn_7100e4e310(char* self);
void fn_7100e4fd1c(UnkRecord60* self, const UnkRecord60* other);
void ReserveRecord60AndPointerArrays(UnkRecord60Array*, u32);
void fn_7100e4ea08(UnkPolyVector* self, const UnkPolyValues* value);  // PushBack.
void fn_7100e56814(void*, u32);
extern void* g_unk_7101aa9d38[];
// Grows both arrays to `capacity`.
void fn_7100e5ba88(void*, u32);
// Brings the mesh's bounds up to date with its vertices (their x and y).
void fn_7100e3e1c0(UnkDashMesh* mesh);
void fn_7100e4efa0(UnkRec60IdArray_b0223* table);

// CMinimapData's out-of-line table clears (fn_7100e4ee60, fn_7100e4ed10, fn_7100e4eb8c).
template <class Value>
struct UnkIdRecordTable;
struct UnkIdRecord28;
template <class Record>
struct UnkRecordIdArray;
struct UnkRecordA8_e4ed10;
struct UnkRecord80;
struct UnkRecord80_7100e4ed10;
void fn_7100e4ee60(UnkIdRecordTable<UnkIdRecord28>* self);
void fn_7100e4ed10(UnkRecordIdArray<UnkRecordA8_e4ed10>* self);
void fn_7100e4eb8c(UnkRecordIdArray<UnkRecord80_7100e4ed10>* self);
extern void* g_unk_7101aa9cf8[];
extern char g_unk_71727c4670[];
UnkRecord60_7100e5493c* fn_7100e44f58(void* self, const u64* key);
