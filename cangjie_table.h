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
            {L'p', L'心'}, {L'q', L'手'}, {L'r', L'口'}, {L's', L'尸'}, {L't', L'廿'},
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
            {L"b",    std::vector<wchar_t>{L'月', L'且'}},
            {L"c",    std::vector<wchar_t>{L'金', L'八'}},
            {L"d",    std::vector<wchar_t>{L'木', L'寸'}},
            {L"e",    std::vector<wchar_t>{L'水', L'又'}},
            {L"f",    std::vector<wchar_t>{L'火', L'小'}},
            {L"g",    std::vector<wchar_t>{L'土', L'士'}},
            {L"h",    std::vector<wchar_t>{L'竹', L'千'}},
            {L"i",    std::vector<wchar_t>{L'戈', L'廣'}},
            {L"j",    std::vector<wchar_t>{L'十', L'卜'}},
            {L"k",    std::vector<wchar_t>{L'大', L'病'}},
            {L"l",    std::vector<wchar_t>{L'中', L'巾'}},
            {L"m",    std::vector<wchar_t>{L'一', L'工'}},
            {L"n",    std::vector<wchar_t>{L'弓', L'乙'}},
            {L"o",    std::vector<wchar_t>{L'人', L'入'}},
            {L"p",    std::vector<wchar_t>{L'心', L'七'}},
            {L"q",    std::vector<wchar_t>{L'手', L'才'}},
            {L"r",    std::vector<wchar_t>{L'口', L'品'}},
            {L"s",    std::vector<wchar_t>{L'尸', L'耳'}},
            {L"t",    std::vector<wchar_t>{L'廿', L'草'}},
            {L"u",    std::vector<wchar_t>{L'山', L'凵'}},
            {L"v",    std::vector<wchar_t>{L'女', L'巛'}},
            {L"w",    std::vector<wchar_t>{L'田', L'囗'}},
            {L"y",    std::vector<wchar_t>{L'卜', L'亠'}},
            {L"oi",   std::vector<wchar_t>{L'他', L'代', L'俄'}},
            {L"hqi",  std::vector<wchar_t>{L'我', L'找'}},
            {L"omr",  std::vector<wchar_t>{L'合', L'哈', L'舍'}},
            {L"tbc",  std::vector<wchar_t>{L'典', L'共', L'黃'}},
            {L"yr",   std::vector<wchar_t>{L'占', L'點', L'店'}}
        };

        auto it = table.find(code);
        return (it != table.end()) ? it->second : std::vector<wchar_t>{};
    }
};