#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <cwctype>

class CangjieTable {
public:
    static wchar_t CharToRadical(wchar_t ch) {
        static const std::unordered_map<wchar_t, wchar_t> radicals = {
            {L'a', L'日'}, {L'b', L'月'}, {L'c', L'金'}, {L'd', L'木'}, {L'e', L'水'},
            {L'f', L'火'}, {L'g', L'土'}, {L'h', L'竹'}, {L'i', L'戈'}, {L'j', L'十'},
            {L'k', L'大'}, {L'l', L'中'}, {L'm', L'一'}, {L'n', L'弓'}, {L'o', L'人'},
            {L'p', L'心'}, {L'q', L'手'}, {L'r', L'口'}, {L's', L'屍'}, {L't', L'廿'},
            {L'u', L'山'}, {L'v', L'女'}, {L'w', L'田'}, {L'x', L'難'}, {L'y', L'卜'},
            {L'z', L'重'}
        };
        wchar_t lower = static_cast<wchar_t>(std::towlower(static_cast<wint_t>(ch)));
        auto it = radicals.find(lower);
        return (it != radicals.end()) ? it->second : 0;
    }

    static std::wstring CodeToRadicals(const std::wstring& code) {
        std::wstring out;
        for (wchar_t ch : code) {
            wchar_t r = CharToRadical(ch);
            if (r) out.push_back(r);
        }
        return out;
    }

    std::vector<wchar_t> Lookup(const std::wstring& code) const {
        static const std::unordered_map<std::wstring, std::vector<wchar_t>> table = {
            {L"a",    std::vector<wchar_t>{L'日', L'曰'}},
            {L"b",    std::vector<wchar_t>{L'月', L'朋'}},
            {L"c",    std::vector<wchar_t>{L'金', L'鑫'}},
            {L"d",    std::vector<wchar_t>{L'木', L'林'}},
            {L"e",    std::vector<wchar_t>{L'水', L'泉'}},
            {L"f",    std::vector<wchar_t>{L'火', L'炎'}},
            {L"g",    std::vector<wchar_t>{L'土', L'圭'}},
            {L"h",    std::vector<wchar_t>{L'竹', L'竿'}},
            {L"i",    std::vector<wchar_t>{L'戈', L'戎'}},
            {L"j",    std::vector<wchar_t>{L'十', L'千'}},
            {L"k",    std::vector<wchar_t>{L'大', L'太'}},
            {L"l",    std::vector<wchar_t>{L'中', L'串'}},
            {L"m",    std::vector<wchar_t>{L'一', L'丁'}},
            {L"n",    std::vector<wchar_t>{L'弓', L'弗'}},
            {L"o",    std::vector<wchar_t>{L'人', L'入'}},
            {L"p",    std::vector<wchar_t>{L'心', L'必'}},
            {L"q",    std::vector<wchar_t>{L'手', L'拜'}},
            {L'r',    std::vector<wchar_t>{L'口', L'品'}},
            {L"s",    std::vector<wchar_t>{L'屍', L'尺'}},
            {L"t",    std::vector<wchar_t>{L'廿', L'共'}},
            {L"u",    std::vector<wchar_t>{L'山', L'岳'}},
            {L"v",    std::vector<wchar_t>{L'女', L'好'}},
            {L"w",    std::vector<wchar_t>{L'田', L'由'}},
            {L"y",    std::vector<wchar_t>{L'卜', L'占'}},
            {L"oi",   std::vector<wchar_t>{L'休', L'伙', L'件'}},
            {L"hqi",  std::vector<wchar_t>{L'香', L'科'}},
            {L"omr",  std::vector<wchar_t>{L'今', L'合', L'命'}},
            {L"tbc",  std::vector<wchar_t>{L'青', L'靜', L'睛'}},
            {L"yr",   std::vector<wchar_t>{L'點', L'占', L'卓'}}
        };

        auto it = table.find(code);
        return (it != table.end()) ? it->second : std::vector<wchar_t>{};
    }
};