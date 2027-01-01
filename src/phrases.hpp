#pragma once
#include <algorithm>
#include <array>
#include <charconv>
#include <string>
#include <string_view>
#include <vector>

namespace phrases {
using View = std::string_view;

// Templates are trusted, shipped UI strings. Only literal separators delimit
// arguments. Never interpret text from the game as a printf format or regex.
struct Pattern {
    std::string source, russian;
    size_t prefix;
};

inline View quantity(int n, View one, View few, View many) {
    if (n % 100 >= 11 && n % 100 <= 14) return many;
    if (n % 10 == 1) return one;
    return n % 10 >= 2 && n % 10 <= 4 ? few : many;
}

// Countdown values come from the server with or without spaces. Keep clock
// notation (00:05:12) intact and never treat arbitrary text as a time unit.
inline bool appendTime(std::string& out, View time) {
    if (time.empty()) return false;
    if (time.contains(':') && time.find_first_not_of("0123456789:") == View::npos) {
        out += time;
        return true;
    }
    while (!time.empty()) {
        auto n = time.find_first_not_of("0123456789");
        if (!n || n == View::npos) return false;
        out += time.substr(0, n);
        time.remove_prefix(n);
        while (time.starts_with(' ')) time.remove_prefix(1);
        auto end = time.find_first_of("0123456789 ");
        auto unit = time.substr(0, end);
        if (unit == "weeks" || unit == "week" || unit == "w") out += " нед.";
        else if (unit == "days" || unit == "day" || unit == "d") out += " дн.";
        else if (unit == "h" || unit == "hour" || unit == "hours") out += " ч";
        else if (unit == "min" || unit == "m" || unit == "minute" || unit == "minutes") out += " мин";
        else if (unit == "s" || unit == "sec" || unit == "secs" || unit == "second" || unit == "seconds") out += " с";
        else return false;
        if (end == View::npos) break;
        time.remove_prefix(end);
        while (time.starts_with(' ')) time.remove_prefix(1);
        if (!time.empty()) out += ' ';
    }
    return true;
}

// Only substitute these nouns in cosmetic-item prompts. A player, song or
// level can itself be called "Wave" or "Robot".
inline View itemName(View name, bool accusative = false) {
    if (name == "Cube" || name == "Icon") return "куб";
    if (name == "Ship") return "корабль";
    if (name == "Ball") return "шар";
    if (name == "UFO") return "НЛО";
    if (name == "Wave") return accusative ? "волну" : "волна";
    if (name == "Robot") return accusative ? "робота" : "робот";
    if (name == "Spider") return accusative ? "паука" : "паук";
    if (name == "Swing" || name == "Swing Copter") return "свинг";
    if (name == "Jetpack") return "джетпак";
    if (name == "Color" || name == "Colour") return "цвет";
    if (name == "Primary Color" || name == "Main Color") return "основной цвет";
    if (name == "Secondary Color") return "второй цвет";
    if (name == "Glow") return "свечение";
    if (name == "Trail") return "след";
    if (name == "Death Effect" || name == "Explosion") return "эффект гибели";
    if (name == "Ship Fire") return accusative ? "струю огня" : "струя огня";
    if (name == "Master Emblem") return accusative ? "эмблему мастера" : "эмблема мастера";
    if (name == "Music Customizer") return "настройщик музыки";
    if (name == "Music Unlocker") return "ключ к музыке";
    if (name == "Item") return "предмет";
    return {};
}

using TranslatePart = std::string const* (*)(View);

inline std::string expand(Pattern const& rule, View input, TranslatePart translate) {
    View pattern = rule.source;
    if (!input.starts_with(pattern.substr(0, rule.prefix))) return {};
    std::array<View, 8> args;
    size_t count = 0;
    while (!pattern.empty()) {
        auto next = pattern.find('{');
        auto literal = pattern.substr(0, next);
        if (!input.starts_with(literal)) return {};
        input.remove_prefix(literal.size());
        if (next == View::npos) break;
        auto type = pattern[next + 1];
        pattern.remove_prefix(next + 3);
        size_t length;
        if (type == 'n') {
            size_t start = input.starts_with('-') || input.starts_with('+') ? 1 : 0;
            length = start;
            while (length < input.size() && input[length] >= '0' && input[length] <= '9') ++length;
            if (length == start) return {};
            if (length + 1 < input.size() && input[length] == '.' && input[length+1] >= '0' && input[length+1] <= '9') {
                ++length;
                while (length < input.size() && input[length] >= '0' && input[length] <= '9') ++length;
            }
        } else {
            auto end = pattern.substr(0, pattern.find('{'));
            length = end.empty() ? input.size() : input.find(end);
            if (length == View::npos) return {};
        }
        if (count == args.size()) return {};
        args[count++] = input.substr(0, length);
        input.remove_prefix(length);
    }
    if (!input.empty()) return {};
    View format = rule.russian;
    std::string result;
    result.reserve(format.size() + 16);
    int number = 0;
    for (size_t i = 0; i < count; ++i) {
        auto field = format.find('{');
        if (field == View::npos) return {};
        result += format.substr(0, field);
        auto type = format[field+1];
        format.remove_prefix(field + 3);
        auto value = args[i];
        // Long shop names start with a line break inside their color tag.
        if ((type == 'a' || type == 'r') && value.starts_with(' ')) value.remove_prefix(1);
        if (type == 'n') {
            std::from_chars(value.data(), value.data()+value.size(), number);
        } else if (type == 't') {
            if (!appendTime(result, value)) return {};
            continue;
        } else if (type == 'c') {
            // Keep the exact price from GD, only localize the thousands separator.
            if (value.empty() || value.find_first_not_of("0123456789, ") != View::npos) return {};
            for (auto ch : value) result += ch == ',' ? ' ' : ch;
            continue;
        } else if (type == 'r') {
            // Whitelist the two markup-bearing currency constants from the game.
            if (value == "<cj>Mana Orbs</c>") value = "<cj>сфер маны</c>";
            else if (value == "<cc>Diamond Shards</c>") value = "<cc>осколков алмазов</c>";
            else if (value.find_first_of("<>") != View::npos) return {};
            else if (value == "Mana Orbs" || value == "Orbs") value = "сфер маны";
            else if (value == "Diamond Shards") value = "осколков алмазов";
            else if (value == "Diamonds") value = "алмазов";
            else if (value == "Daily Level" || value == "daily level" || value == "Daily") value = "уровень дня";
            else if (value == "Weekly Demon" || value == "weekly demon" || value == "Weekly") value = "демон недели";
            else if (value == "Event Level" || value == "event level" || value == "Event") value = "уровень события";
            else if (value == "Demon Keys" || value == "Demon Key")
                value = quantity(number, "ключ демона", "ключа демона", "ключей демона");
            else if (auto part = translate(value)) value = *part;
        } else if (type == 'i' || type == 'a') {
            value = itemName(value, type == 'a');
            if (value.empty()) return {};
        } else if (type == 'q') {
            if (value == "Mana Orbs" || value == "Mana Orb")
                value = quantity(number, "сферу маны", "сферы маны", "сфер маны");
            else if (value == "Silver Coins" || value == "Silver Coin")
                value = quantity(number, "серебряную монету", "серебряные монеты", "серебряных монет");
            else if (value == "Stars/Moons" || value == "Star/Moon")
                value = quantity(number, "звезду или луну", "звезды или луны", "звёзд или лун");
            else if (value == "Stars" || value == "Star")
                value = quantity(number, "звезду", "звезды", "звёзд");
            else return {};
        } else if (type == 'l') {
            if (value == "Tiny") value = "Мини";
            else if (value == "Short") value = "Короткий";
            else if (value == "Medium") value = "Медиум";
            else if (value == "Long") value = "Долгий";
            else if (value == "Platformer" || value == "Plat.") value = "Платформер";
            else if (value != "XL") return {};
        } else if (type == 'p') {
            if (!value.empty() && value != "s") return {};
            continue;
        } else if (value == "level" || value == "levels") {
            value = quantity(number, "уровень", "уровня", "уровней");
        } else if (value == "Chest" || value == "Chests" || value == "chest" || value == "chests") {
            value = quantity(number, "сундук", "сундука", "сундуков");
        } else if (result.ends_with("ключ") && (value == "s" || value.empty())) {
            value = quantity(number, "", "а", "ей");
        } else if (value.contains('<') || value.contains('>')) {
            return {};
        }
        result += value;
    }
    result += format;
    return result;
}

class Catalog {
    // A settings screen can have hundreds of labels. A failed caption lookup
    // must not try every format. Keep separate buckets for numeric/text prefixes.
    std::array<std::vector<Pattern>, 258> buckets;
    static constexpr int numeric = 256, text = 257;
public:
    void add(std::string source, std::string russian) {
        auto pos = source.find('{');
        if (pos == View::npos) return;
        size_t key = pos ? static_cast<unsigned char>(source.front()) : source[1] == 'n' ? numeric : text;
        buckets[key].push_back({std::move(source), std::move(russian), pos});
    }
    void sort() {
        for (auto& bucket : buckets) {
            std::sort(bucket.begin(), bucket.end(), [](auto const& a, auto const& b){
                return a.source.size() > b.source.size();
            });
        }
    }
    std::string match(View input, TranslatePart translate) const {
        // Countdown labels go down to a single digit and unit (e.g. 1s).
        if (input.size() < 2) return {};
        auto first = static_cast<unsigned char>(input.front());
        for (int bucket : {int(first), numeric, text}) {
            if (bucket == numeric && (first < '0' || first > '9') && first != '-' && first != '+') continue;
            if (bucket == text && input.find_first_of(" ,.:!?\n") == View::npos) continue;
            for (auto const& rule : buckets[bucket]) {
                if (auto result = expand(rule, input, translate); !result.empty()) return result;
            }
        }
        return {};
    }
};
}
