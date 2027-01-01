#pragma once
#include <Geode/fmod/fmod.hpp>

namespace {
struct VeurLink {
    char const* id;
    char const* icon;
    char const* caption;
    char const* url;
};

constexpr VeurLink kVeurLinks[] = {
    {"rueditor.localization/veur-telegram", "rueditor.localization/veur-telegram.png", "Telegram",
        "https://t.me/VeurGMD"},
    {"rueditor.localization/veur-youtube", "rueditor.localization/veur-youtube.png", "YouTube",
        "https://www.youtube.com/@VeurGMD"},
    {"rueditor.localization/veur-tiktok", "rueditor.localization/veur-tiktok.png", "TikTok",
        "https://www.tiktok.com/@veurgmd?is_from_webapp=1&sender_device=pc"},
    {"rueditor.localization/veur-donation", "rueditor.localization/veur-donation.png", "Поддержать",
        "https://www.donationalerts.com/r/veurgmd"},
};

class VeurRoom final : public Popup {
    FMOD::Sound* m_track = nullptr;
    FMOD::Channel* m_roomChannel = nullptr;
    FMOD::Channel* m_pausedMenu = nullptr;

    void onEnter() override {
        Popup::onEnter();
        auto audio = FMODAudioEngine::get();
        if (!audio->m_system || !audio->m_backgroundMusicChannel) return;
        auto file = (Mod::get()->getResourcesDir() / "veur-elevator.mp3").string();
        if (audio->m_system->createStream(file.c_str(),
                FMOD_LOOP_NORMAL | FMOD_2D, nullptr, &m_track) != FMOD_OK) return;
        // Keep GD's music mixer and volume. Do not replace the menu's track or seek it.
        if (audio->m_system->playSound(m_track, audio->m_backgroundMusicChannel, false, &m_roomChannel) != FMOD_OK) {
            m_track->release();
            m_track = nullptr;
            return;
        }
        auto menu = audio->getActiveMusicChannel(0);
        bool paused = false;
        if (menu && menu->getPaused(&paused) == FMOD_OK && !paused && menu->setPaused(true) == FMOD_OK)
            m_pausedMenu = menu;
    }

    void onExit() override {
        if (m_roomChannel) {
            m_roomChannel->stop();
            m_roomChannel = nullptr;
            m_track->release();
            m_track = nullptr;
        }
        if (m_pausedMenu && m_pausedMenu == FMODAudioEngine::get()->getActiveMusicChannel(0))
            m_pausedMenu->setPaused(false);
        m_pausedMenu = nullptr;
        Popup::onExit();
    }

    static CCSprite* artwork(char const* file, float width) {
        auto sprite = CCSprite::create(file);
        sprite->setScale(width / sprite->getContentWidth());
        return sprite;
    }

    void addDialog() {
        // Keep the keeper's line in the room so it never blocks the back arrow.
        auto dialog = NineSlice::create("GJ_square02.png");
        dialog->setID("rueditor.localization/veur-dialog");
        dialog->setContentSize({300.f, 68.f});
        m_mainLayer->addChildAtPosition(dialog, Anchor::Top, {0.f, -48.f});
        auto portrait = artwork("rueditor.localization/veur-profile.png", 51.f);
        dialog->addChildAtPosition(portrait, Anchor::Center, {-113.f, 0.f});
        auto name = Label::create("VeurGMD", kGold);
        name->setAnchorPoint({0.f, .5f});
        name->setScale(.82f);
        dialog->addChildAtPosition(name, Anchor::Center, {-77.f, 13.f});
        auto line = CCLabelBMFont::create("Ты зашёл кинуть монету?", kPlain);
        line->setID("rueditor.localization/veur-speech");
        line->setAnchorPoint({0.f, .5f});
        line->limitLabelWidth(211.f, 1.02f, 0.f);
        dialog->addChildAtPosition(line, Anchor::Center, {-77.f, -11.f});
        float delay = 0.f;
        for (auto glyph : line->getChildrenExt()) {
            auto letter = as<CCSprite>(glyph);
            if (!letter) continue;
            letter->setOpacity(0);
            letter->runAction(CCSequence::create(CCDelayTime::create(delay), CCFadeIn::create(.09f), nullptr));
            delay += .033f;
        }
    }

    void addLinks() {
        auto pitch = std::min(101.f, (m_size.width - 24.f) / std::size(kVeurLinks));
        float x = -pitch * (std::size(kVeurLinks) - 1) / 2.f;
        for (auto const& link : kVeurLinks) {
            // Make the platform name and icon one touch target.
            auto face = CCNode::create();
            face->setContentSize({pitch - 6.f, 78.f});
            auto label = Label::create(link.caption, kGold);
            label->setLimitLabelWidth(pitch - 8.f, .54f, 0.f);
            face->addChildAtPosition(label, Anchor::Center, {0.f, 28.f});
            face->addChildAtPosition(artwork(link.icon, 54.f), Anchor::Center, {0.f, -12.f});
            auto button = CCMenuItemExt::createSpriteExtra(face, [url = link.url](auto) {
                CCApplication::sharedApplication()->openURL(url);
            });
            button->setID(link.id);
            button->m_scaleMultiplier = 1.08f;
            m_buttonMenu->addChildAtPosition(button, Anchor::Bottom, {x, 78.f});
            x += pitch;
        }
    }

    bool initRoom() {
        if (!Popup::init(CCDirector::get()->getWinSize())) return false;
        setID("rueditor.localization/veur-room");
        m_noElasticity = true;
        m_closeBtn->setVisible(false);
        m_bgSprite->setVisible(false);
        m_mainLayer->addChild(CCLayerColor::create({7, 13, 35, 255}), -1);
        auto corner = std::min(208.f, m_size.width * .36f);
        auto top = artwork("rueditor.localization/veur-top.png", corner);
        top->setAnchorPoint({0.f, 1.f});
        m_mainLayer->addChildAtPosition(top, Anchor::TopLeft);
        auto bottom = artwork("rueditor.localization/veur-bottom.png", corner);
        bottom->setAnchorPoint({1.f, 0.f});
        m_mainLayer->addChildAtPosition(bottom, Anchor::BottomRight);
        auto banner = artwork("rueditor.localization/veur-banner.png", 274.f);
        m_mainLayer->addChildAtPosition(banner, Anchor::Center, {0.f, 18.f});
        addDialog();
        addLinks();

        auto back = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"),
            this, menu_selector(Popup::onClose));
        back->setID("rueditor.localization/veur-back");
        m_buttonMenu->addChildAtPosition(back, Anchor::TopLeft, {28.f, -30.f});
        return true;
    }

public:
    static void display(OptionsLayer* layer, CCMenuItemSpriteExtra* sender) {
        auto room = new VeurRoom;
        if (!room->initRoom()) {
            delete room;
            layer->onParental(sender);
            return;
        }
        room->autorelease();
        room->show();
    }
};

void setupVeurDoor(OptionsLayer* layer) {
    if (!setting("enabled")) return;
    auto item = findFirstChildRecursive<CCMenuItemSpriteExtra>(layer, [](auto button) {
        if (button->m_pfnSelector == menu_selector(OptionsLayer::onParental)) return true;
        // On Windows a generated binding can have a different address from GD's selector.
        auto face = as<ButtonSprite>(button->getNormalImage());
        if (!face || !face->m_label) return false;
        auto title = std::string_view(face->m_label->getString());
        return title == "Parent" || title == "PARENT" || title == "Родителям" || title == "Родитель";
    });
    if (!item) return;

    // Keep the native menu slot, including its hitbox and layout. The GD frame
    // contains asymmetric transparent padding for the closed-door animation.
    auto slot = CCSprite::create();
    auto size = item->getContentSize();
    slot->setContentSize(size);
    auto door = CCSprite::createWithSpriteFrameName("secretDoorBtn_open_001.png");
    auto rect = door->getTextureRect().size;
    auto scale = size.height * 1.3f / rect.height;
    door->setScale(scale);
    door->setAnchorPoint({0.f, 0.f});
    door->setPosition(size / 2.f - (door->getOffsetPosition() + rect / 2.f) * scale);
    slot->addChild(door);
    item->setSprite(slot);
    item->setID("rueditor.localization/veur-door");
    CCMenuItemExt::assignCallback<CCMenuItemSpriteExtra>(item, [layer](auto sender) {
        VeurRoom::display(layer, sender);
    });
}
}
