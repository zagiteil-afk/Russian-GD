#pragma once

#include <matjson.hpp>
#include <string>
#include <string_view>

namespace rucomment {
inline constexpr std::string_view spaces = " \t\r\n";
inline constexpr auto quotaError = "Лимит переводов MyMemory исчерпан. Попробуй позже.";

inline std::string_view trim(std::string_view text) {
    auto start = text.find_first_not_of(spaces);
    if (start == text.npos) return {};
    return text.substr(start, text.find_last_not_of(spaces) - start + 1);
}

// MyMemory limits the UTF-8 query, not its URL-encoded representation, to 500 bytes.
inline size_t queryLength(std::string_view text) {
    constexpr size_t limit = 500;
    if (text.size() <= limit) return text.size();
    // Keep sentences intact when there is a natural break in the second half.
    auto sentence = text.find_last_of(".!?", limit - 1);
    if (sentence != text.npos && sentence >= limit / 2 && spaces.find(text[sentence + 1]) != spaces.npos)
        return sentence + 1;
    auto boundary = text.find_last_of(spaces, limit);
    if (boundary != text.npos && boundary > 0) return boundary;
    size_t end = limit;
    while (end && (static_cast<unsigned char>(text[end]) & 0xc0) == 0x80) --end;
    return end;
}

inline geode::Result<std::string> readReply(matjson::Value const& reply, std::string_view original) {
    auto const& status = reply["responseStatus"];
    // MyMemory sends a number on success but may send a string for an error.
    auto code = status.asInt().unwrapOr(0);
    if (status.isString()) {
        auto str = status.asString().unwrap();
        if (str == "200") code = 200;
        if (str == "403") code = 403;
        if (str == "429") code = 429;
    }
    if (code == 429 || reply["quotaFinished"].asBool().unwrapOr(false)) return geode::Err(quotaError);
    if (code == 403 && reply["responseDetails"].asString().unwrapOr("") == "PLEASE SELECT TWO DISTINCT LANGUAGES")
        return geode::Ok(std::string(original));
    if (code != 200) return geode::Err("Сервис не смог перевести комментарий. Попробуй позже.");

    auto text = reply["responseData"]["translatedText"].asString().unwrapOr("");

    // Decode once; the result is rendered literally, not parsed as game markup.
    static constexpr struct { std::string_view entity; char value; } entities[] = {
        {"&amp;", '&'}, {"&lt;", '<'}, {"&gt;", '>'}, {"&quot;", '"'},
        {"&apos;", '\''}, {"&#39;", '\''}, {"&#x27;", '\''}, {"&nbsp;", ' '}
    };
    for (size_t pos = text.find('&'); pos != text.npos; pos = text.find('&', pos + 1)) {
        for (auto [entity, value] : entities) {
            if (text.compare(pos, entity.size(), entity) == 0) {
                text.replace(pos, entity.size(), 1, value);
                break;
            }
        }
    }
    auto start = text.find_first_not_of(spaces);
    if (start == text.npos) return geode::Err("Сервис не вернул перевод.");
    text.erase(text.find_last_not_of(spaces) + 1);
    text.erase(0, start);
    return geode::Ok(std::move(text));
}
}
