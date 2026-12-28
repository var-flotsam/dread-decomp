// CLogicCamera's unit (tools/tu_map.py unit 2655): sets a logic camera up from a property bag: its controller's id,
// whether it is static, its position, direction and field of view, its extra distances and its interpolation. A
// value the bag does not hold gets its default.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_aca57c/UnkBufferString.h"
#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/PropertyBag.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU56.h"
#include "reflected/CLogicCamera.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::Vector3;

// The names of the values, built by the unit's static initialiser (CLogicCamera_StaticInit_l0532e0.cpp).
extern const CStrId g_unk_71729fdfd8 __attribute__((visibility("hidden")));  // "Controller"
extern const CStrId g_unk_71729fdfe0 __attribute__((visibility("hidden")));  // "Static"
extern const CStrId g_unk_71729fdfe8 __attribute__((visibility("hidden")));  // "Position"
extern const CStrId g_unk_71729fdff0 __attribute__((visibility("hidden")));  // "Dir"
extern const CStrId g_unk_71729fdff8 __attribute__((visibility("hidden")));  // "FovX"
extern const CStrId g_unk_71729fe000 __attribute__((visibility("hidden")));  // "MinExtraZDist"
extern const CStrId g_unk_71729fe008 __attribute__((visibility("hidden")));  // "MaxExtraZDist"
extern const CStrId g_unk_71729fe010 __attribute__((visibility("hidden")));  // "DefaultInterp"

// A string with 0x80 bytes of inline storage, built from another string.
struct UnkText_l051784 : UnkBufferString<0x80, g_unk_7101a1b750> {
    explicit UnkText_l051784(const CRntString& text) { CRntString_Assign(Str(), &text); }
};

// The record of the value with the name key `key`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l051784(PropertyBag& bag, u64 key) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

// Reads the value called `name` when the bag holds one of that kind.
template <u32 Kind, class T>
static inline bool ReadValue_l051784(PropertyBag* bag, const CStrId& name, T* out) {
    PropertyRecord* record = FindRecord_l051784(*bag, name.data->Key());
    if (record == &bag->records.data[bag->records.count] || record->kind != Kind)
        return false;
    CRntFile_Seek(&bag->stream, record->position, 0);
    fn_710007c70c(&bag->stream, out, sizeof(T));
    return true;
}

static inline bool ReadText_l051784(PropertyBag* bag, const CStrId& name, UnkText_l051784* out) {
    PropertyRecord* record = FindRecord_l051784(*bag, name.data->Key());
    if (record == &bag->records.data[bag->records.count] || record->kind != 's')
        return false;
    CRntFile_Seek(&bag->stream, record->position, 0);
    char text[0x100];
    fn_710007ca94(&bag->stream, text);
    CRntString_AssignCString(out->Str(), text);
    return true;
}

// The id's text; counts a read of it.
static inline const CRntString& Text_l051784(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

// Not static: a static function would be given the id's value in place of its address.
inline void SetUpCamera_l051784(CLogicCamera* camera, const CStrId& controller, bool is_static,
                                const Vector3& position, const Vector3& dir, f32 fov_x, f32 min_extra_z,
                                f32 max_extra_z, f32 default_interp) {
    camera->sControllerID = controller;
    camera->bStatic = is_static;
    reinterpret_cast<Vector3&>(camera->v3Position) = position;
    reinterpret_cast<Vector3&>(camera->v3Dir) = dir;
    camera->fFovX = fov_x;
    camera->fMinExtraZDist = min_extra_z;
    camera->fMaxExtraZDist = max_extra_z;
    camera->fDefaultInterp = default_interp;
}

void fn_7101051784(void* self, PropertyBag* bag) {
    UnkText_l051784 controller(Text_l051784(GameManagerIdTable().field_0x17e0));
    bool is_static = false;
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 dir(0.0f, 0.0f, -1.0f);
    f32 fov_x = 45.0f;
    f32 min_extra_z = 0.0f;
    f32 max_extra_z = 0.0f;
    f32 default_interp = -1.0f;
    ReadText_l051784(bag, g_unk_71729fdfd8, &controller);
    ReadValue_l051784<'b'>(bag, g_unk_71729fdfe0, &is_static);
    ReadValue_l051784<'v'>(bag, g_unk_71729fdfe8, &position);
    ReadValue_l051784<'v'>(bag, g_unk_71729fdff0, &dir);
    ReadValue_l051784<'f'>(bag, g_unk_71729fdff8, &fov_x);
    ReadValue_l051784<'f'>(bag, g_unk_71729fe000, &min_extra_z);
    ReadValue_l051784<'f'>(bag, g_unk_71729fe008, &max_extra_z);
    ReadValue_l051784<'f'>(bag, g_unk_71729fe010, &default_interp);
    SetUpCamera_l051784(static_cast<CLogicCamera*>(self), CStrId(*controller.Str(), true), is_static, position, dir,
                        fov_x, min_extra_z, max_extra_z, default_interp);
}
