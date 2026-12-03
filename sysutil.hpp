
#pragma once
#include <string>
#include <filesystem>
#include <limits.h>
#include <unistd.h>

#include <iostream>
#include <array>
#include <cstddef>



class sysutil
{
public:
    static std::string get_executable_path() {
        char result[PATH_MAX];
        ssize_t count = readlink("/proc/self/exe", result, PATH_MAX);
        if (count == -1) {
            throw std::runtime_error("Failed to get executable path");
        }
        return std::string(result, count);
    }

    static std::string get_executable_directory() {
        std::string exe_path = get_executable_path();
        return std::filesystem::path(exe_path).parent_path().string();
    }

    static std::string get_executable_name() {
        std::string exe_path = get_executable_path();
        return std::filesystem::path(exe_path).filename().string();
    }
};

// 2026/12/02 GEMINI made
// C++ 最小限の自作サンプルコード（C++17以降）
// 外部ライブラリを使わず、標準機能（constexpr とテンプレート）のみでコンパイル時暗号化を行うシンプルな実装例です。
template <std::size_t N, char Key>
class XorStr {
public:
    // コンパイル時に文字列をXOR暗号化して保持
    constexpr XorStr(const char (&str)[N]) : encrypted_{} {
        for (std::size_t i = 0; i < N; ++i) {
            encrypted_[i] = str[i] ^ (Key + static_cast<char>(i));
        }
    }

    // 実行時に復号して取得（スタック上に復号）
    std::array<char, N> decrypt() const {
        std::array<char, N> decrypted{};
        for (std::size_t i = 0; i < N; ++i) {
            decrypted[i] = encrypted_[i] ^ (Key + static_cast<char>(i));
        }
        return decrypted;
    }
private:
    std::array<char, N> encrypted_;
};

// 使いやすくするためのマクロ定義（__LINE__ をキーの一部にして文字列ごとにキーを変える）
#define UTIL_XORSTR(str) []() { \
    constexpr auto enc = XorStr<sizeof(str), static_cast<char>(__LINE__)>(str); \
    return enc.decrypt(); \
}().data()

