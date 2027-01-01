#pragma once

#include <Geode/loader/SettingV3.hpp>
#include <Geode/ui/TextInput.hpp>

namespace {
// Geode's Markdown popup uses the game fonts. These descriptions are plain
// mod.json text and must also work with game / help localization turned off.
class ModSettingHelp final : public Popup {
    bool initText(std::string title, std::string text) {
        auto body = Label::create(std::move(text), kPlain);
        if (!body) return false;
        TextLayout layout(body, TextLayout::Kind::Comment, 320.f);
        if (!Popup::init(layout.width, layout.height, "square01_001.png")) return false;
        setTitle(std::move(title), kGold, .94f, 22.f);
        m_title->setLimitLabelWidth(layout.width - 64.f, .94f);
        layout.attach(m_mainLayer, {layout.width / 2, layout.height / 2});
        return true;
    }

public:
    static void display(SettingV3 const& option) {
        auto text = option.getDescription();
        if (!text) return;
        auto popup = new ModSettingHelp;
        if (!popup->initText(option.getDisplayName(), std::move(*text))) {
            delete popup;
            return;
        }
        popup->autorelease();
        popup->show();
    }
};

// Geode's fuzzy matcher compares bytes with tolower(), so e.g. "русский"
// misses "Русский". Its list is rebuilt both on input and on value changes.
// Supplement the native results just before the existing column lays them out.
class ModSettingsSearch final : public geode::Layout {
    struct Entry {
        Ref<SettingNodeV3> row;
        std::u32string name;
    };
    Ref<geode::Layout> column;
    Ref<TextInput> input;
    std::vector<Entry> entries;

    static std::u32string folded(std::string_view text) {
        auto decoded = utils::string::utf8ToUtf32(text);
        if (!decoded) return {};
        auto chars = std::move(decoded).unwrap();
        for (auto& c : chars) {
            if (c >= U'А' && c <= U'Я') c += U'а' - U'А';
            else if (c == U'Ё' || c == U'ё') c = U'е';
            else if (c >= U'A' && c <= U'Z') c += U'a' - U'A';
        }
        return chars;
    }

public:
    ModSettingsSearch(CCNode* content, TextInput* search) : column(content->getLayout()), input(search) {
        entries.reserve(content->getChildrenCount());
        for (auto child : content->getChildrenExt()) {
            auto row = as<SettingNodeV3>(child);
            entries.push_back({row, folded(row->getNameLabel()->getString())});
        }
    }

    CCSize getSizeHint(CCNode* content) const override { return column->getSizeHint(content); }

    void apply(CCNode* content) override {
        if (!input->getString().empty()) {
            auto query = folded(input->getString());
            unsigned order = 0;
            bool added = false;
            for (auto const& [row, name] : entries) {
                if (!row->getParent()) {
                    if (query.empty() || !name.contains(query)) continue;
                    content->addChild(row);
                    added = true;
                }
                row->setOrderOfArrival(++order);
                if (added) row->setDefaultBGColor(ccc4(0, 0, 0, order % 2 ? 20 : 60));
            }
            if (added) content->sortAllChildren();
        }
        column->apply(content);
    }
};

void patchModSettings(FLAlertLayer* popup) {
    auto layer = popup->m_mainLayer;
    if (!layer || !layer->getChildByID("folders-menu")) return;
    auto list = as<ScrollLayer>(layer->getChildByIDRecursive("settings-list"));
    if (!list) return;
    auto content = list->m_contentLayer;
    if (!content->getChildrenCount()) return;
    for (auto child : content->getChildrenExt()) {
        auto row = as<SettingNodeV3>(child);
        auto option = row ? row->getSetting() : nullptr;
        if (!option || option->getMod() != Mod::get()) return;
    }

    // All settings, including offscreen rows, are present on show. Filtering
    // detaches and reuses these nodes; keep their native labels and state colors.
    for (auto child : content->getChildrenExt()) {
        auto row = as<SettingNodeV3>(child);
        auto menu = row->getNameMenu();
        auto name = row->getNameLabel();
        float room = menu->getContentWidth();
        // Reserve both the info button and the initially hidden reset button.
        for (auto item : menu->getChildrenExt()) {
            if (item != name) room -= item->getScaledContentWidth() + 6.f;
        }
        name->setFont(kEditorFont);
        name->setLimitLabelWidth(room, .48f);
        name->validate();
        menu->updateLayout();
        if (auto info = row->getDescriptionButton()) {
            info->setActivateCallback([row](Button*) { ModSettingHelp::display(*row->getSetting()); });
        }
    }

    if (auto title = as<Label>(layer->getChildByID("title-label"))) {
        title->setFont(kGold);
        title->setText(fmt::format("Настройки: {}", Mod::get()->getName()));
        title->setLimitLabelWidth(layer->getContentWidth() - 70.f, .88f);
    }
    if (auto search = as<TextInput>(layer->getChildByIDRecursive("search-input"))) {
        search->getContentLabel()->setFont(kEditorFont);
        search->getPlaceholderLabel()->setFont(kEditorFont);
        search->setPlaceholder("Поиск настроек...");
        search->setCommonFilter(CommonFilter::Text);
        search->setFontScale(.55f);
        auto layout = new ModSettingsSearch(content, search);
        content->setLayout(layout, false, false);
        layout->release();
    }
    auto caption = [layer](char const* id, char const* text) {
        auto button = as<Button>(layer->getChildByIDRecursive(id));
        auto sprite = button ? as<ButtonSprite>(button->getDisplayNode()) : nullptr;
        if (sprite) setCaption(sprite->m_label, text, sprite->getContentWidth() - 10.f, .8f);
    };
    caption("reset-settings-button", "Сбросить всё");
    caption("apply-button", "Применить");
}
}
