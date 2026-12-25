// Unit 69 (base::reflection): registers every attribute key with the attribute registry, then the
// handlers of the three keys that need one (CreateElement, XmlAttribute, DefaultValue).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkIdRecord18B.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTU69.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::AttributeKey;
namespace attr = base::reflection::attr;

struct UnkRecordOwner83;

void fn_71000a5174(UnkRecordOwner83* self, UnkIdRecord18B* record);

// Attribute keys without a known getter name.
const AttributeKey& fn_71000902b0();  // "Optional"
const AttributeKey& fn_71000906f0();
const AttributeKey& fn_7100090b30();
const AttributeKey& fn_7100090f70();
const AttributeKey& fn_71000915d0();
const AttributeKey& fn_7100091a10();
const AttributeKey& fn_7100091b20();
const AttributeKey& fn_7100092180();
const AttributeKey& fn_7100092290();
const AttributeKey& fn_71000927e0();
const AttributeKey& fn_71000928f0();
const AttributeKey& fn_7100092a00();
const AttributeKey& fn_7100092d30();
const AttributeKey& fn_7100092e40();
const AttributeKey& fn_7100092f50();
const AttributeKey& fn_7100093060();

// A key's handler: a callback and the data it is given.
struct UnkAttrHandler {
    void* data;
    void (*callback)();
};

void fn_710008ef70(void*, void*, base::reflection::CVariable* field, base::reflection::CClass* cls);
void fn_710008f380();
void fn_710008f390();

void fn_71000a525c(UnkRecordOwner83* self, const CStrId& name, const UnkAttrHandler& handler);

static inline void RegisterKey(UnkRecordOwner83* self, const AttributeKey& key) {
    fn_71000a5174(self, reinterpret_cast<UnkIdRecord18B*>(const_cast<AttributeKey*>(&key)));
}

void fn_710008f3b0(UnkRecordOwner83* self) {
    RegisterKey(self, attr::DefaultValue());
    RegisterKey(self, attr::Name());
    RegisterKey(self, attr::UniqueId());
    RegisterKey(self, attr::DeleteElement());
    RegisterKey(self, attr::EraseElement());
    RegisterKey(self, attr::CreateElement());
    RegisterKey(self, attr::InsertElement());
    RegisterKey(self, attr::AfterElementDeserialization());
    RegisterKey(self, attr::FixedCollection());
    RegisterKey(self, attr::ElementKeyVariable());
    RegisterKey(self, fn_71000902b0());
    RegisterKey(self, attr::Required());
    RegisterKey(self, attr::RntFilePackedParams());
    RegisterKey(self, attr::Version());
    RegisterKey(self, fn_71000905e0());
    RegisterKey(self, attr::XmlAttribute());
    RegisterKey(self, fn_710000d120());
    RegisterKey(self, attr::PersistenceKey());
    RegisterKey(self, fn_71000906f0());
    RegisterKey(self, attr::sSerializationType());
    RegisterKey(self, attr::bBinaryDumpable());
    RegisterKey(self, attr::sBinaryDeserialize());
    RegisterKey(self, attr::IsLink());
    RegisterKey(self, attr::Description());
    RegisterKey(self, attr::EditorVisible());
    RegisterKey(self, fn_7100090b30());
    RegisterKey(self, attr::CharEditorVisible());
    RegisterKey(self, attr::EventGroup());
    RegisterKey(self, attr::TrackGroup());
    RegisterKey(self, fn_7100090f70());
    RegisterKey(self, attr::MinValue());
    RegisterKey(self, attr::MaxValue());
    RegisterKey(self, attr::EmptyTrack());
    RegisterKey(self, attr::MinValueProperty());
    RegisterKey(self, attr::MaxValueProperty());
    RegisterKey(self, fn_71000915d0());
    RegisterKey(self, attr::MinValueI());
    RegisterKey(self, attr::MaxValueI());
    RegisterKey(self, attr::Extension());
    RegisterKey(self, fn_7100091a10());
    RegisterKey(self, fn_7100091b20());
    RegisterKey(self, attr::DisplayName());
    RegisterKey(self, attr::TypeSelectionEnabled());
    RegisterKey(self, attr::SPointChClassSelectEnabled());
    RegisterKey(self, attr::AddNewItemButtonEnabled());
    RegisterKey(self, attr::DeleteItemButtonEnabled());
    RegisterKey(self, fn_7100092180());
    RegisterKey(self, fn_7100092290());
    RegisterKey(self, attr::EditorModeDataFlowKey());
    RegisterKey(self, attr::bEditorModeDataFlowInit());
    RegisterKey(self, attr::bSkipDataFlowOrder());
    RegisterKey(self, attr::CompleteGameModelActionTreeFrom());
    RegisterKey(self, fn_71000927e0());
    RegisterKey(self, fn_71000928f0());
    RegisterKey(self, fn_7100092a00());
    RegisterKey(self, attr::DisableListAddRemove());
    RegisterKey(self, attr::DisableListAdd());
    RegisterKey(self, fn_7100092d30());
    RegisterKey(self, fn_7100092e40());
    RegisterKey(self, fn_7100092f50());
    RegisterKey(self, fn_7100093060());
    RegisterKey(self, attr::ShowInConfig());
    RegisterKey(self, attr::ShowInDevConfig());
    RegisterKey(self, attr::DeprecatedVar());

    fn_71000a525c(self, CStrId("CreateElement", true), UnkAttrHandler{nullptr, reinterpret_cast<void (*)()>(fn_710008ef70)});
    fn_71000a525c(self, CStrId("XmlAttribute", true), UnkAttrHandler{nullptr, fn_710008f380});
    fn_71000a525c(self, CStrId("DefaultValue", true), UnkAttrHandler{nullptr, fn_710008f390});
}
