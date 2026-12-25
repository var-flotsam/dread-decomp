// The map menu's unit (tools/tu_map.py unit 1689, hint GUI::CMapMenuController): steps the title's fade and, once it
// is faded out (or at once), shows the scenario waiting at +0x4a0: its name, its gamma-corrected colour and how much of
// it is explored; then sets the three widgets' alpha.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../game_s7/UnkGuiS7.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkOneVector3.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StrIdBase;

struct UnkMapMenu_lb3d2c8;
s32 fn_7100dfbba8(void* unused, const CStrId* id);  // How much of a scenario is explored, in percent.

// The scenarios' names, one per scenario.
extern StrIdBase g_unk_7172763c80;
extern StrIdBase g_unk_7172763c88;
extern StrIdBase g_unk_7172763c90;
extern StrIdBase g_unk_7172763c98;
extern StrIdBase g_unk_7172763ca0;
extern StrIdBase g_unk_7172763ca8;
extern StrIdBase g_unk_7172763cb0;
extern StrIdBase g_unk_7172763cb8;
extern StrIdBase g_unk_7172763cc0;

// A counted reference to a widget: the widget is at +0x10.
struct UnkTitleRef {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* object;
};

struct UnkMapTitle {
    u8 pad_0x0[0x234];
    s32 field_0x234;  // the menu's mode: 2 shows no percentage
    u8 pad_0x238[0xc0];
    UnkTitleRef* name_label;  // 0x2f8
    u8 pad_0x300[0x70];
    UnkTitleRef* field_0x370;
    UnkTitleRef* percent_label;  // 0x378
    UnkTitleRef* field_0x380;
    u8 pad_0x388[0x38];
    u8 fade[0xd0];    // 0x3c0
    f32 alpha;        // 0x490
    CStrId shown;     // 0x498: the scenario the title shows
    CStrId waiting;   // 0x4a0: the one it is to show
};
static_assert(__builtin_offsetof(UnkMapTitle, name_label) == 0x2f8, "layout");
static_assert(__builtin_offsetof(UnkMapTitle, field_0x370) == 0x370, "layout");
static_assert(__builtin_offsetof(UnkMapTitle, alpha) == 0x490, "layout");
static_assert(__builtin_offsetof(UnkMapTitle, waiting) == 0x4a0, "layout");

// A text built out of line.
struct UnkPercentText {
    u8 str[0x30];

    CRntString* Str() { return reinterpret_cast<CRntString*>(str); }
    explicit UnkPercentText(s32 percent) {
        fn_710007e6c4(str);
        fn_710007f634(str, percent);
        CRntString_AppendCString(str, "%");
    }
    ~UnkPercentText() { CRntString_Destroy(Str()); }
};

struct UnkTitleColor {
    f32 r, g, b, a;
};

static inline UnkGuiDisplayObject* TargetOf(UnkTitleRef* ref) {
    return ref ? ref->object : nullptr;
}

static inline const char* Text(const CRntString* str) {
    return str->data ? str->data : g_empty_text;
}

static inline const base::math::CVector3D* MapColors() {
    return reinterpret_cast<const base::math::CVector3D*>(&g_tunable_minimap_manager);
}

// The colour of a scenario on the map, white for an unknown one.
static inline const base::math::CVector3D& ScenarioColor(const CStrId& scenario) {
    const void* kind = scenario.data;
    if (kind == g_unk_71727c7fe8.data)
        return MapColors()[46];
    if (kind == g_unk_71727c7ff0.data)
        return MapColors()[47];
    if (kind == g_unk_71727c7ff8.data)
        return MapColors()[48];
    if (kind == g_unk_71727c8000.data)
        return MapColors()[49];
    if (kind == g_unk_71727c8008.data)
        return MapColors()[50];
    if (kind == g_unk_71727c8010.data)
        return MapColors()[51];
    if (kind == g_unk_71727c8018.data)
        return MapColors()[52];
    if (kind == g_unk_71727c8020.data)
        return MapColors()[53];
    return kind == g_unk_71727c8028.data ? MapColors()[54] : g_vector3d_one;
}

// The name shown for a scenario; an unknown one shows itself.
static inline const StrIdBase& ScenarioName(const CStrId& scenario) {
    if (scenario.data == g_unk_71727c7fe8.data)
        return g_unk_7172763c80;
    if (scenario.data == g_unk_71727c7ff0.data)
        return g_unk_7172763c88;
    if (scenario.data == g_unk_71727c7ff8.data)
        return g_unk_7172763c90;
    if (scenario.data == g_unk_71727c8000.data)
        return g_unk_7172763c98;
    if (scenario.data == g_unk_71727c8008.data)
        return g_unk_7172763ca0;
    if (scenario.data == g_unk_71727c8010.data)
        return g_unk_7172763ca8;
    if (scenario.data == g_unk_71727c8018.data)
        return g_unk_7172763cb0;
    if (scenario.data == g_unk_71727c8020.data)
        return g_unk_7172763cb8;
    if (scenario.data == g_unk_71727c8028.data)
        return g_unk_7172763cc0;
    return scenario;
}

// An id's text, counting the read.
static inline const CRntString& IdText(const StrIdBase& id) {
    ++id.data->reads;
    return id.data->string;
}

static inline UnkTitleColor GammaCorrected(const base::math::CVector3D& color) {
    f32 r = color.x;
    f32 g = color.y;
    f32 b = color.z;
    f32 gamma_r = powf(r, 1.0f / 2.2f);
    f32 gamma_g = powf(g, 1.0f / 2.2f);
    f32 gamma_b = powf(b, 1.0f / 2.2f);
    return {gamma_r, gamma_g, gamma_b, 1.0f};
}

static inline s32 ExploredPercent(UnkGameManager* manager, CStrId scenario) {
    return fn_7100dfbba8(manager, &scenario);
}

void fn_7100b40f2c(UnkMapMenu_lb3d2c8* menu, bool instant, f32 delay) {
    UnkMapTitle* self = reinterpret_cast<UnkMapTitle*>(menu);
    if (!TargetOf(self->name_label))
        return;
    fn_7100eb7470(self->fade, delay);
    if (self->waiting.data != &g_string_pool->empty && (self->alpha == 0.0f || instant)) {
        fn_71011ec424(TargetOf(self->name_label), IdText(ScenarioName(self->waiting)));
        fn_71011cd5a0(TargetOf(self->name_label));
        UnkTitleColor color = GammaCorrected(ScenarioColor(self->waiting));
        unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(TargetOf(self->name_label)),
                               reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
        bool has_percent = self->waiting.data != g_unk_71727c8028.data;
        fn_71011cdc30(TargetOf(self->field_0x370), has_percent);
        if (self->field_0x234 != 2 && TargetOf(self->percent_label)) {
            s32 percent = ExploredPercent(g_unk_7101d47310, self->waiting);
            UnkPercentText text(percent);
            fn_71011ec424(TargetOf(self->percent_label), CRntString(Text(text.Str())));
            fn_71011cd5a0(TargetOf(self->percent_label));
        }
        fn_7100eb7358(self->fade, 1, instant);
        self->shown = self->waiting;
        self->waiting.Reset();
    }
    fn_71011cfba8(TargetOf(self->name_label), self->alpha);
    fn_71011cfba8(TargetOf(self->field_0x380), self->alpha);
    fn_71011cfba8(TargetOf(self->percent_label), self->alpha);
}
