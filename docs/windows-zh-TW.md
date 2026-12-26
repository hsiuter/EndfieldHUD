# EndfieldHUD Windows 繁中版開發筆記

基準為上游 `97cab149`。這個分支沿用 Windows 的「跟隨系統」預設值，也保留既有使用者選擇的語言。台灣、香港、澳門與明示 Hant 的中文都共用同一組繁中翻譯，本次採台灣 Windows 用語。手動選擇繁體中文也會套用。macOS 的 Swift 版本維持原樣。

## 按一次快速鍵會發生什麼事？

1. [啟動入口](../windows/app/main.cpp) 確認只有一個執行個體，開啟 `%LOCALAPPDATA%\EndfieldHUD` 下的版本化資料目錄，再檢查資源。第二次啟動時會把參數轉交給已在執行的程式。這個分支沿用原版資料目錄，測試前請備份，避免直接拿日常資料試驗。
2. [事件處理](../windows/app/application_events.cpp) 將 Windows 全域快速鍵與鍵盤掛鉤收到的訊息交給同一套開關邏輯，並處理重複訊息。預設按 Ctrl 加反引號即可叫出桌面浮層。
3. [模組登錄表](../windows/app/module_owner.hpp) 把顯示、縮放、主題與輸入事件交給筆記、檔案暫存架、行事曆等模組。關閉時先停止接收輸入，轉場畫完才完成停用。開發新功能可從 [各模組的接合程式](../windows/app/areas) 讀起。
4. [浮層主控](../windows/app/overlay_host.cpp) 依可見性、更新需求與螢幕刷新節奏安排畫面。[繪圖器](../windows/native/renderer.cpp) 使用 Direct3D 11。若感覺卡頓，先分別量首次開啟、再次開啟、動畫播放與隱藏待機，才能分辨載入、繪圖和背景工作成本。
5. [帳號資料](../windows/modules/hypergryph_account_model.hpp) 依地區走森空島或 SKPORT 的 [HTTPS 請求](../windows/modules/hypergryph_account_api.cpp)。介面語言和帳號地區分開管理。繁中介面不會自動切換伺服器，也不保證外部服務回傳繁中。

## 翻譯與效能

[翻譯核心](../windows/core/localization.cpp) 以英文及簡中原文組合為索引，避免同一英文在不同情境下誤譯。上游字典由 Swift 資料產生，請保留產生檔。Windows 編譯時只套用 6 筆鍵盤提示修訂，將 Return 改為 Enter。保留原版的「字體」、「快捷鍵」、「滾動」與「點擊」。其中「點擊，或按 Enter 鍵」只改鍵名。若來源鍵消失，編譯會失敗，合併上游時即可發現。字典未收錄的繁中項目仍嘗試透過 ICU 轉換，失敗時保留簡中。

無參數且沒有左大括號的文字直接複製，省去逐位元組組字。含參數或可能有佔位符的文字仍走原本的驗證。使用 MSVC 19.44 x64 Release，在同一台電腦交錯執行新舊版本各七輪。每輪依序查詢 1,260 筆英文鍵不含左大括號的繁中翻譯，重複 1,000 次。中位數由 139.51 ms 降至 114.49 ms，耗時減少約 17.9%。這是第一版（6a27d48e）的測量結果，包含查表、字串回傳及當時的文案差異。沒有量測整體 FPS、啟動或常駐記憶體。

## 重現驗證

在專案根目錄用 Visual Studio 2022 的 x64 開發人員 PowerShell 執行。比較版本時，兩邊使用同一份 [測量程式](../windows/tools/benchmark_localization.cpp)。

```powershell
cmake -S windows -B build/tw -G "Visual Studio 17 2022" -A x64 -DEHUD_DEVELOPER_SYMBOLS=OFF
cmake --build build/tw --config Release --target localization_tests font_language_tests application_hotkey_display_tests -j 1
ctest --test-dir build/tw -C Release -R '^(localization|font_language|application_hotkey_display)_contracts$' --output-on-failure
cl /nologo /utf-8 /MT /O2 /std:c++20 /EHsc /Iwindows windows/tools/benchmark_localization.cpp build/tw/Release/hud_localization.lib /Fo:build/tw/bench.obj /Fe:build/tw/bench.exe
./build/tw/bench.exe
```

[原始碼授權](../LICENSE) 與 [素材說明](../CREDITS.md) 請分開看。遊戲美術、游標等素材不在 MIT 授權範圍內。這個分支未發布安裝檔，也未修改上游更新來源。
