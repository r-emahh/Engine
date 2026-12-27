#pragma once
#include <string>
#include <string_view>


namespace zero {

// UTF-8 の文字列を、Windows API 用の UTF-16 に変換する
std::wstring ToWide(std::string_view text);

}
