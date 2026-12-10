#pragma once

#ifndef _CONFIG_HPP_
#define _CONFIG_HPP_

#include "include/config.h"

#include <string>
#include <vector>
#include <unordered_map>

// need initialization
inline std::unordered_map<std::string, std::vector<std::string>> typeExtensions;
inline std::unordered_map<std::string, std::vector<std::string>> extensionMap;

template<typename KT, typename VT, typename CtxT>
inline int forEachMapValueVector(const std::unordered_map<KT, std::vector<VT>>& mp, const KT& keyValue, int (*runForVectorElemnt)(const CtxT&, const VT&) noexcept, const CtxT& context) {
    typename std::unordered_map<KT, std::vector<VT>>::const_iterator it;
    // may throw exception
    it = mp.find(keyValue);
    if(it != mp.end())
        for(const VT& valueValue : it->second)
            if(const int ret = runForVectorElemnt(context, valueValue);
            ret != 0)
                return ret;
    return 0;
}

template<typename KT, typename VT>
inline bool matchMap(const std::unordered_map<KT, std::vector<VT>>& mp, const KT& keyValue, const VT& matchValue) {
    static int (*testMatch)(const VT&, const VT&) noexcept = [](const VT& _matchValue, const VT& valueValue) noexcept {
        if(_matchValue == valueValue)
            return 1;
        return 0;
    };
    return forEachMapValueVector(mp, keyValue, testMatch, matchValue) == 1;
}

inline bool matchTypeExtension(const std::string& type, const std::string& matchExtension) {
    return matchMap(typeExtensions, type, matchExtension);
}
inline bool matchMappedExtension(const std::string& extension, const std::string& matchExtension) {
    return matchMap(extensionMap, extension, matchExtension);
}
inline bool matchTypeMappedExtension(const std::string& type, const std::string& matchExtension) {
    static int(*testMatchTypeExtension)(const std::string&, const std::string&) noexcept = [](const std::string& _matchExtension, const std::string& typeExtension) noexcept {
        return (int)matchMappedExtension(typeExtension, _matchExtension);
    };
    return forEachMapValueVector(typeExtensions, type, testMatchTypeExtension, matchExtension) == 1;
}

#endif