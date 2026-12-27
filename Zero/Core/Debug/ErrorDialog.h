#pragma once
#include <string_view>
#include <string>

namespace zero {

// エラーをダイアログで表示するクラス
class ErrorDialog {

public:

	// メッセージを表示する。閉じられるまで処理は戻らない
	static void Show(std::string_view message);
};

}
