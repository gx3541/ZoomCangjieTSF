#pragma once
#include <string>
#include <vector>
#include <unordered_map>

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
        wchar_t lower = towlower(ch);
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

    // 實際編譯時可改為讀取外部 UTF-8 倉頡碼表檔
    std::vector<wchar_t> Lookup(const std::wstring& code) const {
        static const std::unordered_map<std::wstring, std::vector<wchar_t>> table = {
            {L"a",    {L'日', L'曰'}},
            {L"b",    {L'月', L'且'}},
            {L"c",    {L'金', L'八'}},
            {L"d",    {L'木', L'寸'}},
            {L"e",    {L'水', L'又'}},
            {L'f',    {L'火', L'小'}},
            {L"g",    {L'土', L'士'}},
            {L"h",    {L'竹', L'千'}},
            {L"i",    {L'戈', L'廣'}},
            {L"j",    {L'十', L'卜'}},
            {L"k",    {L'大', L'病'}},
            {L"l",    {L'中', L'巾'}},
            {L"m",    {L'一', L'工'}},
            {L"n",    {L'弓', L'乙'}},
            {L"o",    {L'人', L'入'}},
            {L"p",    {L'心', L'七'}},
            {L"q",    {L'手', L'才'}},
            {L"r",    {L'口', L'品'}},
            {L"s",    {L'尸', L'耳'}},
            {L"t",    {L'廿', L'草'}},
            {L"u",    {L'山', L'凵'}},
            {L"v",    {L'女', L'巛'}},
            {L"w",    {L'田', L'囗'}},
            {L"y",    {L'卜', L'亠'}},
            {L"oi",   {L'他', L'代', L'俄'}},
            {L"hqi",  {L'我', L'找'}},
            {L"omr",  {L'合', L'哈', L'舍'}},
            {L"tbc",  {L'典', L'共', L'黃'}},
            {L"yr",   {L'占', L'點', L'店'}}
        };

        auto it = table.find(code);
        if (it != table.end()) {
            return it->second;
        }
        return {};
    }
};