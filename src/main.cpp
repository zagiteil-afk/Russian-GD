#include <Geode/Geode.hpp>
#include <Geode/Bindings.hpp>
#include <Geode/modify/CCFileUtils.hpp>
#include <Geode/modify/CCTextureCache.hpp>
#include <Geode/modify/CCSpriteFrameCache.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/SecretRewardsLayer.hpp>
#include <Geode/modify/GJShopLayer.hpp>
#include <Geode/modify/FriendsProfilePage.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/LevelSettingsLayer.hpp>
#include <Geode/modify/GJColorSetupLayer.hpp>
#include <Geode/modify/SongSelectNode.hpp>
#include <Geode/modify/RewardsPage.hpp>
#include <Geode/modify/CCLayer.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <Geode/modify/DialogLayer.hpp>
#include <Geode/modify/TextArea.hpp>
#include <Geode/modify/TextAlertPopup.hpp>
#include <Geode/modify/GameSettingsLayer.hpp>
#include <Geode/modify/GJDropDownLayer.hpp>
#include <Geode/modify/OptionsLayer.hpp>
#include <Geode/modify/TutorialLayer.hpp>
#include <Geode/modify/CharacterColorPage.hpp>
#include <Geode/modify/AccountLayer.hpp>
#include <Geode/modify/AccountHelpLayer.hpp>
#include <Geode/modify/CCTextInputNode.hpp>
#include <Geode/modify/ShareCommentLayer.hpp>
#include <Geode/modify/PagedListPopup.hpp>
#include <Geode/modify/FRequestProfilePage.hpp>
#include <Geode/modify/MessageThreadsPage.hpp>
#include <Geode/modify/GJThreadCell.hpp>
#include <Geode/modify/NewThreadPopup.hpp>
#include <Geode/modify/KeybindingsLayer.hpp>
#include <Geode/modify/EditorSoundsLayer.hpp>
#include <Geode/modify/EditorSFXActionConfigLayer.hpp>
#include <Geode/modify/EditorSoundBrowserLayer.hpp>
#include <Geode/modify/StatsCell.hpp>
#include <Geode/modify/AchievementCell.hpp>
#include <Geode/modify/AchievementsLayer.hpp>
#include <Geode/modify/AchievementBar.hpp>
#include <Geode/modify/ItemInfoPopup.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelStatsInfoPopup.hpp>
#include <Geode/modify/DeathTrackerPopup.hpp>
#include <Geode/modify/ChallengeNode.hpp>
#include <Geode/modify/ChallengesPage.hpp>
#include <Geode/modify/DailyLevelNode.hpp>
#include <Geode/modify/DailyLevelPage.hpp>
#include <Geode/modify/GauntletSelectLayer.hpp>
#include <Geode/modify/MapPackCell.hpp>
#include <Geode/modify/TopArtistsLayer.hpp>
#include <Geode/modify/ArtistCell.hpp>
#include <Geode/modify/SongCell.hpp>
#include <Geode/modify/CustomSFXCell.hpp>
#include <Geode/modify/MusicBrowser.hpp>
#include <Geode/modify/SFXBrowser.hpp>
#include <Geode/modify/NewsPopup.hpp>
#include <Geode/modify/InfoLayer.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include <Geode/modify/LevelPage.hpp>
#include <Geode/modify/LoadingLayer.hpp>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/modify/SetIDPopup.hpp>
#include <Geode/modify/CustomSongWidget.hpp>
#include <Geode/modify/CreateGuidelinesLayer.hpp>
#include <Geode/modify/CustomSongCell.hpp>
#include <Geode/modify/GJSongBrowser.hpp>
#include <Geode/modify/ButtonSprite.hpp>
#include <Geode/modify/CustomizeObjectLayer.hpp>
#include <Geode/modify/VideoOptionsLayer.hpp>
#include <Geode/modify/CommentCell.hpp>
#include <Geode/modify/FLAlertLayer.hpp>
#include <Geode/modify/SetupTriggerPopup.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/GJScaleControl.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/modify/TimeSpeedControl.hpp>
#include <Geode/modify/ConfigureHSVWidget.hpp>
#include <Geode/modify/ColorSelectLiveOverlay.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>
#include <Geode/modify/LevelBrowserLayer.hpp>
#include <Geode/modify/LevelListCell.hpp>
#include <Geode/modify/LevelListLayer.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <Geode/utils/file.hpp>
#include <Geode/utils/string.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/ui/Scrollbar.hpp>
#include "comments.hpp"
#include "phrases.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <asp/fs/fs.hpp>
#include <vector>

using namespace geode::prelude;
namespace {
constexpr auto kBaseId = "rueditor.localization";
constexpr auto kRuIcon = "rueditor.localization/ru-icon";
constexpr auto kLanguageButton = "rueditor.localization/language-button";
constexpr auto kTitle = "rueditor.localization/translate-menu";
constexpr auto kRow = "rueditor.localization/row-translate";
constexpr auto kSongButton = "rueditor.localization/song-translate";
constexpr auto kRich = "rueditor.localization/colored-help";
constexpr auto kComment = "rueditor.localization/comment-translate";
constexpr auto kCommentPopup = "rueditor.localization/comment-popup";
constexpr auto kPlain = "rueditor.localization/editor-ru-plain.fnt";
constexpr auto kGold = "rueditor.localization/pusab-ui-gold.fnt";
constexpr auto kEditorFont = "rueditor.localization/pusab-ui.fnt";
Mod* baseMod() { return Mod::get(); }
bool setting(char const* key) {
    auto m = baseMod();
    return m && m->getSettingValue<bool>(key);
}
template <typename T> T* as(CCObject* n) { return typeinfo_cast<T*>(n); }

// Visitors may update a node's own visuals, but never mutate its parent's list.
template<class F> void visitTree(CCNode* n, F const& fn, int d=0) {
    if (!n || d > 40) return;
    if (d && (as<TableViewCell>(n) || as<CCTextInputNode>(n) || as<GJBaseGameLayer>(n) ||
              as<DialogLayer>(n))) return;
    fn(n);
    if (!n->getChildrenCount() || as<CCLabelBMFont>(n) || as<CCLabelTTF>(n) ||
        as<Label>(n) || as<TextArea>(n) || as<GameObject>(n) || as<CCTextInputNode>(n)) return;
    for (auto child : n->getChildrenExt()) visitTree(child, fn, d+1);
}
std::string normalized(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    bool gap=false;
    for (size_t i=0;i<s.size();++i) {
        char c=s[i];
        if (c=='<') {
            auto j=s.find('>',i+1);
            if(j!=s.npos && j-i<=8) {
                auto tag=s.substr(i+1,j-i-1);
                // Only known Cocos color markup; do not strip arbitrary player text.
                if (tag=="c" || tag=="/c" || (tag.size()==2 && tag.front()=='c')) {
                    i=j; continue;
                }
            }
        }
        if(c=='\n'||c=='\t'||c=='\r'||c==' ') {gap=!out.empty();continue;}
        if(gap)out+=' ';
        gap=false;out+=(c>='A'&&c<='Z')?char(c+32):c;
    }
    return out;
}
using Map=std::unordered_map<std::string,std::string>;
Map loadTsv(char const* file) {
    Map result;
    auto f=utils::file::readString(Mod::get()->getResourcesDir()/file);
    if(f.isErr()) {log::warn("RuEditor: cannot read {}",file);return result;}
    std::istringstream input(std::move(f).unwrap());
    for (std::string line;std::getline(input,line);) {
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        if(line.empty()||line[0]=='#')continue;
        auto tab=line.find('\t');
        if(tab!=line.npos) result[normalized(std::string_view(line).substr(0,tab))]=line.substr(tab+1);
    }
    return result;
}
Map const& richMap() {
    static const auto table = [] {
        auto entries = loadTsv("help-colored.tsv");
        for (auto& [_, text] : entries) {
            utils::string::replaceIP(text, "\\n", "\n");
            // Geode's default orange is almost identical to red; the dark
            // blue and purple defaults disappear against the panel.
            utils::string::replaceIP(text, "<co>", "<c-FFAC44>");
            utils::string::replaceIP(text, "<ca>", "<c-C69BFF>");
            utils::string::replaceIP(text, "<cb>", "<c-94ACFF>");
            utils::string::replaceIP(text, "<cp>", "<c-FF78EC>");
        }
        return entries;
    }();
    return table;
}
// These catalogues are scoped to their respective screens: e.g. "Fire" is a
// gauntlet, a sound folder or an editor command, not one universal caption.
Map const& soundFolders(){static const auto r=loadTsv("sound-folders-ru.tsv");return r;}
Map const& mapPacks(){static const auto r=loadTsv("packs-ru.tsv");return r;}
struct Award {
    std::string title, goal, earned;
};
struct AwardTable {
    std::unordered_map<std::string, Award> byID;
    std::unordered_map<std::string, Award const*> byTitle;
    AwardTable() {
        auto rows = loadTsv("achievements-ru.tsv");
        byID.reserve(rows.size());
        byTitle.reserve(rows.size());
        for (auto const& [id, row] : rows) {
            auto a = row.find('\t'), b = row.find('\t', a+1), c = row.find('\t', b+1);
            if (a == row.npos || b == row.npos || c == row.npos) continue;
            auto& award = byID[id];
            award = {row.substr(0, a), row.substr(a+1, b-a-1), row.substr(b+1, c-b-1)};
            // Toasts have no ID. A duplicate title is safe only for its title,
            // never as the source of a different achievement's description.
            byTitle.emplace(row.substr(c+1), &award);
        }
    }
    Award const* find(std::string_view id) const {
        auto it = byID.find(normalized(id));
        return it == byID.end() ? nullptr : &it->second;
    }
};
AwardTable const& awards(){static const AwardTable table;return table;}

Map const& commentPhrases() {
    static auto const phrases = loadTsv("comments-ru.tsv");
    return phrases;
}
std::string const* matchRich(std::string& key) {
    auto const& table = richMap();
    // Some releases omit the last full stop. Never match on a shared opening
    // sentence: the rest can describe a different trigger or operating mode.
    if (auto it = table.find(key); it != table.end()) return &it->second;
    if (!key.ends_with('.')) return nullptr;
    key.pop_back();
    auto it = table.find(key);
    key += '.';
    return it == table.end() ? nullptr : &it->second;
}
Map const& captions(){static const auto r=loadTsv("extra-ru.tsv");return r;}
Map const& terms(){static const auto r=loadTsv("terms.tsv");return r;}
Map const& messages() {
    static const auto result = [] {
        auto table = loadTsv("messages-ru.tsv");
        for (auto& [_, text] : table) utils::string::replaceIP(text, "\\n", "\n");
        return table;
    }();
    return result;
}
Map const& editorCaptions() {
    static const auto result = [] {
        auto table = loadTsv("trigger-ui.tsv");
        for (auto& [_, text] : table) utils::string::replaceIP(text, "\\n", "\n");
        return table;
    }();
    return result;
}
phrases::Catalog const& templates() {
    static const auto catalog = [] {
        phrases::Catalog result;
        auto file = utils::file::readString(Mod::get()->getResourcesDir() / "patterns-ru.tsv");
        if (file.isErr()) { log::error("RuEditor: cannot read patterns-ru.tsv"); return result; }
        std::istringstream input(std::move(file).unwrap());
        for (std::string line; std::getline(input, line);) {
            if (line.empty() || line[0] == '#') continue;
            if (line.back() == '\r') line.pop_back();
            auto tab = line.find('\t');
            if (tab == line.npos) continue;
            auto translation = line.substr(tab+1);
            utils::string::replaceIP(translation, "\\n", "\n");
            result.add(line.substr(0, tab), std::move(translation));
        }
        result.sort();
        return result;
    }();
    return catalog;
}
Map overrides;
std::string const* translatedCaption(std::string const& key) {
    for (auto table : {static_cast<Map const*>(&overrides), &messages(), &captions(), &terms()}) {
        if (auto it = table->find(key); it != table->end()) return &it->second;
    }
    return nullptr;
}
std::string lookup(std::string_view text) {
    if (text.empty()) return {};
    auto key = normalized(text);
    if (key.empty()) return {};
    if (auto result = translatedCaption(key)) return *result;
    if (key.back() == ':' || key.back() == '?') {
        auto suffix = key.back();
        key.pop_back();
        if (auto result = translatedCaption(key)) {
            return result->ends_with(suffix) ? *result : *result + suffix;
        }
    }
    auto translatePart = [](std::string_view part) { return translatedCaption(normalized(part)); };
    if (text.contains('\n') || text.contains("  ")) {
        std::string flat;
        flat.reserve(text.size());
        for (auto c : text) {
            if (c == '\n' || c == '\r' || c == ' ') {
                if (!flat.empty() && flat.back() != ' ') flat += ' ';
            } else flat += c;
        }
        return templates().match(flat, translatePart);
    }
    return templates().match(rucomment::trim(text), translatePart);
}
// Install only missing entries. A user-provided override wins over defaults.
// Keep a backup and write a sibling temporary file before atomically replacing.
void installOverrides() {
    auto base=Mod::get();
    auto const& defaults=captions();
    if(defaults.empty())return;
    auto path=base->getConfigDir()/"extra-ru.tsv";
    auto old=utils::file::readString(path);
    std::string original;
    if(old.isOk())original=old.unwrap();
    else if(path.exists()){log::warn("RuEditor: cannot read existing overrides; leaving intact");return;}
    auto const previous=loadTsv("extra-ru-previous.tsv");
    std::unordered_set<std::string> existing;
    std::string parsed=original;
    if(parsed.starts_with("\xEF\xBB\xBF"))parsed.erase(0,3);
    std::istringstream input(parsed);
    std::string merged;
    size_t changed=0;
    for(std::string line;std::getline(input,line);){
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        auto tab=line.find('\t');
        if(!line.empty()&&line[0]!='#'&&tab!=line.npos){
            auto key=normalized(line.substr(0,tab));existing.insert(key);
            auto it=defaults.find(key),oldIt=previous.find(key);
            auto value = line.substr(tab+1);
            if(it!=defaults.end() && oldIt!=previous.end() && value==oldIt->second && it->second!=oldIt->second) {
                line=line.substr(0,tab+1)+it->second;
                ++changed;
            } else if (it == defaults.end() || value != it->second) {
                overrides.emplace(std::move(key), std::move(value));
            }
        }
        merged+=line+'\n';
    }
    std::vector<std::pair<std::string,std::string>> additions;
    for(auto const& [key,value]:defaults)if(!existing.contains(key))additions.emplace_back(key,value);
    if(additions.empty()&&!changed)return;
    std::sort(additions.begin(),additions.end());
    if(old.isOk()){
        auto backup=base->getConfigDir()/"extra-ru.before-0.4.31.tsv";
        if(!backup.exists()&&utils::file::writeString(backup,original).isErr()){
            log::warn("RuEditor: could not back up overrides; leaving intact");return;
        }
    }
    merged+="# Russian GD 0.4.31 defaults (personal entries preserved)\n";
    for(auto const& [key,value]:additions)merged+=key+'\t'+value+'\n';
    auto temp=base->getConfigDir()/"extra-ru.0.4.31.tmp";
    if(utils::file::writeString(temp,merged).isErr()||asp::fs::rename(temp,path).isErr()){
        log::warn("RuEditor: could not install additional translations");return;
    }
    log::info("RuEditor: installed {} additional translations", additions.size());
}

// Recover the colors from native text: apply only when the translated term
// occurs verbatim in the existing translated body. Never recolor guesses.
std::string colorExisting(std::string_view original,std::string localized) {
    if(localized.empty()||localized.find_first_of("[]")!=std::string::npos)return {};
    struct Range{size_t start,end;char tint;};
    std::vector<Range> ranges;
    for(size_t p=0;(p=original.find("<c",p))!=original.npos;) {
        if(p+3>=original.size())break;
        char tint=original[p+2];
        if(original[p+3]!='>'||std::string_view("bgljyorpadcfs").find(tint)==std::string_view::npos){p+=2;continue;}
        auto e=original.find("</c>",p+4);if(e==original.npos)break;
        auto key=normalized(original.substr(p+4,e-p-4));p=e+4;
        std::string value;
        if(auto it=captions().find(key);it!=captions().end())value=it->second;
        else if(auto it=terms().find(key);it!=terms().end())value=it->second;
        if(value.empty())continue;
        for(size_t at=0;(at=localized.find(value,at))!=std::string::npos;at+=value.size()) {
            bool overlaps=false;for(auto r:ranges)if(at<r.end&&at+value.size()>r.start)overlaps=true;
            if(!overlaps)ranges.push_back({at,at+value.size(),tint});
        }
    }
    if(ranges.empty())return {};
    std::sort(ranges.begin(),ranges.end(),[](auto a,auto b){return a.start>b.start;});
    for(auto r:ranges){localized.insert(r.end,"</c>");localized.insert(r.start,std::string("<c")+r.tint+">");}
    return localized;
}
CCSprite* ruIcon(float size, bool active = false) {
    auto text = Label::create("RU", "bigFont.fnt");
    auto color = active ? CircleBaseColor::Green : CircleBaseColor::Blue;
    auto icon = CircleButtonSprite::create(text, color, CircleBaseSize::Medium);
    if (!icon) return nullptr;
    icon->setID(kRuIcon);
    text->setScale(icon->getContentWidth() * .67f / text->getContentWidth());
    icon->setScale(size / icon->getContentWidth());
    return icon;
}

CCRect rectIn(CCNode* n,CCNode* relative);
void setupVeurDoor(OptionsLayer* layer);
void patchModSettings(FLAlertLayer* popup);
bool placeByTitle(CCMenu* menu, CCMenuItemSpriteExtra* item, CCNode* label, CCNode* limit) {
    if (!label || !item) return false;
    auto edge = label->convertToWorldSpace({label->getContentWidth(), label->getContentHeight() / 2});
    auto pos = menu->convertToNodeSpace(edge);
    float radius = item->getScaledContentWidth() / 2;
    pos.x += radius + 4.f;
    if (limit) {
        // The percentage, copy indicator and completed badge share this line.
        // Preserve the game's title position and hide RU if the row is full.
        float right = rectIn(limit, menu).getMinX() - 3.f;
        for (auto n : label->getParent()->getChildrenExt()) {
            if (n == label || !n->isVisible() || (!as<CCLabelBMFont>(n) && !as<CCSprite>(n))) continue;
            auto box = rectIn(n, menu);
            if (box.getMaxX() < pos.x - radius - 4 || box.getMinX() >= right ||
                box.getMinY() >= pos.y + radius || box.getMaxY() <= pos.y - radius ||
                box.size.height > 36.f) continue;
            pos.x = std::max(pos.x, box.getMaxX() + radius + 3.f);
        }
        if (pos.x + radius > right) return false;
    }
    item->setPosition(pos);
    return true;
}

// Cocos builds editor batch nodes from the atlas texture, not the sprite
// cache entry used in the palette. Resolve both to one image before loading.
// Keep GD's own plist, including rotations, offsets and trimmed banner bounds.
struct PackImage {
    std::array<std::string, 3> paths;
    bool editor;
};
std::unordered_map<std::string_view, PackImage> packImages;
std::string stockDirectory;
bool usePack = false, useEditorPack = false, originalLogo = false;
bool texturesReady = false, reloadQueued = false, reloadOnMenu = false, reopenOptions = false;
void syncPack() {
    bool enabled = setting("enabled");
    usePack = enabled && setting("pack");
    originalLogo = setting("original-logo");
    useEditorPack = enabled && setting("editor") && setting("editor-pack");
}

// A filename redirect cannot update existing CCSpriteFrames or batch nodes.
// Let GD rebuild them together with Texture Loader. Commit all settings in
// one pass after the input callback, never in the middle of drawing a frame.
void queueLanguageReload() {
    if (!texturesReady || reloadQueued) return;
    reloadQueued = true;
    queueInMainThread([] {
        reloadQueued = false;
        if (!texturesReady || GameManager::get()->m_reloading) return;
        if (PlayLayer::get() || LevelEditorLayer::get()) {
            // A settings overlay can be opened in an unsaved editor session.
            // Do not replace its scene or change the atlas under live objects.
            reloadOnMenu = true;
            return;
        }
        reloadOnMenu = false;
        syncPack();
        texturesReady = false;
        // The default refresh scene opens Video Options even if the user
        // changed only language. Return to a clean menu, then restore Settings.
        geode::cocos::reloadTextures([]() -> CCScene* { return MenuLayer::scene(false); });
    });
}
void packSettingChanged(bool language) {
    auto enabled = setting("enabled");
    if (!language && usePack == (enabled && setting("pack")) &&
        (!usePack || originalLogo == setting("original-logo")) &&
        useEditorPack == (enabled && setting("editor") && setting("editor-pack"))) return;
    if (texturesReady) queueLanguageReload();
    else syncPack();
}
void preparePack() {
    constexpr std::string_view sheets[] = {
        "GJ_GameSheet02", "GJ_GameSheet03", "GJ_GameSheet04", "GJ_LaunchSheet", "GauntletSheet", "WorldSheet",
        "GJ_PathSheet", "GJ_ShopSheet", "GJ_ShopSheet01", "GJ_ShopSheet02", "GJ_ShopSheet03",
        "TreasureRoomSheet", "mapPromo", "GJ_popup", "GJ_popupLite", "GJ_popupMD",
        "GJ_popupSZ", "GJ_popupWorld", "promo_boom", "promo_gj", "promo_mm", "promo_mu", "tutorial_04"
    };
    auto directory = Mod::get()->getResourcesDir();
    stockDirectory = dirs::getResourcesDir().string();
    for (auto name : sheets) {
        auto& image = packImages[name];
        image.editor = name == "GJ_GameSheet02";
        size_t i = 0;
        for (auto q : {"low", "hd", "uhd"}) {
            auto path = directory / fmt::format("ru-pack-{}-{}-exact.png", name, q);
            if (path.exists()) image.paths[i] = path.string();
            ++i;
        }
    }
    syncPack();
}
// Texture Loader can pass an absolute path. Leave other mods' files alone.
bool sameFolder(std::string_view folder, std::string_view expected) {
#ifdef GEODE_IS_WINDOWS
    auto canonical = [](char c) {
        if (c == '\\') return '/';
        return c >= 'A' && c <= 'Z' ? char(c - 'A' + 'a') : c;
    };
    return folder.size() == expected.size() && std::equal(folder.begin(), folder.end(), expected.begin(),
        [&](char a, char b) { return canonical(a) == canonical(b); });
#else
    return folder == expected;
#endif
}
std::string const* imagePath(std::string_view file, std::string_view extension = ".png") {
    if ((!usePack && !useEditorPack) || !file.ends_with(extension)) return nullptr;
    file.remove_suffix(extension.size());
    auto slash = file.find_last_of("/\\");
    auto folder = slash == file.npos ? std::string_view{} : file.substr(0, slash);
    if (slash != file.npos) file.remove_prefix(slash + 1);
    int quality = -1;
    if (file.ends_with("-uhd")) { quality = 2; file.remove_suffix(4); }
    else if (file.ends_with("-hd")) { quality = 1; file.remove_suffix(3); }
    if (originalLogo && file == "GJ_LaunchSheet") return nullptr;
    auto found = packImages.find(file);
    if (found == packImages.end() || !(found->second.editor ? useEditorPack : usePack)) return nullptr;
    while (folder.ends_with('/') || folder.ends_with('\\')) folder.remove_suffix(1);
    if (folder.starts_with("./")) folder.remove_prefix(2);
    if (!folder.empty() && !sameFolder(folder, "Resources") && !sameFolder(folder, stockDirectory) &&
        folder != "assets" && folder != "/assets") return nullptr;
    if (quality == -1) {
        auto factor = CCDirector::get()->getContentScaleFactor();
        quality = factor >= 3.f ? 2 : factor >= 1.5f ? 1 : 0;
    }
    // The standalone promo panels ship in SD and HD only, even when GD
    // selects UHD. Match the highest resolution present in their source set.
    auto const& paths = found->second.paths;
    if (quality == 2 && paths[2].empty()) quality = 1;
    return paths[quality].empty() ? nullptr : &paths[quality];
}

// CCImage also resolves absolute stock paths through fullPathForFilename.
// Don't redirect this synchronous read back to the translated game sheet.
thread_local bool readingEditorSheet = false;
bool readEditorSheet(CCImage& source, std::string const& path) {
    readingEditorSheet = true;
    bool loaded = source.initWithImageFileThreadSafe(path.c_str());
    readingEditorSheet = false;
    return loaded && source.hasAlpha();
}

// Sheets 03/04 contain both game menus and editor controls. When their
// languages differ, keep only the small control rectangles from the second
// image on the GPU, not another pair of full-size atlases.
void bindEditorControls() {
    if (usePack == useEditorPack) return;
    static constexpr char const* controls03[] = {
        "edit_buildBtn", "edit_deleteBtn", "edit_deselectBtn", "edit_editBtn", "edit_enableRotateBtn",
        "edit_freeMoveBtn", "edit_freeRotateBtn", "edit_rotateSnapBtn", "edit_snapBtn", "edit_swipeBtn",
        "edit_viewBtn", "deleteFilter_custom", "deleteFilter_details", "deleteFilter_none", "deleteFilter_static",
        "sideBtn_grid", "GJ_BPMOnBtn", "GJ_autoOffBtn", "GJ_autoOnBtn", "GJ_changeSongBtn", "GJ_copyBtn2",
        "GJ_copyBtn", "GJ_copyStateBtn", "GJ_createLinesBtn", "GJ_deSelBtn2", "GJ_deSelBtn", "GJ_deleteAllIcon",
        "GJ_duplicateObjectBtn2", "GJ_duplicateObjectBtn", "GJ_editModeBtn", "GJ_editObjBtn3", "GJ_editObjBtn4",
        "GJ_goToLayerBtn", "GJ_groupIDBtn2", "GJ_groupIDBtn", "GJ_hsv2Btn", "GJ_hsvBtn", "GJ_musicLibraryBtn",
        "GJ_pasteBtn2", "GJ_pasteBtn", "GJ_pasteColorBtn", "GJ_pasteStateBtn", "GJ_savedSongsBtn",
        "GJ_selectSongBtn", "GJ_selectSongOnBtn"
    };
    static constexpr char const* controls04[] = {
        "edit_LDMBtn", "edit_traceInBtn", "edit_traceOutBtn", "GJ_customSFXButton", "GJ_mainSFXButton"
    };
    auto frames = CCSpriteFrameCache::get();
    auto factor = CCDirector::get()->getContentScaleFactor();
    auto quality = factor >= 3.f ? 2 : factor >= 1.5f ? 1 : 0;
    auto bind = [&](char const* sheet, auto const& names) {
        auto path = useEditorPack ? packImages.at(sheet).paths[quality] :
            fmt::format("{}/{}{}.png", stockDirectory, sheet, quality == 2 ? "-uhd" : quality == 1 ? "-hd" : "");
        CCImage source;
        if (path.empty() || !readEditorSheet(source, path)) {
            log::warn("Russian GD: could not read editor controls from {}", path);
            return;
        }
        auto stride = source.getWidth();
        std::vector<unsigned char> pixels;
        for (auto name : names) {
            auto frame = frames->spriteFrameByName(fmt::format("{}_001.png", name).c_str());
            if (!frame) continue;
            auto texture = frame->getTexture();
            if (!texture || texture->getPixelsWide() != stride || texture->getPixelsHigh() != source.getHeight()) continue;
            auto rect = frame->getRectInPixels();
            int x = rect.origin.x, y = rect.origin.y, w = rect.size.width, h = rect.size.height;
            if (frame->isRotated()) std::swap(w, h);
            if (x < 0 || y < 0 || x + w > stride || y + h > source.getHeight()) continue;
            pixels.resize(w * h * 4);
            for (int row = 0; row < h; ++row)
                std::copy_n(source.getData() + ((row + y) * stride + x) * 4, w * 4, pixels.data() + row * w * 4);
            auto tile = new CCTexture2D;
            if (tile->initWithData(pixels.data(), kCCTexture2DPixelFormat_RGBA8888, w, h, {float(w), float(h)})) {
                tile->m_bHasPremultipliedAlpha = source.isPremultipliedAlpha();
                frame->setTexture(tile);
                frame->setRectInPixels({0, 0, rect.size.width, rect.size.height});
            }
            tile->release();
        }
    };
    bind("GJ_GameSheet03", controls03);
    bind("GJ_GameSheet04", controls04);
}

bool sameSheetSize(CCTexture2D* a, CCTexture2D* b) {
    return a->getPixelsWide() == b->getPixelsWide() && a->getPixelsHigh() == b->getPixelsHigh();
}

// Android can register a plist with an already decoded APK texture, bypassing
// both filename redirects. Preserve the native plist and all frame geometry.
CCTexture2D* sheetTexture(std::string const& path, CCTexture2D* original) {
    auto localized = CCTextureCache::get()->addImage(path.c_str(), true);
    if (!localized || localized == original) return original;
    if (!sameSheetSize(original, localized)) {
        log::warn("Russian GD: keeping the native atlas, size differs for {}", path);
        return original;
    }
    return localized;
}

// On reload some frames can already be in the cache. Use an actual frame
// from this sheet as the anchor; never ask Geode to create a missing sprite.
void bindAtlas(char const* filename, char const* anchor) {
    auto path = imagePath(filename);
    if (!path) return;
    auto frames = CCSpriteFrameCache::get()->m_pSpriteFrames;
    auto sample = static_cast<CCSpriteFrame*>(frames->objectForKey(anchor));
    if (!sample) return;
    auto current = sample->getTexture();
    if (!current) return;
    auto russian = sheetTexture(*path, current);
    if (current == russian) return;
    for (auto [key, frame] : CCDictionaryExt<std::string_view, CCSpriteFrame*>(frames)) {
        if (!key.contains('/') && frame->getTexture() == current) frame->setTexture(russian);
    }
}

void bindInterfaceAtlases() {
    bindAtlas("GJ_LaunchSheet.png", "GJ_logo_001.png");
    bindAtlas("GJ_GameSheet03.png", "GJ_newBtn_001.png");
    bindAtlas("GJ_GameSheet04.png", "GJ_createBtn_001.png");
}

// The splash exists before TexturesLoaded; shops and treasure pages load
// their own sheets afterwards. A sprite retains its original texture even
// when the cached frame changes. Repair both once, at screen construction.
template<class... Names>
void bindScreenArt(CCNode* layer, char const* filename, Names... names) {
    auto path = imagePath(filename);
    if (!path) return;
    auto cache = CCSpriteFrameCache::get()->m_pSpriteFrames;
    std::array frames{static_cast<CCSpriteFrame*>(cache->objectForKey(names))...};
    auto russian = CCTextureCache::get()->addImage(path->c_str(), true);
    if (!russian) return;
    for (auto& frame : frames) {
        if (!frame) continue;
        auto texture = frame->getTexture();
        if (texture == russian) continue;
        if (texture && sameSheetSize(texture, russian)) frame->setTexture(russian);
        else frame = nullptr;
    }
    visitTree(layer, [&](CCNode* node) {
        auto sprite = as<CCSprite>(node);
        if (!sprite || sprite->getBatchNode()) return;
        auto texture = sprite->getTexture();
        if (!texture || texture == russian || !sameSheetSize(texture, russian)) return;
        for (auto frame : frames) {
            if (frame && sprite->getTextureRect().equals(frame->getRect()) &&
                sprite->isTextureRectRotated() == frame->isRotated()) {
                sprite->setTexture(russian);
                break;
            }
        }
    });
}
// Only the measured body may scroll; neither heading nor actions belong to it.
struct TextLayout {
    Label* body;
    CCSize textSize;
    CCSize viewport;
    float width, height, centerOffset;

    enum class Kind { Comment, Help };

    TextLayout(Label* label, Kind kind, float controlsWidth = 0.f) : body(label) {
        bool help = kind == Kind::Help;
        auto screen = CCDirector::get()->getWinSize();
        float side = help ? 26.f : 20.f;
        float top = help ? 46.f : 40.f;
        float bottom = help ? 60.f : 16.f;
        float scale = help ? .84f : .9f;
        float maxWidth = std::min(help ? 396.f : 410.f, screen.width - 36.f);
        body->setScale(scale);
        body->setMaxWidth((maxWidth - 2 * side) / scale);
        body->setBreakWords(true);
        textSize = body->getContentSize() * scale;

        width = std::min(maxWidth, std::max({help ? 236.f : 196.f, controlsWidth,
            std::ceil(textSize.width) + 2 * side}));
        float lineHeight = body->getLineHeight() * scale;
        float available = screen.height - (help ? 24.f : 40.f) - top - bottom;
        float bodyHeight = std::max(38.f, textSize.height);
        if (bodyHeight > available) bodyHeight = std::floor(available / lineHeight) * lineHeight;
        if (textSize.height <= (help ? 5 : 2) * lineHeight + .1f)
            body->setAlignment(Label::Alignment::Center);
        viewport = CCSize{width - 2 * side, bodyHeight};
        height = top + bodyHeight + bottom;
        centerOffset = (bottom - top) / 2;
    }

    CCNode* attach(CCNode* layer, CCPoint center) const {
        center.y += centerOffset;
        if (textSize.height <= viewport.height) {
            body->setPosition(center);
            layer->addChild(body);
            return body;
        }

        auto scroll = ScrollLayer::create(viewport);
        scroll->setPosition(center);
        scroll->m_contentLayer->setContentHeight(textSize.height);
        body->setPosition({viewport.width / 2, textSize.height / 2});
        scroll->m_contentLayer->addChild(body);
        layer->addChild(scroll);
        scroll->scrollToTop();
        auto bar = Scrollbar::create(scroll, Scrollbar::Style::GDScrollbar);
        bar->ignoreAnchorPointForPosition(false);
        bar->setAnchorPoint({.5f, .5f});
        bar->setPosition({center.x + (width + viewport.width) / 4, center.y});
        layer->addChild(bar);
        return scroll;
    }
};

class CommentPopup final : public Popup {
    bool initText(std::string text) {
        // Unlike bundled help, player text must never be treated as rich markup.
        auto body = Label::create(std::move(text), kPlain);
        if (!body) return false;
        TextLayout layout(body, TextLayout::Kind::Comment);
        if (!Popup::init(layout.width, layout.height, "square01_001.png")) return false;
        setID(kCommentPopup);
        setTitle("Перевод", kGold, .78f, 20.f);
        auto center = m_size / 2.f;
        auto shade = NineSlice::create("square02b_small.png");
        shade->setID("rueditor.localization/comment-shade");
        shade->setColor({0, 0, 0});
        shade->setOpacity(66);
        shade->setContentSize(layout.viewport + CCSize{18.f, 10.f});
        shade->setPosition(center + CCPoint{0.f, layout.centerOffset});
        m_mainLayer->addChild(shade);
        layout.attach(m_mainLayer, center);
        return true;
    }

public:
    static void display(std::string text) {
        auto popup = new CommentPopup;
        if (!popup->initText(std::move(text))) {
            delete popup;
            return;
        }
        popup->autorelease();
        popup->show();
    }
};

// GD emotes are literal :name: tokens. They must not go through MyMemory:
// a translated token (e.g. :солнце:) no longer renders as an icon.
std::string_view nextEmote(std::string_view text) {
    for (auto start = text.find(':'); start != text.npos;) {
        auto end = text.find(':', start + 1);
        if (end == text.npos) break;
        auto token = text.substr(start, end - start + 1);
        if (EmojiRegistry::vanillaEmojis().contains(std::u32string(token.begin(), token.end())))
            return token;
        start = end;
    }
    return {};
}

std::string localComment(std::string_view text) {
    auto end = text.find_last_not_of("!?.,");
    if (end == text.npos) return std::string(text);
    if (text.contains('<')) return {};
    auto const& phrases = commentPhrases();
    auto it = phrases.find(normalized(text.substr(0, end + 1)));
    if (it == phrases.end()) return {};
    return std::string(it->second).append(text.substr(end + 1));
}
CCRect rectIn(CCNode* n,CCNode* relative) {
    auto box=n->getContentSize();
    auto p=relative->convertToNodeSpace(n->convertToWorldSpace({0,0}));
    auto q=relative->convertToNodeSpace(n->convertToWorldSpace({box.width,box.height}));
    return {std::min(p.x,q.x),std::min(p.y,q.y),std::abs(p.x-q.x),std::abs(p.y-q.y)};
}
bool intersects(CCRect a,CCRect b){return a.getMinX()<b.getMaxX()&&a.getMaxX()>b.getMinX()&&a.getMinY()<b.getMaxY()&&a.getMaxY()>b.getMinY();}
// TextArea reports the unwrapped width, so fit between the author/speaker and
// the bottom edge using the first and last rendered lines.
void fitTextBody(TextArea* area, CCNode* cell, float top, float bottom) {
    auto lines = area->m_label ? area->m_label->m_lines : nullptr;
    if (!lines || lines->count() < 2 || top <= bottom) return;
    auto first = static_cast<CCLabelBMFont*>(lines->objectAtIndex(0));
    auto last = static_cast<CCLabelBMFont*>(lines->lastObject());
    auto box = rectIn(first, cell);
    auto minY = rectIn(last, cell).getMinY();
    if (box.getMaxY() <= top && minY >= bottom) return;
    auto height = box.getMaxY() - minY;
    top = std::min(top, std::max(box.getMaxY(), bottom + height));
    if (height > top - bottom) area->setScale(area->getScale() * (top - bottom) / height);
    auto parent = area->getParent();
    auto target = parent->convertToNodeSpace(cell->convertToWorldSpace({box.getMinX(), top}));
    auto origin = parent->convertToNodeSpace(first->convertToWorldSpace({0, first->getContentHeight()}));
    area->setPosition(area->getPosition() + target - origin);
}
bool uiText(std::string_view text) {
    if (text.empty() || text.size() > 1024) return false;
    bool letter = false;
    for (unsigned char c : text) {
        if (c >= 128) return false;
        letter |= (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    }
    return letter;
}
char const* localizedFont(CCLabelBMFont* label) {
    std::string_view font = label->getFntFile();
    if (font.contains("goldFont") || font.contains("ui-gold")) return kGold;
    if (font.contains("chatFont") || font.contains("ru-plain")) return kPlain;
    return kEditorFont;
}
void setCaption(CCLabelBMFont* label, char const* text, float width, float scale) {
    if (!label || !text) return;
    if (label->getString() && std::string_view(label->getString()) == text) return;
    label->setFntFile(localizedFont(label));
    label->setString(text);
    label->limitLabelWidth(width, scale, 0.f);
}
void translateLabel(CCLabelBMFont* label, float width, float scale) {
    if (!label || !label->getString() || !uiText(label->getString())) return;
    auto text = lookup(label->getString());
    if (!text.empty() && !text.contains('<')) setCaption(label, text.c_str(), width, scale);
}
void folderLabel(CCLabelBMFont* label, float width, float scale) {
    if (!label || !label->getString()) return;
    auto const& names = soundFolders();
    auto it = names.find(normalized(label->getString()));
    if (it != names.end()) setCaption(label, it->second.c_str(), width, scale);
}
void gauntletLabel(CCLabelBMFont* label, std::string_view source) {
    if (source == "Gauntlet") setCaption(label, "Гаунтлет", 77.f, .56f);
    else if (source == "Reward") setCaption(label, "Награда", 69.f, .44f);
    else if (uiText(source)) {
        auto name = translatedCaption("gauntlet " + normalized(source));
        if (!name) return;
        auto left = name->find("«"), right = name->rfind("»");
        if (left != name->npos && right != name->npos && right > left+2)
            setCaption(label, name->substr(left+2, right-left-2).c_str(), 78.f, .87f);
    }
}
void nameButton(CCMenuItemSpriteExtra* button, char const* text, float width, float scale) {
    if (!button) return;
    if (auto sprite = as<ButtonSprite>(button->getNormalImage())) {
        if (auto label = sprite->m_label) {
            setCaption(label, text, width, scale);
            label->limitLabelWidth(width, scale, 0.f);
        }
    }
}
constexpr auto kFilterText = "rueditor.localization/rating";

// More Difficulties supplies its own atlas. Keep its actual face in place
// and replace only the baked English line on known full-size frames.
void localizeMoreDifficulty(CCNode* layer) {
    if (!usePack || !Loader::get()->isModLoaded("uproxide.more_difficulties")) return;
    auto face = as<CCSprite>(layer->getChildByIDRecursive("uproxide.more_difficulties/more-difficulties-spr"));
    if (!face || face->getChildByID(kFilterText)) return;
    auto frames = CCSpriteFrameCache::get()->m_pSpriteFrames;
    constexpr std::pair<char const*, char const*> names[] = {
        {"04", "Казуал"}, {"07", "Тяжёлый"}, {"09", "Жестокий"}
    };
    for (auto [code, name] : names) {
        for (auto variant : {"", "_Legacy", "_Legendary", "_Mythic"}) {
            auto key = fmt::format("uproxide.more_difficulties/MD_Difficulty{}{}.png", code, variant);
            auto frame = as<CCSpriteFrame>(frames->objectForKey(key.c_str()));
            if (!frame || frame->getTexture() != face->getTexture() ||
                frame->getRect().origin != face->getTextureRect().origin) continue;
            auto size = face->getContentSize();
            auto rect = frame->getRect();
            float removed = rect.size.height - 32.f;
            if (removed <= 0) return;
            if (frame->isRotated()) rect.origin.x += removed;
            rect.size.height -= removed;
            face->m_obUnflippedOffsetPositionFromCenter.y += removed * .5f;
            face->setTextureRect(rect, frame->isRotated(), size);
            auto text = CCLabelBMFont::create(name, kEditorFont);
            text->setID(kFilterText);
            text->limitLabelWidth(40.f, .24f, 0.f);
            text->setPosition({size.width * .5f, size.height * .5f - 16.f});
            face->addChild(text, 1);
            return;
        }
    }
}

void nameModes(LevelSettingsLayer* popup) {
    nameButton(popup->m_classicButton, "Классика", 100.f, .49f);
    nameButton(popup->m_platformerButton, "Платформер", 100.f, .49f);
}
void nameSongTabs(SongSelectNode* songs) {
    if (!songs) return;
    nameButton(songs->m_normalButton, "В игре", 45.f, .34f);
    nameButton(songs->m_customButton, "Свои", 45.f, .34f);
}
void colorNames(LevelSettingsLayer* popup) {
    struct Caption { char const* id; char const* text; float width, scale; };
    static constexpr Caption captions[] = {
        {"bg-color-label", "Фон", 26.f, .30f},
        {"g-color-label", "Пол", 26.f, .30f},
        {"g2-color-label", "Пол 2", 28.f, .30f},
        {"line-color-label", "Линия", 30.f, .30f},
        {"mg-color-label", "План", 28.f, .30f},
        {"mg2-color-label", "План 2", 31.f, .30f},
        {"more-color-label", "Ещё", 28.f, .30f},
        {"bg-label", "Фон", 56.f, .53f},
        {"g-label", "Пол", 56.f, .53f},
        {"mg-label", "Ср. план", 62.f, .53f},
        {"options-label", "Опции", 60.f, .53f},
        {"select-color-label", "Цвета", 138.f, .75f},
        {"select-song-label", "Музыка", 120.f, .68f},
    };
    for (auto& item : captions) {
        auto label = as<CCLabelBMFont>(popup->m_mainLayer->getChildByIDRecursive(item.id));
        setCaption(label, item.text, item.width, item.scale);
    }
}

// GDDP draws its title into the bottom of its button. Retain the actual
// icon and hitbox; only cover the caption band of the two known variants.
void localizeProgression(CreatorLayer* layer) {
    if (!usePack) return;
    auto item = as<CCMenuItemSpriteExtra>(layer->getChildByIDRecursive("demon-progression-button"));
    if (!item) return;
    auto sprite = as<CCSprite>(item->getNormalImage());
    constexpr auto marker = "rueditor.localization/progression";
    if (!sprite || sprite->getChildByID(marker)) return;
    auto cache = CCSpriteFrameCache::get();
    bool known = false;
    for (auto name : {"minemaker0430.gddp_integration/DP_demonProgressionBtn.png",
                      "minemaker0430.gddp_integration/DP_demonProgressionBtnAlt.png"}) {
        auto frame = cache->spriteFrameByName(name);
        if (frame && frame->getTexture() == sprite->getTexture() &&
            frame->getRect().origin == sprite->getTextureRect().origin) { known = true; break; }
    }
    if (!known) return;
    auto size = sprite->getContentSize();
    auto strip = CCLayerGradient::create({99, 201, 32, 255}, {75, 165, 20, 255}, {1, 0});
    strip->setID(marker);
    strip->setContentSize({size.width * .852f, size.height * .147f});
    strip->setPosition({size.width * .044f, size.height * .135f});
    auto caption = Label::create("Прогресс", kEditorFont);
    caption->setLimitLabelWidth(strip->getContentWidth() - 3.f, .44f, .0f);
    caption->setPosition(strip->getContentSize() / 2);
    strip->addChild(caption);
    sprite->addChild(strip, 1);
}

// GD uses the same abbreviations in the live picker, the selected channel
// and the special-colour chooser. Never translate a numeric channel.
constexpr auto kSelectedChannel = "rueditor.localization/selected-channel";
constexpr auto kAreaValue = "rueditor.localization/area-value";
char const* channelName(std::string_view code) {
    constexpr std::pair<std::string_view, char const*> names[] = {
        {"BG", "Фон"}, {"G1", "Пол 1"}, {"G2", "Пол 2"}, {"L", "Линия"}, {"Line", "Линия"},
        {"3DL", "Линия 3D"}, {"Obj", "Объект"}, {"P1", "Цвет И1"}, {"P2", "Цвет И2"},
        {"LBG", "Светлый фон"}, {"Black", "Чёрный"}, {"White", "Белый"}, {"Lighter", "Светлее"},
        {"MG", "Ср. план"}, {"MG2", "Ср. план 2"}, {"NA", "Нет"}
    };
    for (auto [key, name] : names) if (key == code) return name;
    return nullptr;
}

// The native 40-point background is split in thirds. A 24-point layer
// button cannot fit both 13-point edges. Keep the corners and stretch
// the flat centre only, without resizing or moving the tap target.
void fitEditorFrame(ButtonSprite* button) {
    auto frame = button->m_bgSprite;
    if (!frame) return;
    auto size = frame->getContentSize();
    if (std::min(size.width, size.height) >= 27.f || frame->getCapInsets().size.width > 0) return;
    auto original = frame->getOriginalSize();
    if (original.width != 40.f || original.height != 40.f) return;
    float rim = std::min(9.f, std::min(size.width, size.height) * .45f);
    frame->setCapInsets({rim, rim, 40.f - rim * 2, 40.f - rim * 2});
    frame->setContentSize(size);
}

void groupButton(ButtonSprite* button) {
    auto label = button->m_label;
    if (!label) return;
    auto const& name = button->m_caption;
    if (name == "Add") return setCaption(label, "Добавить", 54.f, .43f);
    auto item = as<CCMenuItemSpriteExtra>(button->getParent());
    if (!item) return;
    char const* text;
    if (name == "Copy") text = "Копия";
    else if (name == "Paste") text = "Вставить";
    else if (name == "Extra") text = "Ещё";
    else if (name == "Extra2") text = "Ещё 2";
    else if (name == "Anim") text = "Аним.";
    else return;
    // Widen the entire column outwards when there is room. Keep the
    // left edge aligned to the window and the hit area equal to the face.
    float old = button->getContentWidth();
    float remaining = CCDirector::get()->getWinSize().width - rectIn(item, CCDirector::get()->getRunningScene()).getMaxX();
    float extra = std::max(0.f, std::min(50.f - old, remaining - 7.f));
    label->setFntFile(kGold);
    if (extra > 0) {
        button->m_absolute = true;
        button->m_width = old + extra - 16.f;
        button->setString(text);
        item->updateSprite();
        item->setPositionX(item->getPositionX() + extra * .5f);
        fitEditorFrame(button);
    } else label->setString(text);
    label->limitLabelWidth(button->getContentWidth() - 9.f, .42f, 0.f);
}

std::string soundAction(std::string_view source) {
    // These are event names, not the commands printed on tool buttons.
    if (source == "Place (Any)") return "Установка объекта";
    if (source == "Flip") return "Отражение";
    if (source == "Edit Group") return "Правка группы";
    if (source == "Edit Special") return "Особые настройки";
    if (source == "Auto Backup") return "Резервная копия";
    if (source == "Duplicate") return "Дублирование";
    return lookup(source);
}

void soundRows(EditorSoundsLayer* layer) {
    auto scroll = layer->m_scrollLayer;
    if (!scroll) return;
    // Only the list is rebuilt during search. Leave the input and the
    // counter on the right of each row untouched.
    visitTree(scroll, [width = scroll->m_viewSize.width - 96.f](CCNode* child) {
        auto label = as<CCLabelBMFont>(child);
        if (!label || !label->getString() || !uiText(label->getString())) return;
        auto name = soundAction(label->getString());
        if (!name.empty()) setCaption(label, name.c_str(), width, .45f);
    });
}

void emptySoundAction(EditorSFXActionConfigLayer* panel) {
    auto scroll = panel->m_scrollLayer;
    if (!scroll || !scroll->m_content) return;
    auto label = scroll->m_content->getChildByType<CCLabelBMFont>(0);
    if (!label || !label->getString()) return;
    std::string_view text = label->getString();
    if (!text.starts_with("No sounds bound") && !text.starts_with("Звуки не назначены")) return;
    // ScrollableContentLayer positions content at the top of its viewport;
    // rows below that origin have negative Y, even when the list is empty.
    auto size = scroll->m_viewSize;
    label->setPosition({size.width * .5f, -size.height * .5f});
    label->setAlignment(kCCTextAlignmentCenter);
    setCaption(label, "Звуки не назначены.\nНажми «+ Добавить звук».", size.width - 26.f, .47f);
}

constexpr auto kLiveMetric = "rueditor.localization/editor-value";
std::string editorMetric(std::string_view source) {
    auto delimiter = source.find(": ");
    if (delimiter == source.npos) return {};
    auto name = source.substr(0, delimiter);
    auto value = source.substr(delimiter + 2);
    if (value.empty() || value.find_first_not_of("xX0123456789-+.,% ") != value.npos) return {};
    constexpr std::pair<std::string_view, std::string_view> names[] = {
        {"Opacity", "Альфа"}, {"Hue", "Оттенок"}, {"Saturation", "Насыщенность"},
        {"Brightness", "Яркость"}, {"TimeMod", "Темп"}, {"Kerning", "Интервал"},
        {"Padding", "Отступ"}, {"Zoom", "Зум"}
    };
    for (auto [key, localized] : names) {
        if (key == name) return std::string(localized).append(source.substr(delimiter));
    }
    return {};
}

// A left-anchored caption shares its row with the next checkbox. Use the
// actual menu coordinates: the editor scales and animates the whole panel.
float beforeNextToggle(CCLabelBMFont* label, CCMenu* menu, float width) {
    if (!menu || label->getAnchorPoint().x > .01f || !menu->getChildrenCount()) return width;
    auto pos = menu->convertToNodeSpace(label->convertToWorldSpace({0, label->getContentHeight() / 2}));
    float right = std::numeric_limits<float>::max();
    for (auto item : menu->getChildrenExt()) {
        auto check = as<CCMenuItemToggler>(item);
        if (!check || !check->isVisible()) continue;
        auto edge = check->getPositionX() - check->getScaledContentWidth() * check->getAnchorPoint().x;
        if (edge <= pos.x || edge >= right) continue;
        if (std::abs(check->getPositionY() - pos.y) > check->getScaledContentHeight() / 2) continue;
        right = edge;
    }
    if (right == std::numeric_limits<float>::max()) return width;
    auto bound = label->convertToNodeSpace(menu->convertToWorldSpace({right - 3.f, pos.y}));
    return std::min(width, bound.x);
}

void breakCaption(std::string& text) {
    auto mid = text.size() / 2;
    auto left = text.rfind(' ', mid);
    auto right = text.find(' ', mid);
    auto split = left == text.npos || (right != text.npos && right - mid < mid - left) ? right : left;
    if (split != text.npos) text[split] = '\n';
}

} // namespace
#include "editor-text.hpp"
namespace {
void nativeArea(TextArea* area, float scale = 1.f);
void patchLabels(CCNode* root, bool settings = false) {
    bool editor = LevelEditorLayer::get() && !settings;
    if (!root || !setting("enabled") || (editor && !setting("editor"))) return;
    auto trigger = editor ? as<SetupTriggerPopup>(root) : nullptr;
    bool preserveTitle = as<LevelInfoLayer>(root) || as<InfoLayer>(root) || as<LevelListLayer>(root) ||
        as<EditLevelLayer>(root) || as<SongInfoLayer>(root);
    bool browser = as<LevelBrowserLayer>(root) && !as<LevelListLayer>(root);
    bool bindings = as<KeybindingsLayer>(root);
    bool gauntlets = as<GauntletSelectLayer>(root);
    bool credits = as<CommunityCreditsPage>(root);
    auto composer = as<NewThreadPopup>(root);
    bool threads = as<MessageThreadsPage>(root) != nullptr;
    bool hsv = as<HSVWidgetPopup>(root) != nullptr;
    bool notice = as<TOSPopup>(root);
    auto tracker = as<DeathTrackerPopup>(root);
    auto stats = as<LevelStatsInfoPopup>(root);
    auto level = tracker ? tracker->m_level : stats ? stats->m_level : nullptr;
    if (as<PauseLayer>(root)) {
        if (auto play = PlayLayer::get()) level = play->m_level;
    }
    bool pausedEditor = as<EditorPauseLayer>(root) != nullptr;
    bool compatibility = as<LevelOptionsLayer2>(root) != nullptr;
    bool pickup = trigger && as<SetupPickupTriggerPopup>(trigger);
    bool groups = editor && as<SetGroupIDLayer>(root);
    bool objectOptions = editor && as<SetupObjectOptionsPopup>(root);
    bool specials = editor && as<GJSpecialColorSelect>(root);
    auto colors = editor ? as<CustomizeObjectLayer>(root) : nullptr;
    bool pathPage = as<GJPathPage>(root);
    bool sounds = editor && as<EditorSoundsLayer>(root);
    bool soundPacks = editor && as<EditorSoundBrowserLayer>(root);
    bool soundSettings = editor && as<EditorSFXSettingsPopup>(root);
    bool soundEvent = editor && as<EditorSFXActionConfigLayer>(root);
    bool startPos = editor && as<StartPosLayer>(root);
    bool artSwitch = editor && as<SetupArtSwitchPopup>(root);
    bool shader = editor && as<SetupShaderEffectPopup>(root);
    bool collect = editor && setting("collect-missing") &&
        (trigger || as<EditorUI>(root) || pausedEditor || as<LevelSettingsLayer>(root));
    bool translateAreas = browser || (trigger && setting("translate-popups"));
    // GameSettingsLayer keeps every tab in the same tree. Only the Editor
    // pages follow the editor switch; the tab bar and Gameplay stay localized.
    std::unordered_set<CCObject*> originalControls;
    if (auto options = as<GameSettingsLayer>(root); options && !setting("editor")) {
        for (size_t t = 0; t < options->m_tabs.size() && t < options->m_tabPages.size(); ++t) {
            if (options->m_tabs[t].m_name != "Editor") continue;
            for (int page : options->m_tabPages[t]) {
                if (auto nodes = options->getPageContainer(page)) {
                    for (auto node : CCArrayExt<CCObject*>(nodes)) originalControls.insert(node);
                }
            }
        }
    }
    visitTree(root,[=, &originalControls](CCNode* child){
        if (editor) {
            if (auto label = as<CCLabelTTF>(child)) {
                editorTrueType(label, collect);
                return;
            }
            if (auto button = as<ButtonSprite>(child)) {
                fitEditorFrame(button);
                if (groups) groupButton(button);
                return;
            }
        }
        if (translateAreas) {
            if (auto area = as<TextArea>(child)) {
                nativeArea(area);
                return;
            }
        }
        if (bindings && ((child->getID() == "name-label" && child->getParent() && child->getParent()->getID() == "text") ||
                         child->getID() == "no-mods-label")) {
            if (auto action = as<Label>(child)) {
                bool hint = child->getID() == "no-mods-label";
                if (!hint && !uiText(action->getString())) return;
                auto name = hint ? "Нет модов с горячими клавишами" : lookup(action->getString());
                if (!name.empty()) {
                    // Command rows are scaled by their parent (0.35); the
                    // empty-search hint is a direct child of the scroll view.
                    auto left = action->getPositionX() - action->getScaledContentWidth() * action->getAnchorPoint().x;
                    action->setFont(hint ? kGold : kEditorFont);
                    action->setText(std::move(name));
                    action->setScale(1.f);
                    action->setLimitLabelWidth(hint ? 300.f : 410.f, hint ? .48f : 1.f, 0.f);
                    if (!hint) action->setPositionX(left + action->getScaledContentWidth() * action->getAnchorPoint().x);
                }
            }
            return;
        }
        auto label = as<CCLabelBMFont>(child);
        if (!label || !label->getString()) return;
        if (!originalControls.empty()) {
            for (auto node = child; node && node != root; node = node->getParent())
                if (originalControls.contains(node)) return;
        }
        auto const& id = label->getID();
        if (trigger && id == "song-name-label" && std::string_view(label->getString()) == "Unknown") {
            if (auto song = as<CustomSongWidget>(label->getParent()); song && (!song->m_songInfoObject || song->m_songInfoObject->m_songID == 0))
                setCaption(label, "Трек не выбран", 146.f, .45f);
            return;
        }
        if (id == "level-name" || id == "username-label" ||
            id == "creator-name" || id == "song-name" || (preserveTitle && id == "title-label") || id == "artist-label" ||
            id == "song-name-label" || id == "level-name-label" || id == "username" || id == "player-name") return;
        std::string_view source = label->getString();
        if (level && source == level->m_levelName) return;
        if (source == "•Recording•" && as<CreateGuidelinesLayer>(root)) {
            setCaption(label, "•Идёт запись•", 210.f, .76f);
            return;
        }
        auto parent = label->getParent();
        if (credits && source != "Community Credits" && source != "Special Thanks :)" && source != "OK") return;
        if (pathPage && source == "Active") { setCaption(label, "Активен", 96.f, .50f); return; }
        if (groups && (id == "trace-in-label" || id == "trace-out-label")) {
            auto text = id == "trace-in-label" ? "След\nвхода" : "След\nвыхода";
            if (source == text) return;
            label->setPositionY(label->getPositionY() + 3.f);
            label->setAlignment(kCCTextAlignmentCenter);
            setCaption(label, text, 42.f, .31f);
            return;
        }
        if (objectOptions && id == "title-label") {
            setCaption(label, "Параметры объекта", 263.f, .56f);
            return;
        }
        if (startPos && id == "free-label") { setCaption(label, "Свободно", 53.f, .38f); return; }
        if (startPos && id == "inactive-label") { setCaption(label, "Неактивна", 54.f, .38f); return; }
        if (artSwitch && source == "G:") { setCaption(label, "Пол:", 49.f, .45f); return; }
        // BG on a layer button is the background, but BG: in the RGB
        // matrix controls brightness of green. Keep the channel letters.
        if (shader && source.size() == 3 && source[2] == ':' &&
            (source[0] == 'C' || source[0] == 'B') && (source[1] == 'R' || source[1] == 'G' || source[1] == 'B')) {
            auto text = std::string(source[0] == 'C' ? "Контраст " : "Яркость ").append(source.substr(1));
            setCaption(label, text.c_str(), 55.f, .40f);
            return;
        }
        if (auto button = sounds ? as<ButtonSprite>(parent) : nullptr) {
            auto const& key = button->m_caption;
            if (key == "Transform" || key == "View" || key == "Actions") {
                setCaption(label, key == "Transform" ? "Правка" : key == "View" ? "Вид" : "Действия",
                           button->getContentWidth() - 8.f, .38f);
                return;
            }
        }
        if (soundSettings && source.ends_with(" - Settings")) {
            auto action = soundAction(source.substr(0, source.size() - 11));
            if (!action.empty()) setCaption(label, ("Настройки: " + action).c_str(), 222.f, .53f);
            return;
        }
        if (soundEvent && source == "Place (Any)") {
            setCaption(label, "Установка объекта", 312.f, .55f);
            return;
        }
        if (soundPacks) {
            if (source == "No lists found." || source == "Списки не найдены.") {
                setCaption(label, "Наборы не найдены", 297.f, .56f);
                return;
            }
            static constexpr std::pair<std::string_view, char const*> filters[] = {
                {"Create", "Создать"}, {"Featured", "Лучшие"}, {"Liked", "Лайки"}, {"Likes", "Лайки"},
                {"Download", "Загрузки"}, {"Downloads", "Загрузки"},
                {"Favorite", "Любимые"}, {"Favorites", "Любимые"}
            };
            for (auto [key, name] : filters) {
                if (source == key) {
                    setCaption(label, name, 44.f, .41f);
                    return;
                }
            }
        }
        if (colors && label == colors->m_selectedColorLabel) {
            auto name = channelName(source);
            label->setFntFile(kGold);
            if (name) setCaption(label, name, 78.f, .54f);
            label->setUserObject(kSelectedChannel, CCBool::create(true));
            return;
        }
        if (specials && as<ButtonSprite>(parent)) {
            if (auto name = channelName(source)) {
                setCaption(label, name, 46.f, .47f);
                return;
            }
        }
        if (hsv && (source == "Base HSV" || source == "Detail HSV" || source == "Setup HSV")) {
            translateLabel(label, 236.f, .8f);
            return;
        }
        if (threads) {
            if (source == "New") { setCaption(label, "Создать", 76.f, .48f); return; }
            if (source == "Legacy") { setCaption(label, "Архив", 42.f, .4f); return; }
            if (source == "Invites") { translateLabel(label, 43.f, .32f); return; }
        }
        if (composer) {
            if (source == "To:") { setCaption(label, "Кому:", 43.f, .5f); return; }
            if (label == composer->m_recipientLabel && source != "Select user" && source != "Select users") return;
            if (source.starts_with("To: ")) {
                setCaption(label, std::string("Кому: ").append(source.substr(4)).c_str(), 280.f, .6f);
                return;
            }
        }
        if (notice && source == "Notice") { translateLabel(label, 240.f, .8f); return; }
        if (gauntlets && (id.starts_with("gauntlet-") || id.starts_with("reward-") ||
            (parent && (parent->getID() == "gauntlet-node" || as<GauntletNode>(parent))))) {
            gauntletLabel(label, source);
            return;
        }
        if (id == "title" && parent && parent->getID() == "background") {
            translateLabel(label, std::max(150.f, parent->getContentWidth() - 34.f), .8f);
            return;
        }
        if (id == "menu-music-label") { setCaption(label, "Музыка\nв меню", 48.f, .35f); return; }
        if (id == "current-song-label" && source != "No songs loaded!") return;
        if (id.ends_with("-filter-label") && uiText(source)) {
            if (id == "featured-filter-label") setCaption(label, "В лучших", 94.f, .35f);
            else translateLabel(label, 94.f, .35f);
            return;
        }
        if (pausedEditor && id.empty()) {
            // The side buttons have an icon on the right. Leave the wider
            // slider caption and all unrelated sound settings alone.
            if (source == "Get Audio" || source == "Загрузить аудио") {
                label->setAlignment(kCCTextAlignmentCenter);
                setCaption(label, "Скачать\nаудио", 54.f, .29f);
                return;
            }
            if (source == "Editor SFX" || source == "Editor Audio" || source == "Звуки редактора") {
                label->setAlignment(kCCTextAlignmentCenter);
                setCaption(label, "Звуки\nредактора", 54.f, .29f);
                return;
            }
        }
        if (compatibility && id.empty() && label->getAnchorPoint().x < .1f) {
            auto text = uiText(source) ? lookup(source) : std::string(source);
            if (text.empty() || text.contains('<')) return;
            setCaption(label, text.c_str(), 127.f, .35f);
            if (label->getContentWidth() * .35f > 127.f && !text.contains('\n')) {
                breakCaption(text);
                label->setAlignment(kCCTextAlignmentLeft);
                setCaption(label, text.c_str(), 127.f, .35f);
            }
            label->limitLabelWidth(127.f, .35f, 0.f);
            return;
        }
        if (pickup && (source == "Divide" || source == "Разделить")) {
            setCaption(label, "Делить", 52.f, .35f);
            return;
        }
        if (tracker) {
            if (source == "PlayTime:") { setCaption(label, "Время:", 46.f, .45f); return; }
            if (source == "Best:") { setCaption(label, "Рекорд:", 36.f, .42f); return; }
            if (source == "Attempt Progress" || source == "No attempts yet.") {
                translateLabel(label, 205.f, .40f);
                return;
            }
        }
        if (bindings && (source == "View" || source == "Открыть")) {
            setCaption(label, "Вид", 43.f, .34f);
            return;
        }
        if (bindings && source == "Tools") { setCaption(label, "Правка", 47.f, .34f); return; }
        if (id == "id-and-size-label" || id == "achievement-label") return;
        if (parent) {
            auto const& parentID = parent->getID();
            if (parentID == "creator-name" || parentID == "creator-button" || parentID == "user-name") return;
            if (settings && id == "label" && parentID == "audio-offset") {
                setCaption(label, "Сдвиг", 50.f, .35f);
                return;
            }
        }
        if (id == "vsync-label") {
            setCaption(label, "Вертикальная\nсинхронизация", 109.f, .39f);
            label->limitLabelWidth(109.f, .39f, .0f);
            return;
        }
        if (id == "fix-label") { setCaption(label, "Коррекция", 83.f, .4f); return; }
        if (id == "advanced-label") { setCaption(label, "Ещё", 59.f, .68f); return; }
        std::string translated;
        bool compact = false, heading = false, optionRow = false;
        bool english = uiText(source);
        if (settings && (source == "Keys" || source == "Ключи")) translated = "Клавиши";
        else if (editor && source == "MG:") translated = "Ср. план:";
        else if (editor && (english || source == "• My Objects")) {
            translated = editorMetric(source);
            if (!translated.empty()) {
                label->setUserObject(kLiveMetric, CCBool::create(true));
            } else {
                auto key = normalized(source);
                heading = trigger && (key.starts_with("setup ") || key.ends_with(" trigger") || id == "trigger-name-label");
                optionRow = key.starts_with("hide p") || key.starts_with("disable p") ||
                    key == "hide mg" || key == "streak additive" || key == "unlink dual gravity" ||
                    key == "boost slide" || key == "edit respawn time";
                bool colon = key.ends_with(':');
                if (colon) key.pop_back();
                auto it = editorCaptions().find(key);
                if (it != editorCaptions().end() && !overrides.contains(key)) {
                    translated = it->second;
                    if (colon) translated += ':';
                    compact = true;
                }
            }
        }
        if (translated.empty() && english) translated = lookup(source);
        if (translated.empty() && collect && english) recordMissingCaption(source);
        if (translated.empty() || translated == source || translated.contains('<')) return;
        if (objectOptions && label->getAnchorPoint().x < .1f) {
            label->setAlignment(kCCTextAlignmentLeft);
            setCaption(label, translated.c_str(), 81.f, .35f);
            return;
        }
        // Checkboxes often reserve two narrow lines. Restore the break at
        // a word boundary in the translation, not at an English byte offset.
        if (!compact && source.contains('\n') && !translated.contains('\n'))
            breakCaption(translated);
        auto old = label->getContentSize();
        if (old.width <= 0 || old.height <= 0) return;
        label->setFntFile(localizedFont(label));
        label->setString(translated.c_str());
        auto now = label->getContentSize();
        if (now.width <= 0 || now.height <= 0) return;
        // An isolated label has to fit between its original neighbours.
        // On a button, use the actual space around the caption, not the
        // width of the English word (e.g. "Save" vs "Сохранить").
        float available = old.width * 1.08f;
        float allowedHeight = old.height;
        if (settings && id == "label" && std::abs(label->getScaleX()) > 0) {
            available = std::max(available, 110.f / std::abs(label->getScaleX()));
            if (translated.contains('\n')) allowedHeight = std::max(allowedHeight, 25.f / std::abs(label->getScaleY()));
        }
        if (trigger && label->getScaleX() > 0) {
            // Most native checkbox captions are only two or three Latin letters.
            // Their usable column is wider than that ink. Preserve the anchor
            // and line spacing, including densely packed shader controls.
            float scale = label->getScaleX();
            float room = label->getAnchorPoint().x < .1f ? 45.f : 34.f;
            if (heading) room = std::max(room, trigger->m_width - 124.f);
            if (optionRow) room = 116.f;
            if (id == "copy-color-label") room = 58.f;
            if (id == "fade-time-label") room = 91.f;
            if (id == "player-color-1-label" || id == "player-color-2-label") room = 58.f;
            if (id == "copy-color-label" || id == "fade-time-label") available = room / scale;
            else available = std::max(available, room / scale);
            if (compact && translated.contains('\n')) allowedHeight = std::max(allowedHeight, 19.f / scale);
            available = beforeNextToggle(label, trigger->m_buttonMenu, available);
        }
        if (auto button = as<ButtonSprite>(label->getParent()); button && button->m_label == label) {
            float x = label->getPositionX();
            float room = 2 * std::min(x, button->getContentWidth() - x);
            float scale = std::abs(label->getScaleX());
            if (room > 0 && scale > 0) available = room * .84f / scale;
        }
        float fit = std::min({available / now.width, allowedHeight / now.height, 1.1f});
        label->setScale(std::min(std::abs(label->getScaleX()), std::abs(label->getScaleY())) * fit);
    });
}
void fitByline(CCLabelBMFont* author, std::string_view name, float maxWidth, CCNode* title, CCNode* limit) {
    auto item = as<CCMenuItemSpriteExtra>(author->getParent());
    auto text = std::string("от ").append(name);
    auto scale = author->getScaleX();
    bool gold = localizedFont(author) == kGold;
    author->setFntFile(gold ? kGold : kEditorFont);
    author->setString(text.c_str());
    auto space = item ? item->getParent() : author->getParent();
    float start = title ? rectIn(title, space).getMaxX() + 5.f : 0.f;
    if (title && limit) {
        auto room = rectIn(limit, space).getMinX() - start - 4.f;
        if (room > 0) maxWidth = std::min(room, maxWidth);
    }
    author->limitLabelWidth(maxWidth, scale, 0.f);
    if (item && item->getNormalImage() == author) item->updateSprite();
    if (title) {
        CCNode* target = item ? static_cast<CCNode*>(item) : author;
        target->setPositionX(target->getPositionX() + start - rectIn(author, space).getMinX());
    }
}
void byline(CCNode* root, std::string_view name, float maxWidth, CCNode* title = nullptr, CCNode* limit = nullptr) {
    if (!root || name.empty() || !setting("enabled")) return;
    CCLabelBMFont* author = nullptr;
    visitTree(root, [&](CCNode* n) {
        auto label = as<CCLabelBMFont>(n);
        if (!label || !label->getString()) return;
        std::string_view text = label->getString();
        if (!text.ends_with(name)) return;
        auto prefix = text.substr(0, text.size() - name.size());
        auto parent = label->getParent();
        bool named = n->getID() == "creator-name" || (parent &&
            (parent->getID() == "creator-name" || parent->getID() == "creator-button"));
        if (!named && prefix.empty() && !as<CCMenuItemSpriteExtra>(parent)) return;
        if (named || prefix.empty() || prefix == "By " || prefix == "by " || prefix == "By: " ||
            prefix == "Автор: " || prefix == "Автор " || prefix == "АВТОР: " || prefix == "от " || prefix == "От ")
            author = label;
    });
    if (author) fitByline(author, name, maxWidth, title, limit);
}
void positionSongButton(CustomSongWidget* widget) {
    auto menu = widget->m_buttonMenu;
    auto item = menu ? menu->getChildByID(kSongButton) : nullptr;
    if (!item) return;
    bool show = widget->m_songInfoObject && !widget->m_songInfoObject->m_songName.empty() &&
        widget->m_songLabel->isVisible() && setting("song-titles");
    item->setVisible(show);
    if (!show) return;

    // Reserve the widest action even when hidden, so changing from
    // download to cancel to delete doesn't move the touch target.
    float right = rectIn(widget->m_deleteBtn, menu).getMinX();
    for (auto action : {widget->m_downloadBtn, widget->m_cancelDownloadBtn, widget->m_playbackBtn})
        if (action) right = std::min(right, rectIn(action, menu).getMinX());
    float x = right - 2.f - item->getContentWidth() * .5f;
    float y = rectIn(widget->m_songLabel, menu).getMinY() - 2.f - item->getContentHeight() * .5f;
    auto more = widget->m_moreBtn;
    if (more && more->isVisible()) {
        auto box = rectIn(more, menu);
        y = std::min(y, box.getMidY());
        auto overlap = box.getMaxX() + 4.f - (x - item->getContentWidth() * .5f);
        if (overlap > 0) more->setPositionX(more->getPositionX() - overlap);
        if (auto artist = widget->m_artistLabel) {
            auto author = rectIn(artist, menu);
            auto room = rectIn(more, menu).getMinX() - author.getMinX() - 3.f;
            if (room > 0 && author.size.width > room)
                artist->setScale(artist->getScaleX() * room / author.size.width);
        }
    }
    item->setPosition({x, y});
}

void fitSongDetails(CustomSongWidget* widget) {
    if (!widget || widget->m_isMusicLibrary || (!widget->m_bgSpr && !widget->m_isInCell)) return;
    auto label = widget->m_songIDLabel;
    if (!label || !label->isVisible() || label->getContentWidth() <= 0) return;
    auto box = rectIn(label, widget);
    float right = widget->m_bgSpr ? rectIn(widget->m_bgSpr, widget).getMaxX() - 10.f :
                                   std::numeric_limits<float>::max();
    auto reserveButtons = [&](CCMenu* menu) {
        if (!menu || !menu->isVisible()) return;
        for (auto action : menu->getChildrenExt()) {
            if (!action->isVisible()) continue;
            auto hit = rectIn(action, widget);
            if (hit.getMaxY() <= box.getMinY() || hit.getMinY() >= box.getMaxY() ||
                hit.getMinX() <= box.getMinX()) continue;
            right = std::min(right, hit.getMinX() - 6.f);
        }
    };
    reserveButtons(widget->m_buttonMenu);
    // In the downloaded list the bin is owned by the cell, not the widget.
    if (widget->m_isInCell && widget->getParent())
        reserveButtons(widget->getParent()->getChildByType<CCMenu>(0));
    float room = right - box.getMinX();
    if (room > 0 && box.size.width > room)
        label->setScale(label->getScale() * room / box.size.width);
}

std::string songMetadata(std::string_view source) {
    bool song = source.starts_with("SongID: ");
    if (!song && (!(source.starts_with("ID: ") || source.starts_with("Songs: ") || source.starts_with("SFX: ")) ||
        !source.contains("Size: "))) return {};
    // Preserve the actual ID (including NONG), progress and genre suffix.
    std::string text(source);
    if (song) text.replace(0, 7, "ID трека:");
    utils::string::replaceIP(text, "Songs: ", "Треков: ");
    utils::string::replaceIP(text, "SFX: ", "Звуков: ");
    utils::string::replaceIP(text, "Size: ", "Размер: ");
    utils::string::replaceIP(text, " MB", " МБ");
    utils::string::replaceIP(text, " KB", " КБ");
    utils::string::replaceIP(text, "MB", " МБ");
    utils::string::replaceIP(text, "KB", " КБ");
    utils::string::replaceIP(text, "s)", " с)");
    return text;
}
void songDetails(CCLabelBMFont* label) {
    if (!label || !label->getString()) return;
    auto text = songMetadata(label->getString());
    if (!text.empty()) setCaption(label, text.c_str(), std::max(label->getScaledContentWidth(), 110.f), .48f);
}
void artistByline(CustomSongWidget* widget) {
    if (!widget || !widget->m_artistLabel || !widget->m_songInfoObject || !setting("enabled")) return;
    auto& name = widget->m_songInfoObject->m_artistName;
    auto label = widget->m_artistLabel;
    if (name.empty() || !label->getString()) return;
    std::string_view value = label->getString();
    auto start = value.find(name);
    if (start == value.npos) return;
    // In library rows the artist is a centred button in the same line as the
    // song. Refit its hitbox as well as its caption after adding the prefix.
    if (widget->m_isMusicLibrary && widget->m_songLabel) {
        if (LevelEditorLayer::get() && !setting("editor")) return;
        auto limit = widget->m_favoriteBtn;
        if (!limit || !limit->isVisible()) limit = widget->m_downloadBtn;
        fitByline(label, value.substr(start), 125.f, widget->m_songLabel, limit);
        return;
    }
    if (!value.ends_with(name)) return;
    float width = 125.f;
    if (auto more = widget->m_moreBtn; more && more->isVisible()) {
        auto space = rectIn(more, widget).getMinX() - rectIn(label, widget).getMinX() - 3.f;
        if (space > 12.f) width = space;
    }
    auto text = std::string("от ") + name;
    setCaption(label, text.c_str(), width, .7f);
}
void levelLength(CCLabelBMFont* label, GJGameLevel* level, float available) {
    if (!label || !level || !setting("enabled")) return;
    static constexpr char const* lengths[] = {"Мини", "Короткий", "Медиум", "Долгий", "XL", "Платф."};
    auto index = level->m_levelLength;
    if (index >= 0 && index < std::size(lengths)) setCaption(label, lengths[index], available, .40f);
}
void pageRange(CCLabelBMFont* label, int start, int pageSize, int total) {
    if (!label || total <= 0 || pageSize <= 0 || !setting("enabled")) return;
    auto text = fmt::format("{}–{} из {}", start + 1, std::min(start + pageSize, total), total);
    label->setFntFile(kGold);
    label->setString(text.c_str());
    label->limitLabelWidth(100.f, .6f, .0f);
}

std::string const* speech = nullptr;

bool renderingNews = false;

bool nativeHint(std::string_view text) {
    return text.starts_with("- Create guidelines ") || text.starts_with("- Find the BPM ") ||
        text.starts_with("- Tap on the screen ") ||
        text.starts_with("Tap <cg>New") || text.starts_with("You have not ") ||
        text.starts_with("This <cg>") || text.starts_with("You can <cl>") ||
        text.starts_with("There may or may not exist");
}

// GD sizes dialogue by the English line breaks. Measure the Russian ink in
// points, not UTF-8 bytes. Timing and color commands do not occupy a glyph.
std::string wrapText(std::string const& text, float scale, float available, char const* file = kPlain) {
    auto font = BitmapFont::load(file);
    auto decoded = utils::string::utf8ToUtf32(text);
    if (!font || !decoded) return text;
    auto& glyphs = font->getCharDefs();
    auto chars = std::move(decoded).unwrap();
    size_t space = std::u32string::npos;
    float width = 0, lastBreak = 0;
    for (size_t i = 0; i < chars.size(); ++i) {
        auto c = chars[i];
        if (c == '<') {
            auto end = chars.find('>', i+1);
            if (end != chars.npos) { i = end; continue; }
        }
        if (c == '\n') { space = chars.npos; width = 0; continue; }
        if (auto it = glyphs.find(c); it != glyphs.end()) width += it->second.xAdvanceScaled * scale;
        if (c == ' ') {
            // Keep a short preposition with its noun. In particular, keep the
            // mode together on the second line of a level achievement.
            auto previous = space == chars.npos ? 0 : space + 1;
            auto word = std::u32string_view(chars).substr(previous, i - previous);
            if (space == chars.npos || (word != U"в" && word != U"на" && word != U"за" &&
                word != U"из" && word != U"и" && word != U"с" && word != U"у" &&
                word != U"в режиме" && word != U"в обычном")) {
                space = i;
                lastBreak = width;
            }
        }
        if (width > available && space != chars.npos) {
            chars[space] = '\n';
            width -= lastBreak;
            space = chars.npos;
        }
    }
    return utils::string::utf32ToUtf8(chars).unwrapOr(text);
}

// Some cards are created with an empty TextArea and then filled with
// fitString or setString. Apply the final text only to the actual card.
void setArea(TextArea* area, std::string const& text, float maxWidth, float scale, float lineHeight) {
    if (!area || text.empty()) return;
    area->m_fontFile = kEditorFont;
    area->m_scale = scale;
    area->m_width = maxWidth;
    area->m_height = lineHeight;
    area->setString(wrapText(text, scale, maxWidth - 4.f, kEditorFont));
}

std::string areaTranslation(TextArea* area) {
    if (!area || !area->m_label || !area->m_label->m_lines) return {};
    std::string source;
    for (auto line : CCArrayExt<CCLabelBMFont*>(area->m_label->m_lines)) {
        if (!source.empty()) source += ' ';
        source += line->getString();
    }
    return uiText(source) ? lookup(source) : std::string();
}
void nativeArea(TextArea* area, float scale) {
    auto value = areaTranslation(area);
    if (!value.empty()) setArea(area, value, area->m_width, scale, area->m_height);
}

// English uses three sprites ("… of Power"). In Russian the middle frame
// is transparent, so close its gap. The lock still marks an inactive patch.
void arrangePowerTitle(FLAlertLayer* panel) {
    if (!usePack) return;
    auto page = as<GJPathPage>(panel);
    bool shards = as<ShardsPage>(panel) != nullptr;
    if (!page && !shards && !as<GJPathsLayer>(panel)) return;
    auto cache = CCSpriteFrameCache::get();
    auto first = page ? cache->spriteFrameByName(fmt::format("pathLabel_{:02}_001.png", page->m_pathNumber).c_str())
                      : cache->spriteFrameByName(shards ? "label_shards_001.png" : "label_paths_001.png");
    auto second = page ? nullptr : cache->spriteFrameByName("label_power_001.png");
    if (!first) return;
    CCSprite *left = nullptr, *right = nullptr;
    visitTree(panel->m_mainLayer, [&](CCNode* node) {
        auto sprite = as<CCSprite>(node);
        if (!sprite || sprite->getTexture() != first->getTexture()) return;
        auto origin = sprite->getTextureRect().origin;
        if (origin == first->getRect().origin) left = sprite;
        if (second && origin == second->getRect().origin) right = sprite;
    });
    if (!left) return;
    if (page) {
        // Locked pages also use GD's greyscale shader. Restore normal drawing
        // just on the caption; leave the lock, rewards and state untouched.
        left->setShaderProgram(CCShaderCache::sharedShaderCache()->programForKey(kCCShader_PositionTextureColor));
        left->setColor({255,255,255});
    } else if (right && left->getParent() == right->getParent()) {
        if (shards) {
            float mid = (left->getPositionX() + right->getPositionX()) * .5f;
            left->setPositionX(mid - 6.f - right->getScaledContentWidth() * .5f);
            right->setPositionX(mid + 6.f + left->getScaledContentWidth() * .5f);
        } else {
            float mid = (left->getPositionY() + right->getPositionY()) * .5f;
            left->setPositionY(mid + 20.f);
            right->setPositionY(mid - 20.f);
        }
    }
}

std::string alertCaption(char const* source) {
    auto value = lookup(source);
    if (value.empty()) value = source;
    utils::string::replaceIP(value, "\n", " ");
    return value;
}

std::array<Ref<CCTexture2D>, 3> atlases;
} // namespace

#include "titles.hpp"
#include "mod-settings.hpp"
#include "veur-room.hpp"
#include "level-stats.hpp"
#include "online-help.hpp"

// Geode can replace the labels after scheduled updates, including in download
// callbacks. A negative-z child runs immediately before the loading UI is drawn.
class LoadingStatusTranslation final : public CCNode {
    void draw() override {
        auto layer = getParent();
        auto status = as<Label>(layer->getChildByID("geode-small-label"));
        if (!status) return;
        auto text = std::string_view(status->getString());
        if (uiText(text)) {
            if (auto value = lookup(text); !value.empty()) {
                status->setFont(kGold);
                status->setText(std::move(value));
                status->setLimitLabelWidth(CCDirector::get()->getWinSize().width - 60.f, .45f);
            }
        }
        if (auto mod = as<Label>(layer->getChildByID("geode-small-label-2"))) {
            if (std::string_view(mod->getString()) == "Unknown") {
                mod->setFont(kGold);
                mod->setText("Загрузка мода…");
            }
        }
    }
};

class $modify(RUStartup, LoadingLayer) {
    static void onModify(auto& self) {
        (void)self.setHookPriority("LoadingLayer::init", Priority::Early);
    }
    bool init(bool refresh) {
        if (!LoadingLayer::init(refresh)) return false;
        if (!setting("enabled")) return true;
        bindScreenArt(this, "GJ_LaunchSheet.png", "GJ_logo_001.png", "RobTopLogoBig_001.png");
        float width = std::min(494.f, CCDirector::get()->getWinSize().width - 48.f);
        translateLabel(m_caption, width, .66f);
        if (auto text = areaTranslation(m_textArea); !text.empty()) {
            // GD uses the text area for the visible tip, not the hidden caption.
            m_textArea->m_fontFile = kGold;
            m_textArea->m_scale = 1.f;
            m_textArea->m_width = width / .6f;
            m_textArea->m_height = 30.f;
            m_textArea->setScale(.6f);
            m_textArea->setString(wrapText(text, .6f, width - 5.f, kGold));
        }
        auto status = new LoadingStatusTranslation;
        status->init();
        addChild(status, -1);
        status->release();
        return true;
    }
};

class $modify(RUResources, CCFileUtils) {
    std::string fullPathForFilename(char const* name, bool skipSuffix) {
        if (name && !readingEditorSheet) if (auto path = imagePath(name)) return *path;
        return CCFileUtils::fullPathForFilename(name, skipSuffix);
    }
};

class $modify(RUTextureCache, CCTextureCache) {
    CCTexture2D* addImage(char const* name, bool skipSuffix) {
        if (name) if (auto path = imagePath(name)) return CCTextureCache::addImage(path->c_str(), true);
        return CCTextureCache::addImage(name, skipSuffix);
    }
    void addImageAsync(char const* name, CCObject* target, SEL_MenuHandler selector, int tag, CCTexture2DPixelFormat format) {
        if (name) if (auto path = imagePath(name)) name = path->c_str();
        CCTextureCache::addImageAsync(name, target, selector, tag, format);
    }
};

// Geode keys hooks by method name within each $modify, not by signature.
// Keep the three entry points separate or only one overload gets installed.
class $modify(RUSheetRegistration, CCSpriteFrameCache) {
    void addSpriteFramesWithFile(char const* plist, CCTexture2D* texture) {
        if (plist && texture) {
            if (auto path = imagePath(plist, ".plist")) texture = sheetTexture(*path, texture);
        }
        CCSpriteFrameCache::addSpriteFramesWithFile(plist, texture);
    }
};

class $modify(RUSheetFile, CCSpriteFrameCache) {
    void addSpriteFramesWithFile(char const* plist, char const* filename) {
        if (filename) {
            if (auto path = imagePath(filename)) filename = path->c_str();
        }
        CCSpriteFrameCache::addSpriteFramesWithFile(plist, filename);
    }
};

class $modify(RUSheetPlist, CCSpriteFrameCache) {
    void addSpriteFramesWithFile(char const* plist) {
        if (auto path = plist ? imagePath(plist, ".plist") : nullptr) {
            if (auto texture = CCTextureCache::get()->addImage(path->c_str(), true))
                return CCSpriteFrameCache::addSpriteFramesWithFile(plist, texture);
        }
        CCSpriteFrameCache::addSpriteFramesWithFile(plist);
    }
};

class $modify(RUMenuAtlases, MenuLayer) {
    bool init() {
        // The menu constructs its buttons before TexturesLoaded is sent.
        if (!texturesReady) bindInterfaceAtlases();
        return MenuLayer::init();
    }
};

class $modify(RUTreasureArt, SecretRewardsLayer) {
    bool init(bool fromShop) {
        if (!SecretRewardsLayer::init(fromShop)) return false;
        bindScreenArt(this, "TreasureRoomSheet.png", "treasureRoomLabel_001.png",
                      "tier1label_001.png", "tier2label_001.png");
        return true;
    }
};

class $modify(RUShopArt, GJShopLayer) {
    bool init(ShopType type) {
        if (!GJShopLayer::init(type)) return false;
        switch (type) {
            case ShopType::Normal:
            case ShopType::Secret:
            case ShopType::Community:
                bindScreenArt(this, "GJ_ShopSheet01.png", "shopSign_001.png",
                              "shopSign2_001.png", "shopSign3_001.png");
                break;
            case ShopType::Mechanic:
                bindScreenArt(this, "GJ_ShopSheet02.png", "shopSign4_001.png");
                break;
            case ShopType::Diamond:
                bindScreenArt(this, "GJ_ShopSheet03.png", "shopSign5_001.png");
                break;
            case ShopType::Paths: break;
        }
        return true;
    }
};

class $modify(RUOpenEditor, LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        bindAtlas("GJ_GameSheet02.png", "edit_eMoveComBtn_001.png");
        return LevelEditorLayer::init(level, noUI);
    }
};

class $modify(RUFixDialog,FLAlertLayer) {
    static void onModify(auto& self) {
        // Preserve the original color tags before the game lays out the alert.
        (void)self.setHookPriority("FLAlertLayer::init", Priority::Early);
    }
    bool init(FLAlertLayerProtocol* protocol,char const* title,std::string desc,char const* btn1,char const* btn2,float width,bool scroll,float height,float textScale){
        bool localize = !desc.empty() && setting("enabled") &&
            (!LevelEditorLayer::get() || setting("editor")) && setting("translate-popups");
        if (localize && btn1) {
            auto key = normalized(desc);
            Label* body = nullptr;
            if (auto text = matchRich(key)) {
                body = Label::createRich(*text, kPlain);
            } else if (auto text = lookup(desc); !text.empty()) {
                auto rich = text.contains("<c") ? text : colorExisting(desc, text);
                body = rich.empty() ? Label::create(std::move(text), kPlain) : Label::createRich(std::move(rich), kPlain);
            }
            if (body) {
                // GD's text overload sizes the frame from the English body.
                // Keep the native alert, delegate, button tags and back handling.
                if (!FLAlertLayer::init(105)) return false;
                auto caption = Label::create(title && *title ? alertCaption(title) : "Справка", kGold);
                float minimum = std::max(btn2 ? 288.f : 0.f, caption->getContentWidth() * .85f + 40.f);
                TextLayout layout(body, TextLayout::Kind::Help, minimum);
                m_width = layout.width;
                m_height = layout.height;
                m_alertProtocol = protocol;
                setKeypadEnabled(true);
                auto screen = CCDirector::get()->getWinSize();
                CCPoint center{screen.width / 2, screen.height / 2};
                auto frame = cocos2d::extension::CCScale9Sprite::create("square01_001.png", {0, 0, 94.f, 94.f});
                frame->setID("background");
                frame->setContentSize({m_width, m_height});
                frame->setPosition(center);
                m_mainLayer->addChild(frame, -1);

                caption->setID("title");
                caption->setLimitLabelWidth(m_width - 40.f, .85f, .0f);
                caption->setPosition({center.x, center.y + m_height / 2 - 23.f});
                m_mainLayer->addChild(caption);
                layout.attach(m_mainLayer, center)->setID(kRich);

                m_buttonMenu = CCMenu::create();
                m_buttonMenu->setPosition(center);
                m_mainLayer->addChild(m_buttonMenu, 2);
                float buttonWidth = btn2 ? std::min(124.f, (m_width - 54.f) / 2) : 94.f;
                auto addButton = [&](char const* source, int index, float x) {
                    auto name = alertCaption(source);
                    auto sprite = ButtonSprite::create(name.c_str(), static_cast<int>(buttonWidth - 16.f),
                        0, .7f, true, kGold, "GJ_button_01.png", 30.f);
                    auto item = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(FLAlertLayer::onButton));
                    item->setID(index ? "button-2" : "button-1");
                    item->setTag(index);
                    item->setPosition({x, -m_height / 2 + 29.f});
                    m_buttonMenu->addChild(item);
                    return sprite;
                };
                float offset = (buttonWidth + 14.f) / 2;
                m_button1 = addButton(btn1, 0, btn2 ? -offset : 0.f);
                if (btn2) m_button2 = addButton(btn2, 1, offset);
                return true;
            }
        }
        return FLAlertLayer::init(protocol, title, std::move(desc), btn1, btn2, width, scroll, height, textScale);
    }
    void onEnter() {
        FLAlertLayer::onEnter();
        arrangePowerTitle(this);
        // These native subclasses override show() without calling the base.
        if (as<VideoOptionsLayer>(this) || as<FollowRewardPage>(this) || as<CommunityCreditsPage>(this) ||
            as<CharacterColorPage>(this) || as<TopArtistsLayer>(this) || as<NewgroundsInfoLayer>(this) ||
            as<AutoSaveSettingsLayer>(this) || as<LevelStatsInfoPopup>(this) || as<MessageThreadsPage>(this) ||
            as<NewThreadPopup>(this) || as<CustomSongLayer>(this) || as<SetupObjectOptionsPopup>(this) ||
            as<GJPathPage>(this)) patchLabels(this);
    }
    void show(){
        FLAlertLayer::show();
        patchModSettings(this);
        if (getID() == kCommentPopup || (m_mainLayer && m_mainLayer->getChildByID(kRich))) return;
        if (as<SetupTriggerPopup>(this)) return;
        if (as<InfoLayer>(this)) return;
        patchLabels(this);
        if (auto info = as<SongInfoLayer>(this)) songInfoTitleButton(info);
        if (auto prefs = as<LevelSettingsLayer>(this); prefs && setting("enabled") && setting("editor")) {
            nameModes(prefs);
            nameSongTabs(prefs->m_songSelectNode);
            colorNames(prefs);
        }
    }
};

// Trigger panels have their own show implementation. It does not delegate
// to FLAlertLayer::show on Windows, so translate their controls here.
class $modify(RUTriggerPanel, SetupTriggerPopup) {
    void show() {
        SetupTriggerPopup::show();
        patchLabels(this, as<GameSettingsLayer>(this) != nullptr);
        if (!setting("enabled") || !setting("editor")) return;
        if (auto action = as<EditorSFXActionConfigLayer>(this)) emptySoundAction(action);
        if (as<SetupAreaAnimTriggerPopup>(this) && m_inputNodes) {
            // Keep the "NA" sentinel in the numeric input and its delegate.
            // Only the rendered label should show a dash, including on reset.
            for (auto [_, input] : CCDictionaryExt<int, CCTextInputNode*>(m_inputNodes)) {
                if (auto label = input->m_textLabel) {
                    label->setUserObject(kAreaValue, CCBool::create(true));
                    if (std::string_view(label->getString()) == "NA") {
                        label->setFntFile(kEditorFont);
                        label->setString("—");
                    }
                }
            }
        }
    }
};

class $modify(RUEditorButton, ButtonSprite) {
    void updateBGImage(char const* filename) {
        if (!LevelEditorLayer::get() || !setting("enabled") || !setting("editor"))
            return ButtonSprite::updateBGImage(filename);
        // updateBGImage replays m_caption and recomputes the hitbox from
        // the English word. Let it do that, then restore only translated ink.
        std::string translated;
        float scale = 1.f;
        if (m_label && m_label->getString() && m_label->getString() != m_caption) {
            std::string_view font = m_label->getFntFile();
            if (font == kEditorFont || font == kGold) {
                translated = m_label->getString();
                scale = m_label->getScaleX();
            }
        }
        ButtonSprite::updateBGImage(filename);
        fitEditorFrame(this);
        if (!translated.empty()) {
            m_label->setString(translated.c_str());
            m_label->setScale(scale);
        }
    }
};

class $modify(RUObjectColors, CustomizeObjectLayer) {
    void onSelectMode(CCObject* sender) {
        CustomizeObjectLayer::onSelectMode(sender);
        if (setting("enabled") && setting("editor")) translateLabel(m_titleLabel, 210.f, .75f);
    }
};

class $modify(RUFixComment,CommentCell) {
    struct Fields {
        async::TaskHolder<web::WebResponse> request;
        std::string cached;
    };

    void loadFromComment(GJComment* comment) {
        m_fields->request.cancel();
        m_fields->cached.clear();
        if (auto prev = getChildByID(kComment)) prev->removeFromParentAndCleanup(true);
        CommentCell::loadFromComment(comment);
        if (comment && setting("enabled")) {
            if (auto date = as<CCLabelBMFont>(getChildByIDRecursive("date-label")); date && date->getString()) {
                auto text = lookup(date->getString());
                if (!text.empty()) setCaption(date, text.c_str(), 83.f, .46f);
            }
        }
        if (!comment || comment->m_commentDeleted || comment->m_isSpam || PlayLayer::get() ||
            LevelEditorLayer::get() || rucomment::trim(comment->m_commentString).empty() ||
            !setting("enabled") || !setting("comments")) return;

        auto cell = getContentSize();
        if (cell.width < 50 || cell.height < 22) cell = CCSize(m_width, m_height);
        if (cell.width < 50 || cell.height < 22) return;
        auto target = getChildByIDRecursive("like-button");
        if (!target) target = m_likeLabel;
        if (!target) return;

        auto like = rectIn(target, this);
        float radius = m_compactMode ? 8.f : 10.f;
        if (!m_compactMode) {
            if (auto area = m_mainLayer->getChildByType<TextArea>(0))
                fitTextBody(area, this, std::min(cell.height - 26.f, like.getMinY() - 1.f), 10.f);
        }
        // Find a free slot in the header without moving the other controls.
        std::vector<CCRect> occupied;
        visitTree(this, [&](CCNode* node) {
            if (node->isVisible() && (as<CCMenuItem>(node) || as<CCLabelBMFont>(node) ||
                as<TextArea>(node) || as<SimplePlayer>(node) || node->getID() == "mod-badge" ||
                node->getID() == "friend-icon")) occupied.push_back(rectIn(node, this));
        });
        auto findSlot = [&]() -> std::optional<CCPoint> {
            for (float y : {like.getMidY(), cell.height - radius - 5.f}) {
                if (y < radius + 2 || y > cell.height - radius - 2) continue;
                float x = std::min(cell.width - radius - 2, like.getMinX() - radius - 3);
                while (x >= radius + 2) {
                    CCRect area{x - radius, y - radius, 2 * radius, 2 * radius};
                    auto hit = std::find_if(occupied.begin(), occupied.end(),
                        [&](CCRect const& box) { return intersects(area, box); });
                    if (hit == occupied.end()) return CCPoint{x, y};
                    x = hit->getMinX() - radius - 3;
                }
            }
            return std::nullopt;
        };
        auto pos = findSlot();
        if (!pos) return;
        auto art = ruIcon(radius * 2);
        if (!art) return;
        auto button = CCMenuItemSpriteExtra::create(art, this, menu_selector(RUFixComment::onTranslate));
        auto menu = CCMenu::create();
        menu->setID(kComment);
        menu->setAnchorPoint({0, 0});
        menu->setContentSize(cell);
        menu->setPosition({0, 0});
        button->setPosition(*pos);
        menu->addChild(button);
        addChild(menu, 25);
    }

    void onTranslate(CCObject*) {
        if (!m_comment || m_fields->request.isPending() || !setting("enabled") || !setting("comments")) return;
        if (!m_fields->cached.empty()) return CommentPopup::display(m_fields->cached);
        translateRemaining(0, {});
    }

    void translateRemaining(size_t offset, std::string translated) {
        auto text = rucomment::trim(m_comment->m_commentString);
        while (offset < text.size()) {
            auto remaining = text.substr(offset);
            auto first = remaining.find_first_not_of(rucomment::spaces);
            if (first != 0) {
                translated.append(remaining.substr(0, first));
                if (first == remaining.npos) break;
                offset += first;
                continue;
            }
            auto icon = nextEmote(remaining);
            if (!icon.empty() && icon.data() == remaining.data()) {
                translated.append(icon);
                offset += icon.size();
                continue;
            }
            auto words = icon.empty() ? remaining : remaining.substr(0, icon.data() - remaining.data());
            auto length = rucomment::queryLength(words);
            if (!length) return CommentPopup::display("Не удалось прочитать текст комментария.");
            auto part = rucomment::trim(words.substr(0, length));
            auto local = localComment(part);
            if (local.empty()) return requestPart(offset, part, std::move(translated));
            translated += local;
            offset += part.size();
        }
        if (translated.empty()) return;
        m_fields->cached = std::move(translated);
        CommentPopup::display(m_fields->cached);
    }

    void requestPart(size_t offset, std::string_view words, std::string translated) {
        web::WebRequest request;
        request.timeout(asp::Duration::fromSecs(15))
            .param("langpair", "autodetect|ru")
            .param("q", std::string(words));
        m_fields->request.spawn(request.get("https://api.mymemory.translated.net/get"),
            [this, id = m_comment->m_commentID, offset, length = words.size(), translated = std::move(translated)]
            (web::WebResponse response) mutable {
                if (!isRunning() || !m_comment || m_comment->m_commentID != id ||
                    !setting("enabled") || !setting("comments")) return;
                if (response.code() == 429) return CommentPopup::display(rucomment::quotaError);
                if (!response.ok()) return CommentPopup::display("Не удалось связаться с переводчиком. Попробуй ещё раз.");
                auto json = response.json();
                if (!json) return CommentPopup::display("Не удалось прочитать ответ переводчика.");
                auto text = rucomment::trim(m_comment->m_commentString);
                auto part = rucomment::readReply(json.unwrap(), text.substr(offset, length));
                if (!part) return CommentPopup::display(part.unwrapErr());
                if (translated.empty()) translated = std::move(part).unwrap();
                else translated += part.unwrap();
                translateRemaining(offset + length, std::move(translated));
            });
    }
};

$on_mod(Loaded) {
    installOverrides();
    // Parse once while Geode is loading, before the first button press.
    terms();
    richMap();
    commentPhrases();
    awards();
    soundFolders();
    mapPacks();
    titleNames();
    messages();
    editorCaptions();
    templates();
    preparePack();
    listenForSettingChanges<bool>("enabled", [](bool) { packSettingChanged(true); });
    for (auto key : {"pack", "editor", "editor-pack", "original-logo"})
        listenForSettingChanges<bool>(key, [](bool) { packSettingChanged(false); });
}
$on_game(TexturesLoaded) {
    // Match the active SD/HD/UHD assets. Keep them resident across scene changes.
    auto cache = CCTextureCache::get();
    (void)EmojiRegistry::vanillaEmojis();
    if (auto font = BitmapFont::load(kPlain)) atlases[0] = cache->addImage(font->getAtlasName().c_str(), false);
    if (auto font = BitmapFont::load(kGold)) atlases[1] = cache->addImage(font->getAtlasName().c_str(), false);
    if (auto font = FNTConfigLoadFile(kEditorFont)) atlases[2] = cache->addImage(font->m_sAtlasName.c_str(), false);
    FNTConfigLoadFile(kGold);
    FNTConfigLoadFile(kPlain);
    bindInterfaceAtlases();
    bindEditorControls();
    texturesReady = true;
    if (std::exchange(reopenOptions, false)) {
        auto scene = CCDirector::get()->getRunningScene();
        // MenuLayer attaches the dropdown and assigns touch priority. Calling
        // showLayer on a detached OptionsLayer would just animate it off-scene.
        if (auto menu = scene ? scene->getChildByType<MenuLayer>(0) : nullptr) menu->onOptions(nullptr);
    }
}
$on_game(TexturesUnloaded) {
    texturesReady = false;
    atlases = {};
}
$on_game(Exiting) {
    texturesReady = false;
    atlases = {};
}
class $modify(RULevelInfo, LevelInfoLayer) {
    void positionTimedLabel() {
        auto marker = as<CCLabelBMFont>(getChildByID("daily-label"));
        if (!marker || !m_level || !setting("enabled")) return;
        auto back = getChildByIDRecursive("back-button");
        auto title = as<CCLabelBMFont>(getChildByID("title-label"));
        if (!back || !title) return;
        auto arrow = rectIn(back, this);
        if (auto garage = getChildByIDRecursive("garage-button"); garage && garage->isVisible()) {
            float space = rectIn(garage, this).getMinX() - title->getPositionX() -
                (setting("level-titles") ? 30.f : 4.f);
            if (space > 0 && title->getScaledContentWidth() > 2.f * space)
                title->limitLabelWidth(2.f * space, title->getScaleX(), 0.f);
        }
        auto id = m_level->m_dailyID.value();
        auto name = id > 200000 ? "Событие" : id > 100000 ? "Неделя" : "День";
        float left = arrow.getMaxX() + 7.f;
        // Leave the info icon on the left of the title unobstructed.
        float room = rectIn(title, this).getMinX() - 28.f - left;
        marker->setAnchorPoint({0.f, .5f});
        if (room >= 48.f) marker->setPosition({left, arrow.getMidY()});
        else {
            marker->setPosition({arrow.getMinX(), arrow.getMinY() - 12.f});
            room = 74.f;
        }
        setCaption(marker, name, room, .55f);
    }
    static void onModify(auto& self) {
        (void)self.setHookPriority("LevelInfoLayer::init", Priority::Early);
    }
    void updateLabelValues() {
        LevelInfoLayer::updateLabelValues();
        levelLength(m_lengthLabel, m_level, 65.f);
        positionTimedLabel();
    }
    void setupLevelInfo() {
        LevelInfoLayer::setupLevelInfo();
        if (m_level) {
            levelLength(m_lengthLabel, m_level, 65.f);
            byline(this, m_level->m_creatorName, 235.f);
        }
    }
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;
        positionTimedLabel();
        byline(this, level->m_creatorName, 235.f);
        levelLength(m_lengthLabel, level, 65.f);
        if (level && level->m_levelType == GJLevelType::Main && officialTitlesEnabled()) {
            auto text = localTitle(level->m_levelName);
            if (!text.empty()) setCaption(as<CCLabelBMFont>(getChildByID("title-label")), text.c_str(), 280.f, .85f);
        }
        artistByline(m_songWidget);
        localizeMoreDifficulty(this);
        if (level && level->m_levelType != GJLevelType::Main && level->m_levelType != GJLevelType::Editor) {
            auto title = getChildByID("title-label");
            if (!title) title = getChildByType<CCLabelBMFont>(0);
            levelTitleButton(this, level, title, nullptr);
        }
        songTitleButton(m_songWidget);
        return true;
    }
};
class $modify(RULevelCell, LevelCell) {
    static void onModify(auto& self) {
        (void)self.setHookPriority("LevelCell::loadFromLevel", Priority::Early);
    }
    void loadFromLevel(GJGameLevel* level) {
        if (auto old = m_mainLayer->getChildByID(kRow)) old->removeFromParentAndCleanup(true);
        LevelCell::loadFromLevel(level);
        if (!level || !setting("enabled")) return;
        if (level->m_levelType != GJLevelType::Editor) {
            auto title = m_compactView ? m_mainLayer->getChildByID("level-name") : nullptr;
            byline(m_mainMenu, level->m_creatorName, m_compactView ? 105.f : 155.f, title, m_button);
            auto length = as<CCLabelBMFont>(m_mainLayer->getChildByID("length-label"));
            float room = 39.f;
            if (length && m_compactView) {
                // GD places the arrow using the English length, so every
                // row (even Tiny vs Long) has a different remaining width.
                if (auto icon = m_mainLayer->getChildByID("downloads-icon")) {
                    auto start = rectIn(length, m_mainLayer).getMinX();
                    float gap = rectIn(icon, m_mainLayer).getMinX() - start - 3.f;
                    if (gap > 0) room = std::min(room, gap);
                }
            }
            levelLength(length, level, room);
            localizeMoreDifficulty(m_mainLayer);
            if (!m_compactView) {
                auto name = m_mainLayer->getChildByID("level-name");
                if (!name) name = m_mainLayer->getChildByType<CCLabelBMFont>(0);
                levelTitleButton(m_mainLayer, level, name, m_button);
            }
        } else {
            levelLength(as<CCLabelBMFont>(m_mainLayer->getChildByID("length-label")), level, 42.f);
            auto view = getChildByIDRecursive("view-button");
            auto info = as<CCLabelBMFont>(m_mainLayer->getChildByID("info-label"));
            if (info) {
                float room = 73.f;
                if (auto button = view ? view : m_button) {
                    float gap = rectIn(button, m_mainLayer).getMinX() - rectIn(info, m_mainLayer).getMinX() - 3.f;
                    if (gap > 0) room = std::min(room, gap);
                }
                translateLabel(info, room, .36f);
            }
            patchLabels(view);
        }
        if (m_button) patchLabels(m_button);
    }
};
class $modify(RUListCell, LevelListCell) {
    void loadFromList(GJLevelList* list) {
        LevelListCell::loadFromList(list);
        auto title = m_mainLayer->getChildByID("list-name-label");
        if (!title) title = m_mainLayer->getChildByType<CCLabelBMFont>(0);
        listTitleButton(m_mainLayer, list, title, getChildByIDRecursive("info-button"));
        if (!list || !setting("enabled")) return;
        byline(m_mainLayer, list->m_creatorName, 155.f);
        localizeMoreDifficulty(m_mainLayer);
        patchLabels(getChildByIDRecursive("view-button"));
    }
};
class $modify(RUList, LevelListLayer) {
    bool init(GJLevelList* list) {
        if (!LevelListLayer::init(list)) return false;
        auto title = getChildByID("title-label");
        byline(this, list->m_creatorName, 200.f, title);
        listTitleButton(this, list, title, m_buttonMenu->getChildByID("creator-name"));
        return true;
    }
};
class $modify(RUBrowser, LevelBrowserLayer) {
    void setupLevelBrowser(CCArray* items) {
        LevelBrowserLayer::setupLevelBrowser(items);
        patchLabels(m_list);
    }
    void updatePageLabel() {
        LevelBrowserLayer::updatePageLabel();
        pageRange(m_countText, m_pageStartIdx, m_pageEndIdx, m_itemCount);
    }
    void setupPageInfo(std::string info, char const* key) {
        LevelBrowserLayer::setupPageInfo(std::move(info), key);
        pageRange(m_countText, m_pageStartIdx, m_pageEndIdx, m_itemCount);
    }
};
class $modify(RUTextNotice, TextAlertPopup) {
    bool init(std::string text, float delay, float scale, int opacity, std::string font) {
        // The popup sizes its background from the label during init.
        if (setting("enabled") && (!LevelEditorLayer::get() || setting("editor")) &&
            (font.empty() || font == "bigFont.fnt" || font == "goldFont.fnt") && uiText(text)) {
            if (auto translated = lookup(text); !translated.empty() && !translated.contains('<')) {
                text = std::move(translated);
                font = font == "goldFont.fnt" ? kGold : kEditorFont;
            }
        }
        return TextAlertPopup::init(std::move(text), delay, scale, opacity, std::move(font));
    }
};
class $modify(RUInfo, InfoLayer) {
    void show() {
        InfoLayer::show();
        auto creator = m_mainLayer->getChildByIDRecursive("creator-button");
        if (!creator) creator = m_mainLayer;
        if (m_level) byline(creator, m_level->m_creatorName, 185.f);
        else if (m_levelList) byline(creator, m_levelList->m_creatorName, 185.f);
        patchLabels(this);
    }
    void setupPageInfo(std::string info, char const* key) {
        InfoLayer::setupPageInfo(std::move(info), key);
        pageRange(m_pageLabel, m_pageStartIdx, m_pageEndIdx, m_itemCount);
    }
};
class $modify(RUGuidelines, CreateGuidelinesLayer) {
    void recordingDidStop() {
        CreateGuidelinesLayer::recordingDidStop();
        if (setting("enabled") && setting("editor")) translateLabel(m_infoLabel, 310.f, .55f);
    }
    void FLAlert_Clicked(FLAlertLayer* alert, bool confirmed) {
        CreateGuidelinesLayer::FLAlert_Clicked(alert, confirmed);
        if (confirmed && setting("enabled") && setting("editor")) translateLabel(m_infoLabel, 310.f, .55f);
    }
};

class $modify(RUSavedSongs, GJSongBrowser) {
    void loadPage(int page) {
        GJSongBrowser::loadPage(page);
        if (setting("enabled") && (!LevelEditorLayer::get() || setting("editor")))
            translateLabel(m_countText, 100.f, .6f);
    }
};
class $modify(RUSavedSong, CustomSongCell) {
    void loadFromObject(SongInfoObject* song) {
        CustomSongCell::loadFromObject(song);
        if (!setting("enabled") || (LevelEditorLayer::get() && !setting("editor"))) return;
        if (auto widget = m_mainLayer->getChildByType<CustomSongWidget>(0)) {
            nameButton(widget->m_moreBtn, "Ещё", 50.f, .60f);
            songDetails(widget->m_songIDLabel);
            fitSongDetails(widget);
        }
    }
};
class $modify(RUSongWidget, CustomSongWidget) {
    void localizeDetails() {
        if (!setting("enabled") || (LevelEditorLayer::get() && !setting("editor"))) return;
        // This is a placeholder only while there is no song object. A real
        // track with the same name must keep the artist's original spelling.
        if (!m_songInfoObject && m_songLabel && std::string_view(m_songLabel->getString()) == "No song loaded")
            translateLabel(m_songLabel, 228.f, .75f);
        songDetails(m_songIDLabel);
        positionSongButton(this);
        fitSongDetails(this);
    }
    void showError(bool fast) {
        // GD uses this label for both success and failure. Localize before
        // it sizes the background and starts the original fade animation.
        if (setting("enabled") && (!LevelEditorLayer::get() || setting("editor"))) {
            float room = m_isMusicLibrary ? 140.f : 230.f;
            if (auto item = m_buttonMenu->getChildByID(kSongButton); item && item->isVisible()) {
                room = rectIn(item, this).getMinX() - rectIn(m_errorLabel, this).getMinX() - 4.f;
            }
            translateLabel(m_errorLabel, room, m_isMusicLibrary ? .35f : .4f);
        }
        CustomSongWidget::showError(fast);
    }
    void updateMultiAssetInfo(bool update) {
        CustomSongWidget::updateMultiAssetInfo(update);
        localizeDetails();
    }
    void updateSongInfo() {
        CustomSongWidget::updateSongInfo();
        artistByline(this);
        localizeDetails();
    }
};
class $modify(RUSearch, LevelSearchLayer) {
    void localizeSearchHint() {
        if (!m_searchInput || !m_searchInput->getString().empty() || !setting("enabled")) return;
        auto label = m_searchInput->m_textLabel;
        if (!label) return;
        float width = m_searchInput->m_maxLabelWidth - 5.f;
        if (m_type == 1) setCaption(label, "Название списка или ID", width, .42f);
        else translateLabel(label, width, .42f);
        label->limitLabelWidth(width, .42f, 0.f);
    }
    void updateSearchLabel(char const* text) {
        LevelSearchLayer::updateSearchLabel(text);
        // GD rewrites the BMFont directly when the search field is cleared.
        localizeSearchHint();
    }
    bool init(int type) {
        if (!LevelSearchLayer::init(type)) return false;
        if (!setting("enabled")) return true;
        localizeSearchHint();
        // The atlas already contains the Russian captions. Let the game tint
        // the complete button, including its text, on selection and reset.
        constexpr std::pair<char const*, char const*> filters[] = {
            {"tiny-filter-button", "Мини"}, {"short-filter-button", "Короткий"},
            {"medium-filter-button", "Медиум"}, {"long-filter-button", "Долгий"},
            {"xl-filter-button", "XL"}, {"plat-filter-button", "Платф."}
        };
        for (auto [key, text] : filters) {
            if (auto item = getChildByIDRecursive(key)) {
                if (auto label = item->getChildByType<CCLabelBMFont>(0)) {
                    label->setFntFile(kEditorFont);
                    label->setString(text);
                    label->limitLabelWidth(std::max(item->getContentWidth() - 1.f, 26.f), .35f, 0.f);
                }
            }
        }
        return true;
    }
};

class $modify(RUNumberPopup, SetIDPopup) {
    void show() {
        SetIDPopup::show();
        if (!setting("enabled") || (LevelEditorLayer::get() && !setting("editor"))) return;
        auto heading = as<CCLabelBMFont>(getChildByIDRecursive("title-label"));
        translateLabel(heading, 142.f, .7f);
        auto button = as<CCMenuItemSpriteExtra>(getChildByIDRecursive("enter-button"));
        if (!button) return;
        auto sprite = as<ButtonSprite>(button->getNormalImage());
        if (!sprite || !sprite->m_label || !sprite->m_label->getString()) return;
        std::string_view caption = sprite->m_label->getString();
        if (caption == "Go" || caption == "OK") nameButton(button, "ОК", 48.f, .8f);
        else patchLabels(button);
    }
};

class $modify(RUVideoQuality, VideoOptionsLayer) {
    void updateTextureQuality(int quality) {
        VideoOptionsLayer::updateTextureQuality(quality);
        if (!m_qualityLabel || !setting("enabled")) return;
        auto raw = m_qualityLabel->getString();
        if (!raw) return;
        auto name = normalized(raw);
        if (name == "medium" || name == "Медиум" || name == "Средний")
            setCaption(m_qualityLabel, "Среднее", 138.f, .75f);
        else if (auto translated = translatedCaption(name))
            setCaption(m_qualityLabel, translated->c_str(), 138.f, .75f);
    }
};
class $modify(RUScaleControl, GJScaleControl) {
    bool init() {
        if (!GJScaleControl::init()) return false;
        if (setting("enabled") && setting("editor")) {
            setCaption(m_scaleLabel, "Масштаб:", 65.f, .55f);
            setCaption(m_scaleXLabel, "Масштаб X:", 73.f, .55f);
            setCaption(m_scaleYLabel, "Масштаб Y:", 73.f, .55f);
        }
        return true;
    }
};
class $modify(RUEditorUI, EditorUI) {
    // Compatibility mode is scoped to the current editor. Never walk the
    // level's object tree or process another scene's controls.
    void scanControls(float) {
        auto layer = LevelEditorLayer::get();
        auto scene = CCDirector::get()->getRunningScene();
        if (!layer || layer->m_editorUI != this || !scene || layer->getParent() != scene) return;
        patchLabels(this);
        for (auto node : scene->getChildrenExt()) {
            if (!node->isVisible() || node == layer) continue;
            if (as<EditorPauseLayer>(node) || as<FLAlertLayer>(node))
                patchLabels(node, as<GameSettingsLayer>(node) || as<KeybindingsLayer>(node));
        }
    }
    void updateScan() {
        auto tick = schedule_selector(RUEditorUI::scanControls);
        if (setting("enabled") && setting("editor") && !setting("fast-editor")) schedule(tick, .25f);
        else unschedule(tick);
    }
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;
        patchLabels(this);
        updateScan();
        addEventListener(SettingChangedEventV3(), [this](
            std::string_view mod, std::string_view key, std::shared_ptr<SettingV3>) {
            if (mod == kBaseId && (key == "enabled" || key == "editor" || key == "fast-editor")) updateScan();
        });
        return true;
    }
};
class $modify(RUColorPage, GJColorSetupLayer) {
    void updateSpriteColor(ColorChannelSprite* sprite, CCLabelBMFont* label, int id) {
        GJColorSetupLayer::updateSpriteColor(sprite, label, id);
        // GD reuses the same 24 labels when paging and after a color edit.
        if (setting("enabled") && setting("editor")) translateLabel(label, 43.f, .33f);
    }
};
class $modify(RULevelSettings, LevelSettingsLayer) {
    void onGameplayMode(CCObject* sender) {
        LevelSettingsLayer::onGameplayMode(sender);
        if (setting("enabled") && setting("editor")) nameModes(this);
    }
};
class $modify(RUSongTabs, SongSelectNode) {
    void onSongMode(int mode) {
        SongSelectNode::onSongMode(mode);
        if (setting("enabled") && (!LevelEditorLayer::get() || setting("editor"))) nameSongTabs(this);
    }
};
namespace {
void applyInputHint(CCTextInputNode* input, std::string hint) {
    input->m_caption = std::move(hint);
    if (input->m_textField) input->m_textField->setPlaceHolder(input->m_caption.c_str());
    if (input->m_textArea) input->m_textArea->m_fontFile = kPlain;
    if (input->m_textLabel) input->m_textLabel->setFntFile(localizedFont(input->m_textLabel));
    if (input->getString().empty()) input->updateLabel("");
}
}

class $modify(RUCommentForm, ShareCommentLayer) {
    bool init(std::string title, int limit, CommentType type, int id, std::string desc) {
        if (!ShareCommentLayer::init(std::move(title), limit, type, id, std::move(desc))) return false;
        // The form adds its multiline renderer only after CCTextInputNode::init.
        // Leave the draft, input filters and character limit entirely to GD.
        if (m_commentInput && setting("enabled") && (!LevelEditorLayer::get() || setting("editor"))) {
            if (auto hint = lookup(m_placeholderText); !hint.empty()) {
                m_placeholderText = hint;
                applyInputHint(m_commentInput, std::move(hint));
            }
        }
        return true;
    }
};

class $modify(RUListStatus, PagedListPopup) {
    void show() {
        PagedListPopup::show();
        // FriendsProfilePage creates its own title, not m_titleLabel.
        if (setting("enabled") && as<FriendsProfilePage>(this))
            translateLabel(as<CCLabelBMFont>(getChildByIDRecursive("title-label")), m_popupWidth - 80.f, .75f);
    }
    void showStatus(char const* status) {
        PagedListPopup::showStatus(status);
        if (setting("enabled") && m_statusLabel)
            translateLabel(m_statusLabel, 260.f, m_statusLabel->getScale());
    }
};

class $modify(RUFriends, FriendsProfilePage) {
    void updateCountLabel() {
        FriendsProfilePage::updateCountLabel();
        if (setting("enabled")) translateLabel(m_totalFriends, 205.f, .55f);
    }
    void getUserListFinished(CCArray* scores, UserListType type) {
        FriendsProfilePage::getUserListFinished(scores, type);
        if (!setting("enabled")) return;
        // A successful request can rebuild the heading and inline the count
        // update. Do not translate player names or any of the mounted rows.
        translateLabel(as<CCLabelBMFont>(getChildByIDRecursive("title-label")), m_popupWidth - 80.f, .75f);
        translateLabel(m_totalFriends, 205.f, .55f);
    }
};

class $modify(RUFriendRequests, FRequestProfilePage) {
    void loadFRequestsFailed(char const* key, GJErrorCode error) {
        FRequestProfilePage::loadFRequestsFailed(key, error);
        if (setting("enabled") && m_wrongLabel)
            translateLabel(m_wrongLabel, 260.f, m_wrongLabel->getScale());
    }
};

class $modify(RUThreadCell, GJThreadCell) {
    void loadFromThread(GJMessageThread* thread) {
        GJThreadCell::loadFromThread(thread);
        if (!setting("enabled")) return;
        auto date = as<CCLabelBMFont>(getChildByIDRecursive("date-label"));
        if (date) translateLabel(date, date->getScaledContentWidth(), date->getScale());
        if (thread->m_isDM) return;
        auto count = thread->m_memberCount;
        auto members = findFirstChildRecursive<CCLabelBMFont>(this, [](auto label) {
            if (!label->getID().empty() || !std::string_view(label->getFntFile()).contains("goldFont")) return false;
            std::string_view text = label->getString();
            return text.ends_with(" members") || text.ends_with(" member");
        });
        if (members) {
            auto text = fmt::format("{} {}", count, phrases::quantity(count, "участник", "участника", "участников"));
            setCaption(members, text.c_str(), members->getScaledContentWidth(), members->getScale());
        }
    }
};

class $modify(RUThreads, MessageThreadsPage) {
    void localizeStatus() {
        auto text = areaTranslation(m_statusText);
        if (text.empty()) return;
        // The text area centres each line before applying its internal scale.
        // Scale the container instead, keeping all lines on the panel axis.
        m_statusText->setScale(.48f);
        setArea(m_statusText, text, 680.f, 1.f, 39.f);
    }
    void applyThreadList(CCArray* threads, int total, int start, int count, bool background) {
        MessageThreadsPage::applyThreadList(threads, total, start, count, background);
        if (!setting("enabled")) return;
        // The empty state is assigned after the request, including cached pages.
        // Never translate the thread names, participants or message previews.
        if (m_statusText->isVisible()) localizeStatus();
        else translateLabel(m_pageLabel, 105.f, .45f);
    }
    void threadListFailed() {
        MessageThreadsPage::threadListFailed();
        if (setting("enabled")) localizeStatus();
    }
};
class $modify(RUComposer, NewThreadPopup) {
    bool init(int id, std::string const& name, std::string const& message) {
        if (!NewThreadPopup::init(id, name, message)) return false;
        if (setting("enabled") && m_messageInput && m_messageInput->m_caption == "Message")
            applyInputHint(m_messageInput, "Сообщение");
        return true;
    }
    void onToggleMode(CCObject* sender) {
        NewThreadPopup::onToggleMode(sender);
        if (setting("enabled")) patchLabels(this);
    }
};

class $modify(RUInputHint, CCTextInputNode) {
    bool init(float width, float height, char const* placeholder, char const* font, int size, char const* labelFont) {
        if (!CCTextInputNode::init(width, height, placeholder, font, size, labelFont)) return false;
        // Never translate the value a player typed, even if it matches a key.
        static constexpr std::string_view hints[] = {
            "Username", "Password", "Confirm Password", "Email", "Verify Email", "Player",
            "Enter a level, user or id", "Enter a list or id", "Enter a list name or id", "Enter song ID", "Search", "Search...", "Search Music...", "Search SFX...",
            "Search name or title", "Group name", "Level Name", "Description [Optional]", "Folder Name", "Num",
            "Seconds", "Name"
        };
        if (std::ranges::find(hints, m_caption) == std::end(hints) ||
            !setting("enabled") || (LevelEditorLayer::get() && !setting("editor"))) return true;
        auto hint = m_caption == "Enter a list or id" || m_caption == "Enter a list name or id" ? "Название списка или ID" :
            m_caption == "Name" ? "Имя" :
            m_caption == "Level Name" ? "Название уровня" :
            m_caption == "Description [Optional]" ? "Описание (необязательно)" : lookup(m_caption);
        if (!hint.empty()) applyInputHint(this, std::move(hint));
        return true;
    }
};
class $modify(RURewards, RewardsPage) {
    void localizeTimers() {
        if (!setting("enabled")) return;
        for (auto label : {m_leftLabel, m_rightLabel}) {
            if (!label || !label->getString()) continue;
            std::string_view text = label->getString();
            if (!uiText(text)) continue;
            if (auto value = lookup(text); !value.empty()) setCaption(label, value.c_str(), 127.f, .63f);
        }
    }
    void rewardsStatusFinished(int type) {
        RewardsPage::rewardsStatusFinished(type);
        localizeTimers();
    }
    void updateTimers(float dt) {
        RewardsPage::updateTimers(dt);
        localizeTimers();
    }
};
class $modify(RULiveColor, ColorSelectLiveOverlay) {
    void updateColorLabel() {
        ColorSelectLiveOverlay::updateColorLabel();
        if (!setting("enabled") || !setting("editor")) return;
        auto name = std::string_view(m_colorLabel->getString());
        if (auto text = channelName(name)) setCaption(m_colorLabel, text, 92.f, .62f);
        else m_colorLabel->limitLabelWidth(92.f, .62f, 0.f);
    }
};

class $modify(RUColorSliders, ConfigureHSVWidget) {
    bool init(ccHSVValue hsv, bool noBackground, bool addInputs) {
        if (!ConfigureHSVWidget::init(hsv, noBackground, addInputs)) return false;
        if (!setting("enabled") || !setting("editor")) return true;
        // The live overlay can replace this widget after the surrounding popup
        // has been translated. Bind its labels here, never the editable numbers.
        int tag = 0;
        for (auto label : {m_hueLabel, m_saturationLabel, m_brightnessLabel}) {
            ++tag;
            auto source = std::string_view(label->getString());
            auto text = editorMetric(source);
            if (text.empty()) text = lookup(source);
            if (text.empty()) continue;
            label->setUserObject(kLiveMetric, CCBool::create(true));
            setCaption(label, text.c_str(), addInputs ? 112.f : 160.f, std::min(.4f, label->getScale()));
            if (addInputs) {
                // GD centres a 36-point box on each input. Keep six points clear.
                auto field = as<CCTextInputNode>(m_inputs->objectForKey(tag));
                float right = field->getPositionX() - 24.f;
                label->setPositionX(std::min(label->getPositionX(), right - label->getScaledContentWidth() / 2));
            }
        }
        return true;
    }
};

class $modify(RUTimePanel, TimeSpeedControl) {
    bool init(GJBaseGameLayer* layer) {
        if (!TimeSpeedControl::init(layer)) return false;
        if (!setting("enabled") || (LevelEditorLayer::get() && !setting("editor"))) return true;
        // The default thirds of GJ_square01 (80x80) overlap on the 36-wide panel.
        if (auto frame = getChildByType<cocos2d::extension::CCScale9Sprite>(0)) {
            auto size = frame->getContentSize();
            frame->setCapInsets({11.f, 11.f, 58.f, 58.f});
            frame->setContentSize(size);
        }
        translateLabel(getChildByType<CCLabelBMFont>(0), 25.f, .38f);
        return true;
    }
};
class $modify(RUEditorPause, EditorPauseLayer) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorPauseLayer::init(layer)) return false;
        patchLabels(this);
        return true;
    }
};
class $modify(RULanguageOption, OptionsLayer) {
    void customSetup() {
        OptionsLayer::customSetup();
        setupVeurDoor(this);
        if (!m_musicSlider || !m_optionsMenu || m_optionsMenu->getChildByID(kLanguageButton)) return;
        auto icon = ruIcon(32.f, setting("enabled"));
        if (!icon) return;
        auto button = CCMenuItemSpriteExtra::create(icon, this, menu_selector(RULanguageOption::onLanguage));
        button->setID(kLanguageButton);
        // Keep the same margin as the menu music toggle on the other side.
        auto center = m_musicSlider->getParent()->convertToWorldSpace(m_musicSlider->getPosition());
        button->setPosition(m_optionsMenu->convertToNodeSpace(center) - CCPoint{140.f, 0.f});
        m_optionsMenu->addChild(button);
    }
    void onLanguage(CCObject*) {
        if (!texturesReady || reloadQueued || PlayLayer::get() || LevelEditorLayer::get()) return;
        reopenOptions = true;
        auto mod = Mod::get();
        mod->setSettingValue<bool>("enabled", !setting("enabled"));
        if (mod->saveData().isErr()) log::warn("RuEditor: could not save the selected language");
    }
};
class $modify(RUDropDown, GJDropDownLayer) {
    bool init(char const* title, float height, bool noBack) {
        if (!GJDropDownLayer::init(title, height, noBack)) return false;
        patchLabels(this);
        return true;
    }
};
class $modify(RUAccount, AccountLayer) {
    void updatePage(bool changed) {
        AccountLayer::updatePage(changed);
        patchLabels(this);
        if (setting("enabled") && !m_isLoggedIn) nativeArea(m_textArea);
    }
};
class $modify(RUAccountHelp, AccountHelpLayer) {
    void updatePage() {
        AccountHelpLayer::updatePage();
        patchLabels(this);
        if (setting("enabled") && !GJAccountManager::sharedState()->m_accountID) nativeArea(m_textArea);
    }
};
class $modify(RUTutorial, TutorialLayer) {
    void loadPage(int page) {
        TutorialLayer::loadPage(page);
        if (!setting("enabled")) return;
        visitTree(this, [](CCNode* node) {
            if (auto area = as<TextArea>(node)) nativeArea(area);
        });
        patchLabels(m_nextButton);
        patchLabels(m_exitButton);
    }
};
class $modify(RUColorTabs, CharacterColorPage) {
    void updateColorMode(int mode) {
        CharacterColorPage::updateColorMode(mode);
        patchLabels(this);
    }
};
class $modify(RUEditorSounds, EditorSoundsLayer) {
    void buildContentForTab(int tab) {
        EditorSoundsLayer::buildContentForTab(tab);
        if (setting("enabled") && setting("editor")) soundRows(this);
    }
};
class $modify(RUActionSounds, EditorSFXActionConfigLayer) {
    void rebuildContent() {
        EditorSFXActionConfigLayer::rebuildContent();
        if (setting("enabled") && setting("editor")) emptySoundAction(this);
    }
};
class $modify(RUSoundPacks, EditorSoundBrowserLayer) {
    void layoutCells(CCArray* configs, char const* text) {
        EditorSoundBrowserLayer::layoutCells(configs, text);
        if (setting("enabled") && setting("editor")) {
            translateLabel(m_pageLabel, 160.f, .43f);
            if (!configs || !configs->count()) patchLabels(this);
        }
    }
};
class $modify(RUKeybindings, KeybindingsLayer) {
    void showTab(int tab) {
        KeybindingsLayer::showTab(tab);
        patchLabels(this, true);
    }
    void rebuildContent() {
        KeybindingsLayer::rebuildContent();
        patchLabels(this, true);
    }
};

class $modify(RUStatRow, StatsCell) {
    void loadFromObject(StatsObject* object) {
        StatsCell::loadFromObject(object);
        if (!setting("enabled")) return;
        visitTree(this, [](CCNode* child) {
            translateLabel(as<CCLabelBMFont>(child), 225.f, .70f);
        });
    }
};
class $modify(RUAchievement, AchievementCell) {
    void loadFromDict(CCDictionary* dict) {
        auto key = dict && setting("enabled") ? as<CCString>(dict->objectForKey("identifier")) : nullptr;
        auto award = key ? awards().find(key->getCString()) : nullptr;
        if (!award) return AchievementCell::loadFromDict(dict);
        bool done = AchievementManager::sharedState()->isAchievementEarned(key->getCString());
        AchievementCell::loadFromDict(dict);
        auto title = as<CCString>(dict->objectForKey("title"));
        CCLabelBMFont* heading = nullptr;
        TextArea* body = nullptr;
        visitTree(this, [&](CCNode* child) {
            if (auto area = as<TextArea>(child)) body = area;
            auto label = as<CCLabelBMFont>(child);
            if (title && label && label->getString() && std::string_view(label->getString()) == title->getCString())
                heading = label;
        });
        setCaption(heading, award->title.c_str(), 207.f, .70f);
        setArea(body, done ? award->earned : award->goal, 209.f, .42f, 15.f);
        // GD centres the English block before we fill it. If Russian added
        // a line, separate the two boxes without moving the group centre.
        auto lines = body && body->m_label ? body->m_label->m_lines : nullptr;
        if (!heading || !lines || lines->count() < 2) return;
        auto first = static_cast<CCLabelBMFont*>(lines->objectAtIndex(0));
        auto parent = body->getParent();
        if (heading->getParent() != parent) return;
        auto gap = rectIn(heading, parent).getMinY() - rectIn(first, parent).getMaxY();
        if (gap < 2.f) {
            float shift = (2.f - gap) * .5f;
            heading->setPositionY(heading->getPositionY() + shift);
            body->setPositionY(body->getPositionY() - shift);
        }
    }
};
class $modify(RUAchievements, AchievementsLayer) {
    void loadPage(int page) {
        AchievementsLayer::loadPage(page);
        if (setting("enabled")) translateLabel(m_pageLabel, 112.f, .52f);
    }
};
class $modify(RUUnlock, ItemInfoPopup) {
    bool init(int id, UnlockType type) {
        if (!setting("enabled")) return ItemInfoPopup::init(id, type);
        auto key = AchievementManager::sharedState()->achievementForUnlock(id, type);
        auto award = awards().find(key);
        if (!ItemInfoPopup::init(id, type)) return false;
        auto number = std::to_string(id);
        visitTree(this, [&](CCNode* child) {
            if (auto area = as<TextArea>(child); area && award) {
                setArea(area, award->goal, area->m_width, 1.f, 42.f);
                return;
            }
            auto label = as<CCLabelBMFont>(child);
            if (!label || !label->getString()) return;
            std::string_view text = label->getString();
            if (label->getID() == "achievement-label") {
                if (award) setCaption(label, award->title.c_str(), 225.f, .55f);
                else if (text == "Default" || text == "По умолчанию")
                    setCaption(label, "Стартовый предмет", 225.f, .55f);
                return;
            }
            auto space = text.rfind(' ');
            if (space == text.npos || text.substr(space+1) != number) return;
            auto item = text.substr(0, space);
            if (phrases::itemName(item).empty()) return;
            auto name = lookup(item);
            if (!name.empty()) setCaption(label, fmt::format("{} {}", name, id).c_str(), 245.f, .8f);
        });
        return true;
    }
};
class $modify(RUNotification, AchievementBar) {
    bool init(char const* title, char const* desc, char const* icon, bool quest) {
        if (!setting("enabled")) return AchievementBar::init(title, desc, icon, quest);
        auto ok = AchievementBar::init(title, desc, icon, quest);
        if (!ok || !title) return ok;
        nativeArea(m_achievementDescription, .42f);
        auto const& table = awards().byTitle;
        if (auto it = table.find(title); it != table.end())
            setCaption(m_titleLabel, it->second->title.c_str(), 196.f, .72f);
        else if (quest) translateLabel(m_titleLabel, 196.f, .72f);
        else return true;

        // The game centered this block before we replaced the English lines.
        auto group = m_titleLabel->getParent();
        auto parent = group->getParent();
        auto heading = rectIn(m_titleLabel, parent);
        float end = heading.getMaxX();
        auto lines = m_achievementDescription->m_label->m_lines;
        float bodyTop = heading.getMinY() - 4.f;
        for (auto line : CCArrayExt<CCLabelBMFont*>(lines)) {
            auto bounds = rectIn(line, parent);
            end = std::max(end, bounds.getMaxX());
            bodyTop = std::max(bodyTop, bounds.getMaxY());
        }
        // A two-line description grows upward as well as downward.
        float shift = (bodyTop + 4.f - heading.getMinY()) / 2;
        if (shift > 0) {
            m_titleLabel->setPositionY(m_titleLabel->getPositionY() + shift);
            m_achievementDescription->setPositionY(m_achievementDescription->getPositionY() - shift);
        }
        auto bg = rectIn(m_bg, parent);
        float start = bg.getMidX() - (end - heading.getMinX() - 52.f) / 2;
        group->setPositionX(group->getPositionX() + start - heading.getMinX());
        if (m_achievementSprite) m_achievementSprite->setPositionX(start - 33.f);
        return true;
    }
};

class $modify(RUOfficialPause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto play = PlayLayer::get();
        auto level = play ? play->m_level : nullptr;
        if (!level || level->m_levelType != GJLevelType::Main) return;
        // GD puts the level name first in the pause layer, before the mode labels.
        auto label = m_mainLayer->getChildByType<CCLabelBMFont>(0);
        if (!label || std::string_view(label->getString()) != level->m_levelName) return;
        auto translated = localTitle(level->m_levelName);
        if (translated.empty()) return;

        auto apply = [label, original = level->m_levelName, font = std::string(label->getFntFile()),
                      scale = label->getScale(), translated = std::move(translated)] {
            if (officialTitlesEnabled()) {
                auto width = std::min(400.f, CCDirector::get()->getWinSize().width - 100.f);
                setCaption(label, translated.c_str(), width, scale);
            } else if (std::string_view(label->getString()) == translated) {
                label->setString(original.c_str());
                label->setFntFile(font.c_str());
                label->setScale(scale);
            }
        };
        apply();
        // Keep the open pause in sync without changing GJGameLevel or polling.
        label->addEventListener(SettingChangedEventV3(), [apply = std::move(apply)](
            std::string_view mod, std::string_view key, std::shared_ptr<SettingV3>) {
            if (mod == kBaseId && (key == "official-titles" || key == "enabled")) apply();
        });
    }
};

class $modify(RUPlay, PlayLayer) {
    void showHint() {
        PlayLayer::showHint();
        if (!m_level || m_level->m_levelType != GJLevelType::Main || !setting("enabled")) return;
        // GD inserts the hint directly into PlayLayer after a failed attempt.
        // Never scan the object layer or translate a creator's own text.
        float room = std::min(500.f, CCDirector::get()->getWinSize().width - 28.f);
        for (auto node : getChildrenExt()) {
            auto label = as<CCLabelBMFont>(node);
            if (!label || !label->getString()) continue;
            std::string_view text = label->getString();
            if (text.starts_with("Click ") || text.starts_with("Tap ") || text.starts_with("Touch "))
                translateLabel(label, room, .6f);
        }
    }
    void localizeAttempt() {
        if (m_attemptLabel && setting("enabled")) translateLabel(m_attemptLabel, 304.f, 1.f);
    }
    bool init(GJGameLevel* level, bool noObjects) {
        if (!PlayLayer::init(level, noObjects)) return false;
        localizeAttempt();
        return true;
    }
    void updateAttempts() {
        PlayLayer::updateAttempts();
        localizeAttempt();
    }
};
class $modify(RUDeaths, DeathTrackerPopup) {
    void show() {
        DeathTrackerPopup::show();
        patchLabels(this);
    }
    void refreshView() {
        DeathTrackerPopup::refreshView();
        patchLabels(this);
    }
};
class $modify(RUQuest, ChallengeNode) {
    bool init(GJChallengeItem* item, ChallengesPage* page, bool fresh) {
        if (!ChallengeNode::init(item, page, fresh)) return false;
        if (!setting("enabled")) return true;
        visitTree(this, [](CCNode* child) {
            auto label = as<CCLabelBMFont>(child);
            if (!label || !label->getString()) return;
            std::string_view source = label->getString();
            if (source.starts_with("Collect ")) translateLabel(label, 198.f, .40f);
            else if (source == "New!") setCaption(label, "Новое!", 44.f, .48f);
            else translateLabel(label, 137.f, .5f);
        });
        return true;
    }
};
class $modify(RUQuests, ChallengesPage) {
    void updateTimers(float dt) {
        ChallengesPage::updateTimers(dt);
        if (setting("enabled")) translateLabel(m_countdownLabel, 285.f, .43f);
    }
    void challengeStatusFinished() {
        ChallengesPage::challengeStatusFinished();
        if (setting("enabled")) translateLabel(m_countdownLabel, 285.f, .43f);
    }
};
class $modify(RUDailyCard, DailyLevelNode) {
    bool init(GJGameLevel* level, DailyLevelPage* page, bool fresh) {
        if (!DailyLevelNode::init(level, page, fresh)) return false;
        // LevelCell owns the song, author and level name; don't rewrite them.
        patchLabels(this);
        return true;
    }
};
class $modify(RUDaily, DailyLevelPage) {
    bool init(GJTimedLevelType type) {
        if (!DailyLevelPage::init(type)) return false;
        if (setting("enabled") && m_timeLabel) {
            // Events choose a random footer only at creation. Native GD sets
            // its left edge from the English width, not from the translation.
            m_timeLabel->setAnchorPoint({.5f, .5f});
            m_timeLabel->setPositionX(CCDirector::get()->getWinSize().width * .5f);
            translateLabel(m_timeLabel, 300.f, type == GJTimedLevelType::Event ? .48f : .43f);
        }
        return true;
    }
    void updateTimers(float dt) {
        DailyLevelPage::updateTimers(dt);
        if (m_type == GJTimedLevelType::Event || !setting("enabled")) return;
        translateLabel(m_timeLabel, 290.f, .43f);
        if (m_dailyNode) translateLabel(m_dailyNode->m_timeLabel, 290.f, .43f);
    }
    void dailyStatusFinished(GJTimedLevelType type) {
        DailyLevelPage::dailyStatusFinished(type);
        patchLabels(this);
    }
};
class $modify(RUGauntlets, GauntletSelectLayer) {
    void setupGauntlets() {
        GauntletSelectLayer::setupGauntlets();
        patchLabels(this);
    }
};

namespace {
// Limit row translation to native controls. Do not look up arbitrary artists,
// level names, SFX filenames, or text typed into the search box.
void mediaRow(CCNode* cell, bool artist) {
    if (!setting("enabled")) return;
    visitTree(cell, [artist](CCNode* child) {
        auto label = as<CCLabelBMFont>(child);
        if (!label || !label->getString()) return;
        std::string_view text = label->getString();
        if (text == "View" && as<ButtonSprite>(label->getParent()))
            setCaption(label, "Открыть", 50.f, .56f);
        else if (!artist && text.starts_with("By "))
            setCaption(label, std::string("от ").append(text.substr(3)).c_str(), 184.f, .49f);
    });
}
bool localizeLibrary() {
    return setting("enabled") && (!LevelEditorLayer::get() || setting("editor"));
}
}
class $modify(RUArtists, TopArtistsLayer) {
    void setupPageInfo(std::string info, char const* key) {
        TopArtistsLayer::setupPageInfo(std::move(info), key);
        if (setting("enabled")) translateLabel(m_pageInfoLabel, 114.f, .5f);
    }
};
class $modify(RUArtistRow, ArtistCell) {
    void loadFromObject(SongInfoObject* object) {
        ArtistCell::loadFromObject(object);
        mediaRow(this, true);
    }
};
class $modify(RUSoundtrack, SongCell) {
    void loadFromObject(SongObject* song) {
        SongCell::loadFromObject(song);
        mediaRow(this, false);
    }
};
class $modify(RUPackRow, MapPackCell) {
    void loadFromMapPack(GJMapPack* pack) {
        MapPackCell::loadFromMapPack(pack);
        if (!pack || !setting("enabled")) return;
        nameButton(m_viewButton, "Открыть", 50.f, .56f);
        if (!setting("pack-titles")) return;
        auto const& names = mapPacks();
        auto it = names.find(normalized(pack->m_packName));
        if (it == names.end()) return;
        visitTree(this, [&](CCNode* child) {
            auto label = as<CCLabelBMFont>(child);
            if (label && label->getString() && std::string_view(label->getString()) == pack->m_packName)
                setCaption(label, it->second.c_str(), 205.f, 1.12f);
        });
    }
};
class $modify(RUSoundFolder, CustomSFXCell) {
    void loadFromObject(SFXInfoObject* sound) {
        CustomSFXCell::loadFromObject(sound);
        if (!sound || !sound->m_folder || !localizeLibrary()) return;
        visitTree(this, [sound](CCNode* child) {
            auto label = as<CCLabelBMFont>(child);
            if (!label || !label->getString()) return;
            std::string_view source = label->getString();
            if (source == sound->m_name) folderLabel(label, 190.f, .5f);
            else if (source.starts_with("Files: ")) translateLabel(label, 130.f, .48f);
        });
    }
};
class $modify(RUSoundLibrary, SFXBrowser) {
    void updatePageLabel() {
        SFXBrowser::updatePageLabel();
        if (localizeLibrary()) translateLabel(m_pageLabel, 120.f, .4f);
    }
    void setupList(SFXSearchResult* result) {
        SFXBrowser::setupList(result);
        if (!localizeLibrary()) return;
        translateLabel(m_pageLabel, 120.f, .4f);
        translateLabel(m_infoLabel, 164.f, .34f);
        folderLabel(m_pathLabel, 200.f, .50f);
        folderLabel(m_nameLabel, 200.f, .50f);
    }
};
class $modify(RUMusicLibrary, MusicBrowser) {
    void setupList(MusicSearchResult* result) {
        MusicBrowser::setupList(result);
        if (!localizeLibrary()) return;
        translateLabel(m_pageLabel, 120.f, .4f);
        translateLabel(m_infoLabel, 164.f, .34f);
    }
};
class $modify(RUNews, NewsPopup) {
    void rebuildPage(int page) {
        auto previous = std::exchange(renderingNews, setting("enabled"));
        NewsPopup::rebuildPage(page);
        renderingNews = previous;
        if (!setting("enabled")) return;
        translateLabel(m_pageLabel, 90.f, .48f);
        visitTree(m_scrollLayer, [](CCNode* child) {
            auto label = as<CCLabelBMFont>(child);
            if (!label || !label->getString()) return;
            std::string_view text = label->getString();
            if (!text.contains(", ")) {
                translateLabel(label, 280.f, .65f);
                return;
            }
            static constexpr std::string_view months[] = {"January","February","March","April","May","June",
                "July","August","September","October","November","December"};
            static constexpr char const* russian[] = {"января","февраля","марта","апреля","мая","июня",
                "июля","августа","сентября","октября","ноября","декабря"};
            auto space = text.find(' '), comma = text.find(", ");
            if (comma == text.npos || space >= comma || text.size() != comma+6) return;
            auto month = std::ranges::find(months, text.substr(0, space));
            if (month == std::end(months)) return;
            auto when = fmt::format("{} {} {}", text.substr(space+1, comma-space-1),
                russian[month-months], text.substr(comma+2));
            setCaption(label, when.c_str(), 180.f, .42f);
        });
    }
};

class $modify(RUSettings, GameSettingsLayer) {
    void showTab(int tab) {
        GameSettingsLayer::showTab(tab);
        patchLabels(this, true);
    }
};
class $modify(RUOfficialPage, LevelPage) {
    void updateDynamicPage(GJGameLevel* level) {
        LevelPage::updateDynamicPage(level);
        officialPage(this);
    }
};
class $modify(RUSelect, LevelSelectLayer) {
    void updatePageWithObject(CCObject* page, CCObject* object) {
        LevelSelectLayer::updatePageWithObject(page, object);
        patchLabels(as<CCNode>(page));
    }
};

namespace {
WeakRef<CCLabelBMFont> vaultMessage;
CCLabelBMFont* vaultTarget = nullptr;
TextArea* wraithMessage = nullptr;
}

// Some secret-room responses are assigned inline on Windows. Observe only
// the room's own message label, never a password field or a level object.
class $modify(RUWorld, CCLayer) {
    void onEnter() {
        CCLayer::onEnter();
        if (!as<CCScene>(getParent()) || as<FLAlertLayer>(this) ||
            as<GJBaseGameLayer>(this) || as<DialogLayer>(this)) return;
        if (reloadOnMenu && as<MenuLayer>(this)) queueLanguageReload();
        if (auto room = as<SecretLayer>(this)) vaultTarget = room->m_messageLabel;
        else if (auto room = as<SecretLayer2>(this)) vaultTarget = room->m_messageLabel;
        else if (auto room = as<SecretLayer4>(this)) vaultTarget = room->m_messageLabel;
        else if (auto room = as<SecretLayer5>(this)) {
            vaultTarget = room->m_messageLabel;
            wraithMessage = room->m_messageArea;
        }
        if (vaultTarget) vaultMessage = WeakRef<CCLabelBMFont>(vaultTarget);
        patchLabels(this);
        if (auto creator = as<CreatorLayer>(this)) localizeProgression(creator);
    }
    void onExit() {
        if (wraithMessage && as<SecretLayer5>(this)) wraithMessage = nullptr;
        if (vaultTarget && (as<SecretLayer>(this) || as<SecretLayer2>(this) ||
            as<SecretLayer4>(this) || as<SecretLayer5>(this))) vaultTarget = nullptr;
        CCLayer::onExit();
    }
};
class $modify(RUVault, CCLabelBMFont) {
    void setCString(char const* text) {
        // GDDP fills its status asynchronously. Preserve the real response
        // code and JSON flag; this is not a successful load or a retry.
        if (text && *text == 'S' && std::string_view(text).starts_with("Something went wrong...\n(Code: ") &&
            setting("enabled") && Loader::get()->isModLoaded("minemaker0430.gddp_integration")) {
            if (auto value = lookup(text); !value.empty()) {
                setFntFile(kEditorFont);
                return CCLabelBMFont::setCString(value.c_str());
            }
        }
        CCLabelBMFont::setCString(text);
    }
    void setString(char const* text) {
        // Progress callbacks can rewrite the summary after the widget updates.
        // Match only the actual metadata label, never a song or level title.
        if (text && *text == 'S' && (std::string_view(text).starts_with("Song") || std::string_view(text).starts_with("SFX: "))) {
            auto widget = as<CustomSongWidget>(getParent());
            if (widget && this == widget->m_songIDLabel && setting("enabled") &&
                (!LevelEditorLayer::get() || setting("editor"))) {
                if (auto summary = songMetadata(text); !summary.empty()) {
                    if (std::string_view(getFntFile()) != kEditorFont) setFntFile(kEditorFont);
                    CCLabelBMFont::setString(summary.c_str());
                    limitLabelWidth(230.f, .4f, 0.f);
                    fitSongDetails(widget);
                    return;
                }
            }
        }
        if (text && *text == 'N' && std::string_view(text) == "NA" && getUserObject(kAreaValue) &&
            setting("enabled") && setting("editor")) return CCLabelBMFont::setString("—");
        // GD writes the selected channel inline from the tabs, the picker,
        // paste and the channel input. Bind the read-only caption, never input.
        if (text && *text >= 'A' && *text <= 'Z' && std::string_view(text).size() <= 7 &&
            getUserObject(kSelectedChannel) && setting("enabled") && setting("editor")) {
            auto name = channelName(text);
            CCLabelBMFont::setString(name ? name : text);
            limitLabelWidth(78.f, .54f, 0.f);
            return;
        }
        if (text && *text >= 'A' && *text <= 'Z' && std::string_view(text).contains(": ") &&
            getUserObject(kLiveMetric) && setting("enabled") && setting("editor")) {
            if (auto value = editorMetric(text); !value.empty()) {
                CCLabelBMFont::setString(value.c_str());
                return;
            }
        }
        if (this == vaultTarget && text && uiText(text) && vaultMessage.lock() && setting("enabled")) {
            auto value = lookup(text);
            if (!value.empty()) {
                setFntFile(localizedFont(this));
                CCLabelBMFont::setString(value.c_str());
                return;
            }
        }
        CCLabelBMFont::setString(text);
    }
};

class $modify(RUDialogue, DialogLayer) {
    void displayDialogObject(DialogObject* object) {
        if (!object || !setting("enabled")) return DialogLayer::displayDialogObject(object);
        auto line = lookup(object->m_text);
        auto name = lookup(object->m_character);
        auto previous = speech;
        speech = line.empty() ? nullptr : &line;
        DialogLayer::displayDialogObject(object);
        speech = previous;
        if (m_characterLabel && !name.empty()) {
            m_characterLabel->setFntFile(localizedFont(m_characterLabel));
            m_characterLabel->setString(name.c_str());
            m_characterLabel->limitLabelWidth(205.f, .65f, .0f);
        }
        if (!line.empty() && m_textArea && m_characterLabel) {
            auto heading = rectIn(m_characterLabel, m_mainLayer);
            if (m_characterSprite) {
                // Some expressions of the Mechanic have a wider portrait.
                float left = std::max(-93.f, rectIn(m_characterSprite, m_mainLayer).getMaxX() + 8.f);
                m_characterLabel->setPositionX(m_characterLabel->getPositionX() + left - heading.getMinX());
                m_textArea->setPositionX(m_textArea->getPositionX() + left + 93.f);
            }
            fitTextBody(m_textArea, m_mainLayer, heading.getMinY() - 4.f, -41.f);
        }
    }
};
class $modify(RUSpeech, TextArea) {
    float fadeInCharacters(float duration, float charDuration, bool fadeOut, TextFadeInStyle style) {
        // GD starts Scale glyphs at 140%. Skipping stops their actions and
        // reveals every letter without restoring its size. Keep the native
        // per-character timing and pauses, but animate opacity only.
        if (style == TextFadeInStyle::Scale &&
            (m_fontFile == kEditorFont || m_fontFile == kGold || m_fontFile == kPlain) && setting("enabled"))
            style = TextFadeInStyle::Fade;
        return TextArea::fadeInCharacters(duration, charDuration, fadeOut, style);
    }
    void setString(std::string text) {
        // The Wraith animates a separate TextArea, not the password label.
        if (this == wraithMessage && setting("enabled")) {
            if (auto translated = lookup(text); !translated.empty()) {
                m_fontFile = kEditorFont;
                text = std::move(translated);
            }
        }
        TextArea::setString(std::move(text));
    }
    static void onModify(auto& self) {
        (void)self.setHookPriority("TextArea::create", Priority::Early);
    }
    static TextArea* create(std::string text, char const* font, float scale, float width, CCPoint anchor,
                            float lineHeight, bool disableColor, int maxEmoji) {
        if (buildingLevelStats) {
            text = statsLines(text);
            font = kPlain;
        } else if (speech && font && std::string_view(font) == "chatFont.fnt") {
            // Keep the native TextArea, color/timing tags, delegate and skip
            // handling. Do not write translation back into the dialogue model.
            font = kPlain;
            scale *= .88f;
            text = wrapText(*speech, scale, 253.f);
            lineHeight = std::min(lineHeight, 18.f);
        } else if (text.ends_with("from you") && LevelEditorLayer::get() && setting("enabled") && setting("editor")) {
            if (auto translated = lookup(text); !translated.empty()) {
                font = kPlain;
                text = std::move(translated);
            }
        } else if (text.starts_with("All NCS catalogue is ") && setting("enabled") &&
                   (!LevelEditorLayer::get() || setting("editor"))) {
            if (auto translated = lookup(text); !translated.empty()) {
                font = kPlain;
                scale = 1.f;
                lineHeight = 24.f;
                text = wrapText(translated, scale, width - 12.f);
            }
        } else if (renderingNews || (text.starts_with("It appears that the last session crashed.") && setting("enabled"))) {
            if (auto translated = translatedCaption(normalized(text))) {
                font = kPlain;
                scale = .92f;
                text = wrapText(*translated, scale, width > 8.f ? width - 8.f : 270.f);
            }
        } else if ((text.starts_with("Do you want to <cg>buy</c> this <co>") ||
                    text.starts_with("Do you want to <cg>unlock</c><co>")) && setting("enabled")) {
            // PurchaseItemPopup owns a TextArea, not a standard confirmation.
            // Keep its preview, buttons, live price and purchase delegate.
            if (auto translated = lookup(text); !translated.empty()) {
                font = kEditorFont;
                text = std::move(translated);
            }
        } else if (nativeHint(text) && setting("enabled") && (!LevelEditorLayer::get() || setting("editor"))) {
            if (auto translated = lookup(text); !translated.empty()) {
                // Both recording panels build their gold instruction blocks
                // before showing either one. Keep GD's anchors and line pitch.
                font = font && std::string_view(font) == "goldFont.fnt" ? kGold : kEditorFont;
                if (text.starts_with("Tap <cg>New")) lineHeight = 40.f;
                text = wrapText(translated, scale, width > 8.f ? width - 8.f : 360.f, font);
            }
        } else if ((text.starts_with("By tapping \"OK\"") || text.starts_with("No ") ||
                    text.starts_with("<cr>No ")) && setting("enabled")) {
            auto key = normalized(text);
            if (key == "no internet connection!" || key.starts_with("by tapping \"ok\",")) {
                if (auto translated = translatedCaption(key)) {
                    bool notice = key.starts_with("by tapping \"ok\",");
                    font = notice ? kEditorFont : kPlain;
                    scale = 1.f;
                    text = wrapText(*translated, scale, notice ? 570.f : 288.f, font);
                }
            }
        }
        return TextArea::create(std::move(text), font, scale, width, anchor, lineHeight, disableColor, maxEmoji);
    }
};
