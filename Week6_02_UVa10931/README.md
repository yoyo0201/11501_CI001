# Code Review Report:UVa 10931 - Parity

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10931
- **Problem Title:** Parity
- **Problem Link:** http://140.138.144.29/public/upload/f3fd3fbff0.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/UVa10931F.cpp](./src/UVa10931F.cpp)
- **Source Code (Final/Accepted):** [src/UVa10931A.cpp](./src/UVa10931A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

持續讀取正整數 `a`，輸入 `0` 時結束。輸出 `a` 的二進位表示以及其 `1` 的個數，格式為 `The parity of <binary> is <count> (mod 2).`。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

原本想用 `<bitset>` 直接轉換成二進位字串並計算 `1` 的個數。

- What difficulty, risk, or ambiguity did you notice at the beginning?

`std::bitset<N>` 的 `N` 必須是編譯期常數，不能傳入執行期才算出來的變數 `n`；另外初版還漏掉兩個分號且重複宣告同名變數 `a`。

- Why was the initial idea insufficient or inefficient?

`UVa10931F.cpp` 無法通過編譯（Compile Error），且尚未撰寫任何輸出語句。

### Final Strategy

- What method did you finally use?

改用手動除以 2 取餘數：先計算二進位位數 `n`，宣告陣列 `b[n]`，從後往前填入 `a % 2` 同時累加 `1` 的個數 `d`，最後依格式輸出。

- Why does this method work?

對正整數 `a` 反覆取 `a % 2` 與 `a /= 2` 可依序得到由低位到高位的二進位位元，反向填入陣列即為正確順序，且與 `c == 1` 同步計數可得到總共有幾個 `1`。

- What edge cases did you consider?

最小正整數 `a = 1`、2 的冪（如 `a = 2, 16`）、結束條件 `0`、大整數 $2^{31} - 1$。

### Complexity Analysis

- **Time Complexity:** 每筆測資 $O(\log_2 a)$，最多 31 個位元。
- **Space Complexity:** $O(\log_2 a)$（儲存二進位位元的陣列 `b[n]`）。
- Explain why these bounds satisfy the problem constraints.
正整數 $a < 2^{31}$，最多只需要 31 位，時間與空間皆極小。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(cin >> a) 且 a != 0 時重複：
2.   d = 0, n = 0, t = a
3.   當 t >= 1 時重複：t /= 2, n++
4.   宣告陣列 b[n]
5.   從 i = n - 1 遞減到 0：
6.     c = a % 2
7.     若 c == 1，則 d++
8.     b[i] = c, a /= 2
9.   輸出 "The parity of "、陣列 b 的所有位元、" is "、d、" (mod 2)." 與換行
10. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
#include <bitset>
using namespace std;
int main(){
  int a,b,t,n;
  while(cin>>a){
    if(a==0)
      break;
    t=a;
    n=0
    while(t>=1){
      t=t/2;
      n++;
    }
    bitset<n> a{a}
    
  }
  
  return 0;
}
```

**Why it failed:**

1. `n=0` 與 `bitset<n> a{a}` 皆缺少分號 `;`。
2. `bitset<n>` 的長度必須是編譯期常數，不能使用執行期變數 `n`。
3. 變數名稱 `a` 與外層整數 `a` 重複宣告（遮蔽問題），且缺少輸出結果的程式碼。

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main(){
  int a,i,n,t,c,d;
  while(cin>>a){
    d=0;
  	if(a==0)
      break;
    n=0;
    t=a;
    while(t>=1){
      t=t/2;
      n=n+1;
    }
    int b[n];
    for(i=n-1;i>=0;i--){
      c=a%2;
      if(c==1)
        d++;
      b[i]=a%2;
      a=a/2;
    }
    cout<<"The parity of ";
    for(i=0;i<=n-1;i++){
      cout<<b[i];
    }
    cout<<" is "<<d<<" (mod 2)."<<endl;
  }
  return 0;
}
```

**Why it works:**

放棄動態長度的 `bitset`，改用手動除以 2 取餘數並反向存進陣列，完整輸出無前導零的二進位字串與 `1` 的數量。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `10` | `The parity of 1010 is 2 (mod 2).` | `The parity of 1010 is 2 (mod 2).` | 測試題目範例 |
| Boundary case | `1` | `The parity of 1 is 1 (mod 2).` | `The parity of 1 is 1 (mod 2).` | 測試最小正整數 |
| Edge case | `2` / `0` | `The parity of 10 is 1 (mod 2).` / （結束） | `The parity of 10 is 1 (mod 2).` / （結束） | 測試 2 的冪與終止條件 |
| Stress case (if applicable) | `2147483647` | `The parity of 1111111111111111111111111111111 is 31 (mod 2).` | `The parity of 1111111111111111111111111111111 is 31 (mod 2).` | 測試 `int` 最大正整數 |

Note any tests that initially failed and how the final solution resolved them.

初版因 `bitset<n>` 語法與分號錯誤無法編譯；改用手動進位轉換後即通過所有測資。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 嘗試用動態長度 `bitset<n>` | 手動除以 2 取餘數並統計 1 的個數 |
| Edge Cases | 無法編譯 | 可處理 `1` 到 $2^{31}-1$ |
| Output Handling | 尚未實作輸出 | 嚴格符合 `The parity of ... is ... (mod 2).` |
| Complexity | 無法編譯 | 時間 $O(\log_2 a)$、空間 $O(\log_2 a)$ |
| Code Quality | 漏分號、重複宣告 `a` | 可改用 `vector<int>` 或 `string` 取代非標準 VLA `int b[n]` |

### Reflection

- **Root cause:** 不熟悉 `bitset<N>` 的用法，且基本語法錯誤。
- **Lesson learned:** 手動用 `% 2` 與 `/ 2` 做進位制轉換較直接，不需要使用特定函式庫。
- **Next action:** 下次遇到二進位或任意進位題目，直接用 `% 2` 與 `/ 2` 做進位制轉換，不依賴特定函式庫。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10931 - Parity | Gemini | 協助分析 `bitset<n>` 編譯錯誤原因、比較兩版程式碼並提醒 VLA 可改用 `vector`。 | 需由本人自行確認內容、反思文字並核對測試案例。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
