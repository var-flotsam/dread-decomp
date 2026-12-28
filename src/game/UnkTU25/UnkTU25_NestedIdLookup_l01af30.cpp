// Unit 25: the first step of resolving an AssetID through an asset path table
// (base/core/AssetPathTable.h): the AssetID its type's record gives the file path without a search
// (the record's path_overrides), or the empty AssetID when the table has no record for the type or
// the record no entry for the path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/core/AssetID.h"
#include "base/core/AssetPathTable.h"
#include "types.h"

using base::core::AssetID;
using base::core::AssetPathTable;
using base::core::AssetTypePaths;

AssetID fn_710001af30(AssetPathTable* table, const AssetID* key) {
    AssetID result;
    AssetTypePaths* record = table->types.Find(key->id);
    if (record == table->types.End())
        return result;
    AssetID* found = record->path_overrides.Find(key->path);
    if (found == record->path_overrides.End())
        return result;
    result.id = found->id;
    result.path = found->path;
    return result;
}
