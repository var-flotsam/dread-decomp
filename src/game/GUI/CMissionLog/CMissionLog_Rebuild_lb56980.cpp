// GUI::CMissionLog (unit 1706): rebuilds the log from the game's blackboards: reads the event and tutorial
// records back, adds the first event when there is none, shows the tutorials as one text and the events as the
// list's buttons, and drops the buttons left over; and records one entry (fn_7100b58f24). The makers of a button (fn_7100b59574) and of its name and text
// (fn_7100b599f0) stand here too: the compiler uses what it knows of them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/UnkNodeOwner.h"
#include "base/WideString.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CMissionLog.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkItemProperties.h"
#include "game/UnkMainMenuSlots.h"
#include "game/UnkMissionLog.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU57.h"
#include "base/UnkNamedRegistry.h"
#include "base/math/CVector.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkTU2747.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CDialogComposition.h"
#include "game/CTutoEnterLogicAction.h"
#include "game/CChozoCommanderAIComponent.h"
#include "base/global/timeline/UnkWideStr_0x20.h"
#include "game/UnkIngameMenuMsg.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkMissionLogList_ovb0079;
struct UnkObject_lb30fa0;

extern CStrId g_unk_71727650a8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727650b0 __attribute__((visibility("hidden")));  // the first event's name

void fn_7100066a14(void*);
char* fn_7100067204(char* p0, char* p1);
bool CMissionLog_StoreEntryListsInBlackboards(UnkMissionLog* self, bool flag);
void fn_7100b59c4c(UnkMissionLogList_ovb0079* self, const UnkMissionLogList_ovb0079* other);

struct UnkMissionLogRequest {
    s32 kind;
    CStrId id;
};

struct UnkMissionLogList {
    u8 pad_0x0[0x1c8];
    s32 count;  // 0x1c8
};

struct UnkMissionLogEntry_b59574 {
    u8 pad_0x0[0x8c];
    f32 width;   // 0x8c
    f32 height;  // 0x90
};

struct UnkMissionLogSelf {
    u8 pad_0x0[0x238];
    UnkMissionLogList* list;  // 0x238
};

UnkMissionLogEntry_b59574* fn_71011c08e4(UnkMissionLogList* list, CStrId* id, s32 mode, bool flag);

// CLEANUP(steering): union: holds the request's id, which is built and released by hand
void fn_7100b59574(UnkMissionLogSelf* self, UnkMissionLogRequest* request, bool flag) {
    if (request->kind == 2)
        return;
    UnkMissionLogList* list = self->list;
    s32 count = list->count;
    union IdStorage {
        CStrId id;
        IdStorage() {}
        ~IdStorage() {}
    } storage;
    new (&storage.id) CStrId(request->id);
    UnkMissionLogEntry_b59574* entry = fn_71011c08e4(list, &storage.id, 2, flag);
    storage.id.~CStrId();
    UnkGuiEvent event;
    s32 next = count + 1;
    {
        s32 kind = 0x2b;
        fn_710120235c(&event, reinterpret_cast<UnkGuiDisplayObject*>(self), &kind, nullptr);
    }
    (*reinterpret_cast<void (***)(UnkMissionLogEntry_b59574*, UnkGuiEvent*)>(entry))[0xd8 / 8](entry, &event);
    base::math::CVector2D size;
    f32 height = entry->height;
    UnkGuiDisplayObject* object = reinterpret_cast<UnkGuiDisplayObject*>(self->list);
    height *= static_cast<f32>(next);
    size.x = entry->width;
    size.y = height;
    fn_71011cf8d0(object, &size);
    fn_7101202488(&event);
}

struct UnkMissionLogName_ovb0079;

struct UnkMissionLogButton_ovb0079 {
    u8 unk_0x0[0x130];
    CStrId field_0x130;
};

struct UnkMissionLogName_ovb0079 {
    const char* data;
    u8 unk_0x8[0x28];
};

struct UnkMissionLogButtonText_ovb0079 {
    u64 field_0x0;
    CStrId text;
};

void fn_7100b599f0(void* self, u32 index, const UnkMissionLogButtonText_ovb0079* text,
                   UnkMissionLogButton_ovb0079* button) {
    if (!button)
        return;
    UnkMissionLogName_ovb0079 name;
    CRntString_ConstructFromCString(reinterpret_cast<base::UnkNamedEntry*>(&name), "Button");
    fn_710007f688(&name, index);
    {
        CStrId id(name.data ? name.data : g_empty_text, true);
        button->field_0x130 = id;
    }
    fn_71011ecfbc(static_cast<UnkGuiLabel*>(fn_71011c08dc(button)), text->text);
    CRntString_Destroy(reinterpret_cast<CRntString*>(&name));
}

// A record's list of string ids, whose growth moves the ids over, releasing the moved-from ones.
struct UnkIdList_lb56980 : CRntVector<CStrId> {
    explicit UnkIdList_lb56980(u32 flags) : CRntVector<CStrId>(flags) {}
    UnkIdList_lb56980(const UnkIdList_lb56980& other) : CRntVector<CStrId>(SettingsOf(), other) {
        MoveReserve(other.capacity);
        for (const CStrId *p = other.data, *last = p + other.count; p != last; ++p)
            Append(*p);
    }
    ~UnkIdList_lb56980() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].~CStrId();
            CStrId* p = data;
            count = 0;
            allocator->Free(p);
            capacity = 0;
        }
    }

    void MoveReserve(u32 n) {
        if (capacity < n) {
            CStrId* p = static_cast<CStrId*>(allocator->Allocate((u64)n * sizeof(CStrId), 8, flags));
            if (CStrId* old = data) {
                u64 j = 0;
                for (u32 i = 0; i < count; ++i, ++j, ++old) {
                    CStrId::MoveConstruct(&p[j], *old);
                    old->Reset();
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    void Append(const CStrId& id) {
        u32 new_capacity = capacity;
        u32 n = count;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        MoveReserve(new_capacity);
        new (&data[count]) CStrId(id);
        ++count;
    }
};

// One entry of the log: its kind (2: a tutorial), its text's name and the ids it came with.
struct UnkLogRecord_lb56980 {
    u32 kind;
    CStrId id;
    UnkIdList_lb56980 ids;

    UnkLogRecord_lb56980(u32 kind, CStrId id) : kind(kind), id(id), ids(0xc) {}
};
static_assert(sizeof(UnkLogRecord_lb56980) == sizeof(UnkElem38), "layout");

using UnkLogRecords_lb56980 = UnkElemArray<UnkLogRecord_lb56980>;

// Destroys an array's records, keeping the array.
static inline void ClearRecords(UnkElem38Array* records) {
    for (u64 i = 0; i < records->count; ++i)
        reinterpret_cast<UnkLogRecord_lb56980*>(&records->data[i])->~UnkLogRecord_lb56980();
    records->count = 0;
}

struct UnkListEntry_lb56980 {
    UnkGuiDisplayObject* object;
    UnkListEntry_lb56980* next;
};

template <u32 Next>
inline void UnkKeepNode_lb56980(UnkListNode<Next>*) {}

// A container's children: a pooled list of nodes (base/UnkNodeOwner.h).
struct UnkChildren_lb56980 : UnkNodeOwner<UnkListNode<8>, UnkKeepNode_lb56980<8>> {
    UnkChildren_lb56980(const UnkChildren_lb56980& other) {
        fn_7100b59c4c(reinterpret_cast<UnkMissionLogList_ovb0079*>(this),
                      reinterpret_cast<const UnkMissionLogList_ovb0079*>(&other));
    }
    ~UnkChildren_lb56980() {
        Destroy(reinterpret_cast<void**>(g_unk_7101a9d490), reinterpret_cast<void**>(g_unk_7101a9d4b0));
    }

    UnkListEntry_lb56980* const* Head() const { return reinterpret_cast<UnkListEntry_lb56980* const*>(&field_0x10); }

    // The node at `index`, or null when the list is shorter.
    UnkListEntry_lb56980* NodeAt(u32 index) const {
        u32 count = field_0x8;
        if (count > index) {
            UnkListEntry_lb56980* const* link = Head();
            for (u32 i = 0; i < count; ++i) {
                UnkListEntry_lb56980* node = *link;
                if (i == index)
                    return node;
                link = &node->next;
            }
        }
        return nullptr;
    }
    // The object at `index`, which must be in the list.
    UnkGuiDisplayObject* ObjectAt(u32 index) const {
        UnkListEntry_lb56980* node = *Head();
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node->object;
    }
};

// The list that shows the events.
struct UnkLogEventList_lb56980 : UnkGuiDisplayObject {
    u8 pad_0x198[0x1c0 - 0x198];
    UnkChildren_lb56980 children;  // 0x1c0
};
static_assert(__builtin_offsetof(UnkLogEventList_lb56980, children) == 0x1c0, "layout");

struct UnkMissionLog_lb56980 : UnkGuiDisplayObject {
    u8 pad_0x198[0x238 - 0x198];
    UnkLogEventList_lb56980* event_list;  // 0x238
    UnkGuiLabel* tutorial_label;          // 0x240
    UnkLogRecords_lb56980 events;         // 0x248
    UnkLogRecords_lb56980 tutorials;      // 0x270
    u8 pad_0x298[0x2a4 - 0x298];
    bool field_0x2a4;
};
static_assert(__builtin_offsetof(UnkMissionLog_lb56980, events) == 0x248, "layout");
static_assert(__builtin_offsetof(UnkMissionLog_lb56980, field_0x2a4) == 0x2a4, "layout");

// The game manager's current profile name.
struct UnkGameManagerProfile_lafa6ec {
    u8 pad_0x0[0x7f0];
    CRntString profile;
};

// A slot's entry as this function reads it (game/UnkEntryData_b0235.h).
struct UnkSlotTime_lb56980 {
    u8 pad_0x0[0x8];
    f32 time;  // 0x8
};

// A text of 32-bit characters, as the labels take it.
struct UnkLogText_lb56980 : UnkGuiText {
    UnkLogText_lb56980() { fn_7100066a14(this); }
    explicit UnkLogText_lb56980(const char* text) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), text); }
    ~UnkLogText_lb56980() { fn_7100066e44(this); }

    bool IsEmpty() const {
        const char32_t* text = reinterpret_cast<const base::WideString*>(this)->characters;
        return !text || !*text;
    }
    void Append(const UnkLogText_lb56980& other) {
        fn_7100067204(reinterpret_cast<char*>(this), const_cast<char*>(reinterpret_cast<const char*>(&other)));
    }
};

static inline const CGameBBPropID& DefId_lb56980(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), g_empty_str_id);
    return qid;
}

// A section's property values, and the end of them.
static inline UnkReflValue* Values_lb56980(UnkPropertyArrays& properties) {
    return static_cast<UnkReflValue*>(properties.values);
}
static inline UnkReflValue* End_lb56980(UnkPropertyArrays& properties) {
    return &Values_lb56980(properties)[properties.count];
}

// The value stored under `name` in a section's properties, or the end of them.
static inline UnkReflValue* FindValue_lb56980(UnkPropertyArrays& properties, const CStrId& name) {
    for (u64 i = 0; i < properties.count; ++i)
        if (*reinterpret_cast<const u64*>(&properties.ids[i]) == *reinterpret_cast<const u64*>(&name))
            return &Values_lb56980(properties)[i];
    return End_lb56980(properties);
}

// Reads the records stored under `name` in the blackboard section `section` into `out`; false when the section,
// the property or its value is missing.
static inline bool ReadRecords_lb56980(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                                       UnkLogRecords_lb56980* out) {
    CBlackboard::CSection* s = fn_7101047270(blackboard, section);
    if (!s)
        return false;
    UnkPropertyArrays& properties = s->data.properties;
    UnkReflValue* v = FindValue_lb56980(properties, name.id);
    if (v == End_lb56980(properties))
        return false;
    const CType* type = v->type;
    if (!type)
        return false;
    void* p = v->by_reference == 1 || type->m_size > 8 ? v->data : v;
    if (!p)
        return false;
    const CType* list_type = reinterpret_cast<const CType*>(&g_unk_7172764a30);
    UnkTypedRef dst{list_type, out};
    UnkTypedRef src;
    fn_71000a16e0(&src, type, p);
    return fn_710009d7a8(list_type, &dst, &src);
}

static inline bool Equal(const CRntString& a, const CRntString& b) {
    return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&a), reinterpret_cast<const UnkCompared_0x30*>(&b));
}

// The main menu's save slot of the current profile.
static inline u32 ProfileSlot() {
    const CRntString& profile = reinterpret_cast<UnkGameManagerProfile_lafa6ec*>(g_unk_7101d47310)->profile;
    if (Equal(profile, fn_7100df703c(0)))
        return 0;
    if (Equal(profile, fn_7100df703c(1)))
        return 1;
    if (Equal(profile, fn_7100df703c(2)))
        return 2;
    return 0;
}

// Adds a record to the array of its kind and stores the arrays.
static inline void AddRecord(UnkMissionLog_lb56980* self, UnkLogRecord_lb56980 record) {
    UnkLogRecords_lb56980* records = record.kind != 2 ? &self->events : &self->tutorials;
    fn_7100b593d0(reinterpret_cast<UnkElem38Array*>(records), reinterpret_cast<const UnkElem38*>(&record));
    CMissionLog_StoreEntryListsInBlackboards(reinterpret_cast<UnkMissionLog*>(self), false);
}

// `object` when it is a GUI::CButton, else null.
static inline UnkGuiDisplayObject* AsButton(UnkGuiDisplayObject* object) {
    return object && fn_710009d50c(object->GetClass(), fn_71011be400()) ? object : nullptr;
}

// Shows a record on the list's button at `index`.
static inline void ShowRecord(UnkMissionLog_lb56980* self, u32 index, UnkLogRecord_lb56980 record) {
    UnkGuiDisplayObject* button = AsButton(self->event_list->children.ObjectAt(index));
    fn_7100b599f0(self, index, reinterpret_cast<const UnkMissionLogButtonText_ovb0079*>(&record),
                  reinterpret_cast<UnkMissionLogButton_ovb0079*>(button));
}

// Makes a new button for a record.
static inline void AddButton(UnkMissionLog_lb56980* self, UnkLogRecord_lb56980 record) {
    fn_7100b59574(reinterpret_cast<UnkMissionLogSelf*>(self), reinterpret_cast<UnkMissionLogRequest*>(&record), false);
}

void fn_7100b56980(UnkMissionLog_lb56980* self) {
    u32 button_count = self->event_list->children.field_0x8;
    ClearRecords(reinterpret_cast<UnkElem38Array*>(&self->events));
    ClearRecords(reinterpret_cast<UnkElem38Array*>(&self->tutorials));
    if (g_unk_71726bc570->field_0xb8)
        return;

    if (fn_7100deabc4(g_unk_7101d47310)) {
        CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
        ReadRecords_lb56980(blackboard, GameManagerIdTable().field_0x1be0, DefId_lb56980(g_unk_717275ace0),
                            &self->events);
        ReadRecords_lb56980(blackboard, GameManagerIdTable().field_0x1be0, DefId_lb56980(g_unk_717275ad20),
                            &self->tutorials);
    } else if (fn_7100deac24(g_unk_7101d47310)) {
        CBlackboard* blackboard = &g_unk_7101d47310->field_0x820;
        ReadRecords_lb56980(blackboard, GameManagerIdTable().field_0x1be0, DefId_lb56980(g_unk_717275ace0),
                            &self->events);
        ReadRecords_lb56980(blackboard, GameManagerIdTable().field_0x1be0, DefId_lb56980(g_unk_717275ad20),
                            &self->tutorials);
    }

    // A game that has been played but has no event yet gets the first one.
    u32 slot = ProfileSlot();
    if (self->events.count == 0) {
        if (fn_7100deac24(g_unk_7101d47310)) {
            auto* menu = static_cast<UnkMainMenuMode*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")));
            if (menu) {
                UnkSaveSlotEntryCopy entry(menu->GetSlot(slot).entry);
                if (reinterpret_cast<UnkSlotTime_lb56980*>(entry.storage)->time >= FLT_EPSILON)
                    AddRecord(self, UnkLogRecord_lb56980(0, g_unk_71727650b0));
            }
        } else if (fn_7100deabc4(g_unk_7101d47310)) {
            AddRecord(self, UnkLogRecord_lb56980(0, g_unk_71727650b0));
        }
    }

    // The tutorials, the latest first, as one text.
    UnkLogText_lb56980 text;
    UnkLogRecord_lb56980* first = self->tutorials.data;
    for (UnkLogRecord_lb56980* record = first + self->tutorials.count; record != first;) {
        --record;
        if (!text.IsEmpty())
            text.Append(UnkLogText_lb56980("\n\n"));
        text.Append(UnkLogText_lb56980(record->id.Text()));
        text.Append(UnkLogText_lb56980("+"));
    }
    fn_71011ec468(self->tutorial_label, text, false);

    // The events, the latest first: the list's buttons take them, and more buttons are made when they run out.
    u32 index = 0;
    first = self->events.data;
    for (UnkLogRecord_lb56980* record = first + self->events.count; record != first; ++index) {
        --record;
        if (index < button_count)
            ShowRecord(self, index, *record);
        else
            AddButton(self, *record);
    }

    // The buttons past the last event go.
    u32 count = self->events.count;
    if (count < button_count) {
        UnkChildren_lb56980 children(self->event_list->children);
        for (UnkListEntry_lb56980* node = children.NodeAt(count); node;) {
            UnkGuiDisplayObject* object = node->object;
            node = node->next;
            fn_71011b57c4(g_unk_717271e8f8, object);
        }
    }
    count = self->events.count;
    self->field_0x2a4 = count != 0 && (self->events.data + count)[-1].id == g_unk_71727650a8;
}

using UnkMissionLogRecords_lb58f24 = UnkElemArray<UnkMsg_lb30fa0>;

// The target's list of ids, which fn_71000ce19c copies another one into.
struct UnkTargetIds_lb58f24 {
    u8 unk_0x0[0x28];

    UnkTargetIds_lb58f24& operator=(const UnkIdList_lb30fa0& other) {
        fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(this), reinterpret_cast<const UnkStruct_0x28*>(&other));
        return *this;
    }
};

struct UnkMissionLogTarget_lb58f24 {
    u8 pad_0x0[0x10];
    UnkTargetIds_lb58f24 ids;  // 0x10
};

struct UnkMissionLogLabel_lb58f24 {
    u8 pad_0x0[0x218];
    UnkGuiText shown_text;  // 0x218
};

// A text built for the label (fn_7100066b38 builds it, fn_7100066e44 destroys it).
struct UnkLogText_lb58f24 : UnkGuiText {
    explicit UnkLogText_lb58f24(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    explicit UnkLogText_lb58f24(const UnkGuiText& other) { fn_7100066cac(this, &other); }
    ~UnkLogText_lb58f24() { fn_7100066e44(this); }
    void Append(UnkLogText_lb58f24&& other) {
        fn_7100067204(reinterpret_cast<char*>(this), reinterpret_cast<char*>(&other));
    }
};

struct UnkMissionLog_lb58f24 {
    u8 pad_0x0[0x230];
    UnkMissionLogTarget_lb58f24* target;  // 0x230
    u8 pad_0x238[0x8];
    UnkMissionLogLabel_lb58f24* label;      // 0x240
    UnkMissionLogRecords_lb58f24 entries;   // 0x248
    UnkMissionLogRecords_lb58f24 goals;     // 0x270
    u8 pad_0x298[0xc];
    bool field_0x2a4;

    // Whether an entry or a goal has this id, looked for from the last.
    bool HasEntry(const base::UnkPooledStrId<g_string_pool>& id) const {
        const UnkMsg_lb30fa0* data = entries.data;
        u64 n = entries.count;
        if (n == 0)
            return false;
        do {
            if (data[n - 1].id == id)
                return true;
        } while (--n != 0);
        return false;
    }
    bool HasGoal(const base::UnkPooledStrId<g_string_pool>& id) const {
        if (goals.count == 0)
            return false;
        u64 n = goals.count;
        do {
            if (goals.data[n - 1].id == id)
                return true;
        } while (--n != 0);
        return false;
    }
};

// Shows a new entry from its own copy of the record.
inline void ShowEntry(UnkMissionLog_lb58f24* self, UnkMsg_lb30fa0 record) {
    fn_7100b59574(reinterpret_cast<UnkMissionLogSelf*>(self), reinterpret_cast<UnkMissionLogRequest*>(&record), true);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b58f24(UnkObject_lb30fa0* log, UnkMsg_lb30fa0 msg) {
    UnkMissionLog_lb58f24* self = reinterpret_cast<UnkMissionLog_lb58f24*>(log);
    if (self->target) {
        self->target->ids = msg.ids;
    } else {
        switch (msg.field_0x0) {
        case 2:
            if (!self->HasGoal(msg.id)) {
                UnkLogText_lb58f24 text(reinterpret_cast<const CStrId&>(msg.id).Text());
                text.Append(UnkLogText_lb58f24("+"));
                UnkMissionLogRecords_lb58f24& goals = self->goals;
                if (goals.count != 0) {
                    text.Append(UnkLogText_lb58f24("\n\n"));
                    text.Append(UnkLogText_lb58f24(self->label->shown_text));
                }
                fn_71011ec468(reinterpret_cast<UnkGuiLabel*>(self->label), text, false);
                fn_7100b593d0(reinterpret_cast<UnkElem38Array*>(&goals), reinterpret_cast<const UnkElem38*>(&msg));
            }
            break;
        case 0:
            if (self->HasEntry(msg.id))
                break;
            // fallthrough
        default:
            ShowEntry(self, msg);
            fn_7100b593d0(reinterpret_cast<UnkElem38Array*>(&self->entries), reinterpret_cast<const UnkElem38*>(&msg));
            break;
        }
    }
    if (!self->field_0x2a4) {
        self->field_0x2a4 = reinterpret_cast<const CStrId&>(msg.id) == g_unk_71727650a8;
        CMissionLog_StoreEntryListsInBlackboards(reinterpret_cast<UnkMissionLog*>(self), false);
    }
}
