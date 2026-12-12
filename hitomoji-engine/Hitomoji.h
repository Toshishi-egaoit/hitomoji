#pragma once

#define HM_VERSION L"0.6.2.2"

enum class ChmFuncType {
	None = 0,
	CharInput,          // 通常文字入力
	CharInputSpace,     // 空白文字の入力(Compositionがない場合用)
	CompFinish,         // 見たまま確定(ENTER)
	CompFinishHiragana, // ひらがな確定(Alt+Enter)
	ProvisionalFinish,  // 読みの先頭から1文字を変換対象外にする
	CompFinishKatakana, // カタカナ確定(Shift+Enter)
	CompFinishKey,      // キーどおり確定(TAB)
	CompFinishKeyWide,  // キーどおり確定ワイド(Shift+TAB)
	CompSelect,         // 選択開始(かな漢字変換)
	SelectInput,        // 選択
	SelectNextPage,     // 選択中の次ページ
	SelectPrevPage,     // 選択中の次ページ
	SelectCancel,       // 選択中のキャンセル
	SelectCancelAndInput, // 選択中のキャンセル後、同じキーを通常入力
	Cancel,             // キャンセル(ESC)
	Backspace,          // 後退(BS)
	UnFinish,           // 確定取消（将来）(CTRL+Z)
	ImeToggle,          // TSF に登録する IME オン／オフキー
	VersionInfo,        // バージョン表示
	ReloadIni,          // iniファイルのリロード
	CancelProvisionalFinish, // 最後の仮確定を1単位戻す
};
