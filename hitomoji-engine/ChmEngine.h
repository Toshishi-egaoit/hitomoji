// ChmEngine.h
// Copyright (C) 2026 by Hitomoji Project. All rights reserved.
#pragma once
#include <windows.h>
#include <cstdint>
#include <string>
#include <istream>
#include <functional>
#include <memory>
#include "utils.h"
#include "hitomoji.h"
#include "ChmCandidatePage.h"

class ChmRawInputStore;
class ChmConfig;
class ChmKeyEvent ;
class ChmL3KanjiDict ;
class ChmL3KanjiSelect ;
class ChmL3Helper ;

#define VK_HITOMOJI 0 // 仮想キーコード: マウスイベントなどの特殊用途

class ChmEngine {
public:
	enum class State {
		None = 1,
		Inputing ,
		Selecting,
	} ;

	// 毎回、新しい内蔵設定ストリームを取得する。原文は保持しない。
	using DefaultConfigLoader = std::function<std::unique_ptr<std::wistream>()>;
	explicit ChmEngine(DefaultConfigLoader defaultConfigLoader = {});
	~ChmEngine();

	// Activate/Deactivate
	BOOL Activate(std::istream& stream);
	void Deactivate();

	// ChmConfigの処理ヘルパ
	ChmConfig* GetConfig() const { return _pConfig; };
	BOOL InitConfig();
	std::wstring GetConfigFile() ; 
	std::wstring GetConfigPath() ; 
	
	// キーをIMEで処理すべきか判定
	BOOL IsKeyEaten(WPARAM wp);
	
	// IMEのON/OFF
	void ToggleIME() { _isON = !_isON; }
	void SetIME(BOOL fOpen) { _isON = fOpen; }

	BOOL IsON() const { return _isON; }
	BOOL HasComposition() { return (_state == State::Selecting || _state == State::Inputing); }
	BOOL CanUnFinish() const;
	BOOL UseUndoEditSession() const { return _useUndoEditSession; }
	LONG GetUndoDeleteLength() const { return static_cast<LONG>(_undoCommittedText.size()); }
	const std::wstring& GetUndoCommittedText() const { return _undoCommittedText; }
	BOOL ConsumeErrorRequest();
	void InvalidateUnFinishByKey(WPARAM wp);
	BOOL IsDirectInput(ChmFuncType tp) { return (tp == ChmFuncType::CharInputSpace) ; }
	State GetState() { return _state ;}
	std::wstring GetCompositionStr() ;
	LONG GetProvisionalLength() const;
	BOOL GetCandidatePage(ChmCandidatePage& page) const;

	BOOL UpdateComposition(const ChmKeyEvent& keyEvent, bool& pEndComposition);
	BOOL UpdateLayer2(const ChmKeyEvent& keyEvent, bool& pEndComposition);
	BOOL UpdateLayer3(const ChmKeyEvent& keyEvent, bool& pEndComposition, ChmCandidatePage* pCandidatePage);
	BOOL UpdateOther(const ChmKeyEvent& keyEvent, bool& pEndComposition);
	void PostUpdateComposition();
	void ResetStatus() ;

	static BOOL IsLayer2Function(ChmFuncType type);
	static BOOL IsLayer3Function(ChmFuncType type);

private:
	// Activate/Deactivateでの初期処理
	void _initLayer2();
	void _initLayer3();
	void _initL3Dict(std::istream& stream);

	// ASCII -> 全角 変換（v0.1.3 簡易実装）
	static std::wstring AsciiToWide(const std::wstring& src);
	void _FinishRaw(bool wide);
	static BOOL IsLayer3LeadingSymbol(wchar_t ch);
	static size_t CountLayer3LeadingSymbols(const std::wstring& src);

	void SetError(void) ;
	void _PrepareUnFinish();
	void _ClearUnFinish();
	void _ResetComposition();

	// --- static members ---
	ChmConfig* _pConfig;
	DefaultConfigLoader _defaultConfigLoader;

	State _state ;
	BOOL _isON;
	ChmRawInputStore* _pRawInputStore; // 入力されたローマ字列
	ChmL3KanjiDict* _pL3KanjiDict; // かな漢字変換辞書
	ChmL3KanjiSelect* _pL3KanjiSelect; // かな漢字変換中
	ChmL3Helper* _pL3Helper; // かな漢字変換の選択キー定義

	std::wstring _converted; // かな変換できた部分
	std::wstring _pending; // かなに変換できていない部分（残り）
	BOOL _useUndoEditSession;
	std::wstring _undoCommittedText;
	BOOL _hasErrorRequest;
};
