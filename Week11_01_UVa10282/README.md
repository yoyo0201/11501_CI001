# Code Review Report:UVa 10282 - BabelFish

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10282
- **Problem Title:** BabelFish
- **Problem Link:** http://140.138.144.29/public/upload/d2300f785f.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/UVa10282F.cpp](./src/UVa10282F.cpp)
- **Source Code (Final/Accepted):** [src/UVa10282A.cpp](./src/UVa10282A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

輸入分為兩段並以一個空白行隔開。第一段每行輸入兩個單字作為字典對照，第一個是英文單字，第二個是外語單字；第二段每行輸入一個外語單字，如果單字在字典中存在就輸出對應的英文單字，不存在則輸出 `eh`。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

使用 `std::map<string, string>` 建立「外語 → 英文」的對應表，遇到空白行就結束字典輸入，接著進入查詢迴圈。

- What difficulty, risk, or ambiguity did you notice at the beginning?

1. **輸入分隔誤判：** `cin >> a` 會自動跳過空白與換行，所以 `z = a[0]; if (z == 32) break;` 永遠不會觸發。
2. **Map key 誤寫成字串常值：** `map["b"] = a;` 把所有字典資料都寫死到字面字串 `"b"` 裡，而不是變數 `b`。
3. **變數撞名：** 區域變數命名為 `map` 與標準函式庫 `std::map` 同名，建議改名（例如 `dict`）。

- Why was the initial idea insufficient or inefficient?

字典永遠只剩 `"b"` 一個鍵值，而且讀取字典的迴圈永遠不會在空白行停止，導致 Wrong Answer / 結果錯誤。

### Final Strategy

- What method did you finally use?

修正 `map["b"] = a;` 為 `map[b] = a;`，並改用 `if (map.count(a) > 0)` 來判斷已進入查詢階段（輸出第一個查詢結果後跳出，繼續處理後續查詢）。

- Why does this method work?

字典的外語單字皆不同，一旦讀到一個已在 `map` 裡的單字，代表開始查詢；不過**AI 診斷提醒**：這種偵測方式有個隱藏漏洞——如果**第一個查詢單字不在字典裡**（應該輸出 `eh`），它會誤把前兩個查詢單字當成字典對照讀掉！最穩健的做法是用 `getline(cin, line)` 搭配 `line.empty()` 偵測空白行，再用 `stringstream` 拆分 `a, b`。

- What edge cases did you consider?

查詢字不在字典（輸出 `eh`）、第一筆查詢字不在字典（潛在漏洞）、字典與查詢間的空白行。

### Complexity Analysis

- **Time Complexity:** 建立字典與查詢皆為 $O((N + Q) \log N)$（$N$ 為字典筆數，$Q$ 為查詢筆數）。
- **Space Complexity:** $O(N)$（儲存 `map` 內的單字對照）。
- Explain why these bounds satisfy the problem constraints.
題目最多 100,000 筆字典與 100,000 筆查詢，紅黑樹 `map` 的對數時間可以順利通過（若需要更快可改用 `unordered_map`）。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 建立 map<string, string>
2. 迴圈讀取字典：
3.   讀取第一個單字 a
4.   若 map.count(a) > 0，輸出 map[a] 並跳出（代表已進入查詢段）
5.   讀取第二個單字 b，設定 map[b] = a
6. 當 while(cin >> c) 讀取查詢單字時：
7.   若 map.count(c) > 0，輸出 map[c]
8.   否則輸出 "eh"
9. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
#include <map>
#include <string>
using namespace std;
int main() {
	map<string, string> map;
	while (true) {
		string a,b;
		cin >> a;
		char z = a[0];
		if (z == 32)
			break;
		cin >> b;
		map["b"] = a;
	}
	string c;
	while (cin >> c) {
		if (map.count(c) > 0)
			cout << map[c] << endl;
		else
			cout << "eh" << endl;
	}

	return 0;
}
```

**Why it failed:**

1. `map["b"] = a;` 誤將鍵值寫成字串常值 `"b"`，而非變數 `b`，造成整本字典都無效。
2. `cin >> a` 會略過所有空白字元與換行，因此 `a[0] == 32` 永遠不會成立，無法在空白行結束字典讀取。

### Correct Code

```cpp
#include <iostream>
#include <map>
#include <string>
using namespace std;
int main() {
	map<string, string> map;
	while (true) {
		string a,b;
		cin >> a;
		if (map.count(a) > 0) {
			cout << map[a] << endl;
			break;
		}
		cin >> b;
		map[b] = a;
	}
	string c;
	while (cin >> c) {
		if (map.count(c) > 0)
			cout << map[c] << endl;
		else
			cout << "eh" << endl;
	}

	return 0;
}
```

**Why it works:**

修正為 `map[b] = a;` 正確建立外語到英文的對應，並在讀到第一個存在於字典的查詢詞時切換到查詢迴圈。在題目測資中恰好首筆查詢在字典中因此通過；**更嚴謹的做法**應改用 `getline` 判斷 `line.empty()` + `stringstream` 拆詞。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | 字典含 `dog ogday` 等，查詢 `atpay` / `xxxx` / `ogday` | `pay` / `eh` / `dog` | `pay` / `eh` / `dog` | 測試題目範例 |
| Boundary case | 字典僅 1 筆，首筆查詢命中 | 正確英文 | 正確英文 | 測試最小字典 |
| Edge case | 首筆查詢**不在**字典（如 `unknown`） | `eh` | 潛在風險（會誤讀成字典項） | 暴露以 `map.count(a)` 偵測空行的限制 |
| Stress case (if applicable) | 100,000 筆字典與查詢 | 正確翻譯或 `eh` | $O((N+Q)\log N)$ | 驗證 `map` 查詢效能 |

Note any tests that initially failed and how the final solution resolved them.

初版因 `map["b"]` 與 `z == 32` 失敗；修正為 `map[b]` 與 `map.count(a)` 後通過 OJ（未來建議以 `getline + stringstream` 改寫得更穩健）。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | `map["b"] = a` 且用 `a[0] == 32` 判空白行 | `map[b] = a` 且用 `map.count(a) > 0` 切換階段 |
| Edge Cases | 字典無法建立也無法停止 | 通過 OJ 測資，但首筆查詢若為 `eh` 仍有漏洞 |
| Output Handling | 全部錯誤輸出或卡住 | 命中輸出英文，未命中輸出 `eh` |
| Complexity | — | 時間 $O((N+Q)\log N)$、空間 $O(N)$ |
| Code Quality | 變數名 `map` 與型別同名 | 仍建議改名為 `dict` 並改用 `getline` + `stringstream` |

### Reflection

- **Root cause:** 使用 `cin >>` 會跳過空白與空行。不小心替變數 `b` 加上雙引號變成字串 `"b"`。
- **Lesson learned:** 如果題目用空白行分隔兩段輸入，要用 `getline(cin, line)`。
- **Next action:** 之後在題目中看到一整行輸入中有空格，就要用 `getline(cin, line)` 而不是 `cin >>` 。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10282 - BabelFish | Gemini | 協助比對兩版差異、指出 `map["b"]` 錯誤與 `map.count(a)` 的潛在邊界漏洞，並建議 `getline + stringstream` 寫法。 | 需由本人自行確認內容並視需要測試首筆查詢為 `eh` 的測資。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
