#pragma once

namespace {
Map const& titleNames() {
    static auto const catalog = loadTsv("titles-ru.tsv");
    return catalog;
}

std::string localTitle(std::string_view original) {
    auto const& names = titleNames();
    auto key = normalized(original);
    if (auto i = names.find(key); i != names.end()) return i->second;
    // Numbered series share the stem. Keep the creator's number, including zeros.
    auto digit = key.find_last_not_of("0123456789");
    if (digit != key.npos && digit + 1 < key.size() && key[digit] == ' ') {
        if (auto i = names.find(key.substr(0, digit)); i != names.end())
            return i->second + key.substr(digit);
    }
    return {};
}

// A translator often returns a proper name verbatim. Give a reading instead of
// printing the same title twice. Never transliterate authors, IDs or UI strings.
std::string titleReading(std::string_view name) {
    static constexpr std::string_view letters[] = {
        "а", "б", "к", "д", "е", "ф", "г", "х", "и", "дж", "к", "л", "м",
        "н", "о", "п", "к", "р", "с", "т", "у", "в", "в", "кс", "и", "з"
    };
    static constexpr std::pair<std::string_view, std::string_view> sounds[] = {
        {"tch", "ч"}, {"sh", "ш"}, {"ch", "ч"}, {"ph", "ф"}, {"th", "т"},
        {"ck", "к"}, {"qu", "кв"}, {"ee", "и"}, {"oo", "у"}, {"ou", "ау"},
        {"ow", "оу"}, {"ay", "эй"}, {"ai", "эй"}, {"ey", "ей"}, {"zh", "ж"}
    };
    auto lower = std::string(name);
    for (auto& ch : lower) if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    std::string text;
    for (auto rest = std::string_view(lower); !rest.empty();) {
        char c = rest.front();
        if (c < 'a' || c > 'z') {
            text += c;
            rest.remove_prefix(1);
            continue;
        }
        auto pair = std::ranges::find_if(sounds, [rest](auto const& p) { return rest.starts_with(p.first); });
        if (pair != std::end(sounds)) {
            text += pair->second;
            rest.remove_prefix(pair->first.size());
        } else {
            if (c == 'c' && rest.size() > 1 && std::string_view("iey").contains(rest[1])) text += "с";
            else text += letters[c - 'a'];
            rest.remove_prefix(1);
        }
    }
    // Only the generated Cyrillic initial changes case, never the source.
    if (!name.empty() && name.front() >= 'A' && name.front() <= 'Z') {
        constexpr std::string_view lowercase = "абвгдежзийклмнопрстуфхцчшщъыьэюя";
        constexpr std::string_view uppercase = "АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
        auto index = lowercase.find(std::string_view(text).substr(0, 2));
        if (index != lowercase.npos) text.replace(0, 2, uppercase.substr(index, 2));
    }
    return text;
}

enum class TitleKind { Level, List, Song };

// Translate the track itself, not just its edition. Keep edition names out
// of the request so a translated "(Original Mix)" cannot mask a verbatim title.
std::string songEdition(std::string& name) {
    auto open = name.find_last_of("([");
    if (open == name.npos || open == 0 || name.back() != (name[open] == '(' ? ')' : ']')) return {};
    auto main = rucomment::trim(std::string_view(name).substr(0, open));
    if (main.empty()) return {};
    auto edition = normalized(std::string_view(name).substr(open + 1, name.size() - open - 2));
    static constexpr std::pair<std::string_view, std::string_view> versions[] = {
        {"original mix", "оригинальный микс"}, {"original", "оригинал"}, {"original version", "оригинальная версия"},
        {"remix", "ремикс"}, {"extended mix", "расширенный микс"}, {"radio edit", "радиоверсия"},
        {"extended", "расширенная версия"}, {"instrumental", "инструментал"}, {"vip", "VIP"},
        {"full version", "полная версия"}, {"short version", "короткая версия"}, {"edit", "версия"}
    };
    for (auto [key, value] : versions) {
        if (edition != key) continue;
        auto suffix = fmt::format(" {}{}{}", name[open], value, name.back());
        name = std::string(main);
        return suffix;
    }
    return {};
}

std::string adaptedTitle(std::string_view original, std::string translated) {
    if (translated.empty() || normalized(translated) == normalized(original) ||
        translated.find_first_of("\xd0\xd1") == translated.npos) return titleReading(original);
    // Some releases carry a custom qualifier, e.g. "(Live in ...)".
    // Replace only an unchanged stem. Preserve the service's Russian wording.
    auto split = original.find_first_of("([");
    auto end = translated.find_first_of("([");
    if (split != original.npos && end != translated.npos) {
        auto stem = rucomment::trim(original.substr(0, split));
        if (!stem.empty() && normalized(stem) == normalized(std::string_view(translated).substr(0, end))) {
            auto value = localTitle(stem);
            if (value.empty()) value = titleReading(stem);
            return value + ' ' + translated.substr(end);
        }
    }
    return translated;
}

class TitlePopup final : public Popup {
    async::TaskHolder<web::WebResponse> request;
    Label* result = nullptr;

    void showResult(std::string text) {
        result->setText(std::move(text));
        auto size = result->getContentSize();
        result->setScale(std::min({.68f, 64.f / size.height, (m_mainLayer->getContentWidth() - 42.f) / size.width}));
    }
    bool initName(std::string const& name, TitleKind kind) {
        float width = std::min(382.f, CCDirector::get()->getWinSize().width - 32.f);
        if (!Popup::init(width, 208.f, "square01_001.png")) return false;
        setID("rueditor.localization/name-popup");
        auto title = kind == TitleKind::Song ? "Название трека" :
                     kind == TitleKind::List ? "Название списка" : "Название уровня";
        setTitle(title, kGold, .85f, 24.f);
        // Both lines are literal user text, not color or timing commands.
        auto label = [this, width](std::string text, char const* id, float y, float scale) {
            auto line = Label::create(std::move(text), kEditorFont);
            line->setID(id);
            line->setMaxWidth((width - 42.f) / scale);
            line->setBreakWords(true);
            line->setAlignment(Label::Alignment::Center);
            line->setScale(scale);
            m_mainLayer->addChildAtPosition(line, Anchor::Center, {0, y});
            return line;
        };
        auto original = label(name, "original", 38.f, .55f);
        original->setScale(std::min(.55f, 44.f / original->getContentHeight()));
        original->setColor({174, 218, 255});
        // Grow down from the original, including when a network reply wraps.
        result = label("Перевожу…", "translation", 0.f, .52f);
        result->setAnchorPoint({.5f, 1.f});
        result->setPositionY(original->getPositionY() - original->getScaledContentHeight() / 2.f - 6.f);
        auto ok = CCMenuItemSpriteExtra::create(ButtonSprite::create("ОК", 74, 0, .7f, true, kGold,
            "GJ_button_01.png", 30.f), this, menu_selector(Popup::onClose));
        ok->setID("rueditor.localization/name-ok");
        m_buttonMenu->addChildAtPosition(ok, Anchor::Bottom, {0, 29.f});
        return true;
    }
    void translate(std::string name, TitleKind kind) {
        auto suffix = kind == TitleKind::Song ? songEdition(name) : std::string();
        auto local = localTitle(name);
        if (!local.empty()) return showResult(std::move(local) + suffix);
        if (name.find_first_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ") == name.npos) {
            if (!suffix.empty()) return showResult(name + suffix);
            result->setVisible(false);
            m_mainLayer->getChildByID("original")->setPositionY(104.f);
            return;
        }
        web::WebRequest query;
        query.timeout(asp::Duration::fromSecs(10)).param("langpair", "autodetect|ru").param("q", name);
        request.spawn(query.get("https://api.mymemory.translated.net/get"),
            [this, name = std::move(name), suffix = std::move(suffix)](web::WebResponse response) {
                if (!isRunning()) return;
                std::string answer;
                if (response.ok()) {
                    auto json = response.json();
                    if (json) answer = rucomment::readReply(json.unwrap(), name).unwrapOr("");
                }
                showResult(adaptedTitle(name, std::move(answer)) + suffix);
            });
    }
public:
    void onClose(CCObject* sender) override {
        request.cancel();
        Popup::onClose(sender);
    }
    static void display(std::string const& name, TitleKind kind) {
        if (name.empty() || !setting("enabled") ||
            !setting(kind == TitleKind::Song ? "song-titles" : "level-titles")) return;
        auto popup = new TitlePopup;
        if (!popup->initName(name, kind)) {
            delete popup;
            return;
        }
        popup->autorelease();
        popup->show();
        popup->translate(name, kind);
    }
};

void songTitleButton(CustomSongWidget* widget) {
    if (!widget || !widget->m_buttonMenu || !widget->m_deleteBtn || !setting("enabled") ||
        !setting("song-titles") || widget->m_buttonMenu->getChildByID(kSongButton)) return;
    auto icon = ruIcon(widget->m_deleteBtn->getScaledContentWidth());
    // Resolve the current track at the tap, not when the widget is loaded.
    auto button = CCMenuItemExt::createSpriteExtra(icon, [widget](auto) {
        if (widget->m_songInfoObject)
            TitlePopup::display(widget->m_songInfoObject->m_songName, TitleKind::Song);
    });
    button->setID(kSongButton);
    button->m_scaleMultiplier = 1.06f;
    widget->m_buttonMenu->addChild(button, 1);
    positionSongButton(widget);
    fitSongDetails(widget);
}

void songInfoTitleButton(SongInfoLayer* info) {
    auto menu = info->m_buttonMenu;
    if (!menu || info->m_songName.empty() || !setting("enabled") || !setting("song-titles") ||
        PlayLayer::get() || LevelEditorLayer::get() || menu->getChildByID(kSongButton)) return;
    CCLabelBMFont* title = nullptr;
    visitTree(info->m_mainLayer, [&](CCNode* node) {
        auto label = as<CCLabelBMFont>(node);
        if (label && label->getString() && info->m_songName == label->getString() &&
            (!title || label->getPositionY() > title->getPositionY())) title = label;
    });
    if (!title) return;
    auto button = CCMenuItemExt::createSpriteExtra(ruIcon(20.f), [info](auto) {
        TitlePopup::display(info->m_songName, TitleKind::Song);
    });
    button->setID(kSongButton);
    menu->addChild(button);
    placeByTitle(menu, button, title, nullptr);
}

void levelTitleButton(CCNode* layer, GJGameLevel* level, CCNode* title, CCNode* limit) {
    if (!title || level->m_levelName.empty() || !setting("enabled") || !setting("level-titles")) return;
    auto menu = CCMenu::create();
    menu->setID(limit ? kRow : kTitle);
    menu->setPosition({0, 0});
    layer->addChild(menu, 10);
    auto button = CCMenuItemExt::createSpriteExtra(ruIcon(limit ? 19.f : 22.f), [name = level->m_levelName](auto) {
        TitlePopup::display(name, TitleKind::Level);
    });
    button->setID("rueditor.localization/name-translate");
    menu->addChild(button);
    if (!placeByTitle(menu, button, title, limit)) menu->removeFromParentAndCleanup(true);
}

void listTitleButton(CCNode* layer, GJLevelList* list, CCNode* title, CCNode* neighbour) {
    constexpr auto marker = "rueditor.localization/list-translate";
    if (auto old = layer->getChildByID(marker)) old->removeFromParentAndCleanup(true);
    if (!title || !list || list->m_listName.empty() || list->m_isEditable || !setting("enabled") ||
        !setting("level-titles")) return;
    auto box = rectIn(title, layer);
    float right = box.getMaxX();
    if (neighbour && neighbour->isVisible()) right = std::max(right, rectIn(neighbour, layer).getMaxX());
    float x = right + 14.f;
    if (x + 10.f > layer->getContentWidth()) x = box.getMinX() - 15.f;
    auto menu = CCMenu::create();
    menu->setID(marker);
    menu->setPosition({0,0});
    auto button = CCMenuItemExt::createSpriteExtra(ruIcon(18.f), [name = list->m_listName](auto) {
        TitlePopup::display(name, TitleKind::List);
    });
    button->setPosition({x, box.getMidY()});
    button->setID("rueditor.localization/list-name");
    menu->addChild(button);
    layer->addChild(menu, 10);
}

bool officialTitlesEnabled() {
    return setting("enabled") && setting("official-titles");
}

void officialPage(LevelPage* page) {
    auto level = page->m_level;
    auto label = page->m_nameLabel;
    if (!level || !label || level->m_levelType != GJLevelType::Main || !label->isVisible() ||
        !officialTitlesEnabled()) return;
    auto title = localTitle(level->m_levelName);
    if (title.empty()) return;
    float old = label->getScaledContentWidth();
    setCaption(label, title.c_str(), 250.f, 1.f);
    // GD centres the face and the left-anchored label as one unit.
    float shift = (old - label->getScaledContentWidth()) * .5f;
    label->setPositionX(label->getPositionX() + shift);
    if (auto face = page->m_difficultySprite) face->setPositionX(face->getPositionX() + shift);
}
}
