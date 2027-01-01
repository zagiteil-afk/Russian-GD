#pragma once
#include <filesystem>
#include <fstream>

namespace {
// Batch captions added while building a popup. The log is local, opt-in and
// append-only, so previously collected labels and user notes survive restarts.
class MissingCaptions {
    std::unordered_set<std::string> seen;
    std::string pending;
    std::filesystem::path path;

    void flush() {
        std::ofstream out(path, std::ios::app | std::ios::binary);
        if (!(out << pending)) log::warn("Russian GD: cannot append missing-ru.txt");
        pending.clear();
    }
public:
    MissingCaptions() : path((Mod::get()->getConfigDir() / "missing-ru.txt").native()) {
        std::ifstream input(path);
        for (std::string line; seen.size() < 10000 && std::getline(input, line);)
            if (!line.empty() && line.front() != '#') seen.insert(std::move(line));
    }
    void add(std::string_view text) {
        if (seen.size() >= 10000 || text.size() < 2 || text.size() > 500) return;
        std::string line;
        bool space = false;
        for (char c : text) {
            if (rucomment::spaces.contains(c)) { space = !line.empty(); continue; }
            if (c < 32 || c >= 127) return;
            if (space) line += ' ';
            space = false;
            line += c;
        }
        if (line.size() < 2 || !seen.insert(line).second) return;
        if (pending.empty()) queueInMainThread([this] { flush(); });
        pending += line;
        pending += '\n';
    }
};

void recordMissingCaption(std::string_view text) {
    static MissingCaptions captions;
    captions.add(text);
}

void editorTrueType(CCLabelTTF* label, bool collect) {
    if (!label || label->getBatchNode() || as<CCTextFieldTTF>(label) || !label->getString()) return;
    std::string_view text = label->getString();
    if (!uiText(text)) return;
    auto translated = lookup(text);
    if (translated.empty()) {
        if (collect) recordMissingCaption(text);
        return;
    }
    if (translated == text || translated.contains('<')) return;
    auto old = label->getContentSize();
    if (old.width <= 0.f || old.height <= 0.f) return;
    label->setString(translated.c_str());
    auto size = label->getContentSize();
    if (size.width > 0.f && size.height > 0.f) {
        auto fit = std::min({1.f, old.width / size.width, old.height / size.height});
        label->setScaleX(label->getScaleX() * fit);
        label->setScaleY(label->getScaleY() * fit);
    }
}
}
