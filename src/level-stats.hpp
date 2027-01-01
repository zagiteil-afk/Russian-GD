#pragma once

namespace {
// Localize the game's own fields before it lays out the two TextAreas. The
// first line of the statistics page is the creator's title, not a UI caption.
bool buildingLevelStats = false;

std::string statsLines(std::string_view text) {
    std::string result;
    result.reserve(text.size());
    for (auto line : utils::string::splitView(text, '\n')) {
        if (line.data() != text.data()) result += '\n';
        auto colon = line.find(": ");
        if (colon == line.npos || (line.starts_with("<cy>") && line.ends_with("</c>"))) {
            result += line;
            continue;
        }
        auto name = line.substr(0, colon);
        auto value = line.substr(colon + 2);
        auto end = name.find("</c>");
        auto tag = name.starts_with("<c") && end != name.npos && end >= 4 ? name.substr(0, 4) : std::string_view{};
        auto field = tag.empty() ? name : name.substr(4, end - 4);
        auto tail = tag.empty() ? std::string_view{} : name.substr(end + 4);
        auto translated = lookup(field);
        if (field == "Best Points") translated = "Рекорд по очкам";
        if (field == "Normal") translated = "Обычный режим";
        if (field == "In Editor" || field == "Editor (C)") {
            auto adapted = lookup(std::string(field).append(": ").append(value));
            auto split = adapted.find(": ");
            if (split != adapted.npos) {
                result += tag;
                result.append(adapted, 0, split);
                if (!tag.empty()) result += "</c>";
                result.append(adapted, split);
                continue;
            }
        }
        if (translated.empty() || translated.contains('<')) {
            result += line;
            continue;
        }
        result += tag;
        result += translated;
        if (!tag.empty()) result += "</c>";
        result += tail == " (best att.)" ? " (лучшая попытка)" : tail;
        result += ": ";
        if (field == "Uploaded" || field == "Updated" || field == "Time") {
            if (auto localized = lookup(value); !localized.empty()) {
                result += localized;
                continue;
            }
        }
        result += value;
    }
    return result;
}
}

class $modify(RULevelStats, LevelStatsInfoPopup) {
    bool init(GJGameLevel* level) {
        auto previous = std::exchange(buildingLevelStats, setting("enabled") &&
            (!LevelEditorLayer::get() || setting("editor")));
        bool ok = LevelStatsInfoPopup::init(level);
        buildingLevelStats = previous;
        return ok;
    }
    void updatePage() {
        LevelStatsInfoPopup::updatePage();
        patchLabels(this);
    }
};
