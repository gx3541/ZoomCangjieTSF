#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <cwctype>

class CangjieTable {
public:
    static wchar_t CharToRadical(wchar_t ch) {
        static const std::unordered_map<wchar_t, wchar_t> radicals = []() {
            std::unordered_map<wchar_t, wchar_t> m;
            m.reserve(26);
            m.emplace(L'a', L'日');
            m.emplace(L'b', L'月');
            m.emplace(L'c', L'金');
            m.emplace(L'd', L'木');
            m.emplace(L'e', L'水');
            m.emplace(L'f', L'火');
            m.emplace(L'g', L'土');
            m.emplace(L'h', L'竹');
            m.emplace(L'i', L'戈');
            m.emplace(L'j', L'十');
            m.emplace(L'k', L'大');
            m.emplace(L'l', L'中');
            m.emplace(L'm', L'一');
            m.emplace(L'n', L'弓');
            m.emplace(L'o', L'人');
            m.emplace(L'p', L'心');
            m.emplace(L'q', L'手');
            m.emplace(L'r', L'口');
            m.emplace(L's', L'屍');
            m.emplace(L't', L'廿');
            m.emplace(L'u', L'山');
            m.emplace(L'v', L'女');
            m.emplace(L'w', L'田');
            m.emplace(L'x', L'難');
            m.emplace(L'y', L'卜');
            m.emplace(L'z', L'重');
            return m;
        }();

        const wchar_t lower = static_cast<wchar_t>(std::towlower(static_cast<wint_t>(ch)));
        const auto it = radicals.find(lower);
        return (it != radicals.end()) ? it->second : L'\0';
    }

    static std::wstring CodeToRadicals(const std::wstring& code) {
        std::wstring out;
        out.reserve(code.size());
        for (wchar_t ch : code) {
            const wchar_t r = CharToRadical(ch);
            if (r != L'\0') {
                out.push_back(r);
            }
        }
        return out;
    }

    std::vector<wchar_t> Lookup(const std::wstring& code) const {
        static const std::unordered_map<std::wstring, std::vector<wchar_t>> table = []() {
            std::unordered_map<std::wstring, std::vector<wchar_t>> t;
            t.reserve(32);
            t[L"a"]    = {L'日', L'曰'};
            t[L"b"]    = {L'月', L'朋'};
            t[L"c"]    = {L'金', L'鑫'};
            t[L"d"]    = {L'木', L'林'};
            t[L"e"]    = {L'水', L'泉'};
            t[L"f"]    = {L'火', L'炎'};
            t[L"g"]    = {L'土', L'圭'};
            t[L"h"]    = {L'竹', L'竿'};
            t[L"i"]    = {L'戈', L'戎'};
            t[L"j"]    = {L'十', L'千'};
            t[L"k"]    = {L'大', L'太'};
            t[L"l"]    = {L'中', L'串'};
            t[L"m"]    = {L'一', L'丁'};
            t[L"n"]    = {L'弓', L'弗'};
            t[L"o"]    = {L'人', L'入'};
            t[L"p"]    = {L'心', L'必'};
            t[L"q"]    = {L'手', L'拜'};
            t[L"r"]    = {L'口', L'品'};
            t[L"s"]    = {L'屍', L'尺'};
            t[L"t"]    = {L'廿', L'共'};
            t[L"u"]    = {L'山', L'岳'};
            t[L"v"]    = {L'女', L'好'};
            t[L"w"]    = {L'田', L'由'};
            t[L"y"]    = {L'卜', L'占'};
            t[L"oi"]   = {L'休', L'伙', L'件'};
            t[L"hqi"]  = {L'香', L'科'};
            t[L"omr"]  = {L'今', L'合', L'命'};
            t[L"tbc"]  = {L'青', L'靜', L'睛'};
            t[L"yr"]   = {L'點', L'占', L'卓'};
            return t;
        }();

        const auto it = table.find(code);
        return (it != table.end()) ? it->second : std::vector<wchar_t>{};
    }
};