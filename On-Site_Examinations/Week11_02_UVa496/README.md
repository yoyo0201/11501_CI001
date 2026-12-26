# Code Review Report:UVa 496 - Simply Subsets

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 496
- **Problem Title:** Simply Subsets
- **Problem Link:** http://140.138.144.29/public/upload/3c8ed0d12a.pdf
- **Language / Version:** C++
- **Submission Result:** Other（原未作答，AI協助後完成）
- **Source Code (Initial/Fail):** N/A（原未作答）
- **Source Code (Final/Accepted):** [src/UVa496A.cpp](./src/UVa496A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

持續讀取兩行整數集 A 與 B 直到 EOF，判斷兩個集合的關係並輸出對應文字：
完全相同 : `A equals B`
A 是 B 的子集 : `A is a proper subset of B`
B 是 A 的子集 : `B is a proper subset of A`
沒有共同元素 : `A and B are disjoint`
有交集但互不為子集 : `I'm confused!`

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

搭配 `getline`、`stringstream` 與 `std::set<int>` 處理。

- What difficulty, risk, or ambiguity did you notice at the beginning?

每行集合的元素個數不固定，且同一行中可能有重複元素（集合應去重），所以不能用固定次數的 `cin >>`。

- Why was the initial idea insufficient or inefficient?


### Final Strategy

- What method did you finally use?

用 `getline` 讀取兩行，各自以 `stringstream` 讀入所有整數放進 `set<int> A, B`；接著計算交集大小 `common`，再依 `common` 與 `A.size()`、`B.size()` 的關係分類輸出五種結果。

- Why does this method work?

`set<int>` 自動排序並去除重複元素，只要統計交集個數 `common` 就能完整區分所有 5 種集合關係（`common == A.size() == B.size()`、`common == A.size()`、`common == B.size()`、`common == 0`、其餘）。

- What edge cases did you consider?

集合中有重複數字、完全相同但輸入順序不同、只有一個共同元素、完全無交集。

### Complexity Analysis

- **Time Complexity:** 預計每組測資 $O((|A| + |B|) \log(|A| + |B|))$。
- **Space Complexity:** $O(|A| + |B|)$。
- Explain why these bounds satisfy the problem constraints.
使用 `set` 自動去重與 $O(\log n)$ 查詢非常適合本題。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(getline(cin, lineA) && getline(cin, lineB)) 時重複：
2.   用 stringstream 解析 lineA 放入 set A，解析 lineB 放入 set B
3.   計算 common = A 中同時出現在 B 的元素個數
4.   若 common == A.size() 且 common == B.size()，輸出 "A equals B"
5.   否則若 common == A.size()，輸出 "A is a proper subset of B"
6.   否則若 common == B.size()，輸出 "B is a proper subset of A"
7.   否則若 common == 0，輸出 "A and B are disjoint"
8.   否則輸出 "I'm confused!"
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
// 本題未作答，src/ 目錄內無程式碼檔案。
```

**Why it failed:**

未作答，尚未上傳任何版本程式碼。

### Correct Code

```cpp
#include <iostream>
#include <set>
#include <sstream>
#include <string>
using namespace std;

int main() {
    string lineA, lineB;
    while (getline(cin, lineA) && getline(cin, lineB)) {
        set<int> A, B;
        int x;
        stringstream ssA(lineA), ssB(lineB);
        while (ssA >> x)
            A.insert(x);
        while (ssB >> x)
            B.insert(x);

        int common = 0;
        for (int v : A) {
            if (B.count(v))
                common++;
        }

        if (common == static_cast<int>(A.size()) && common == static_cast<int>(B.size()))
            cout << "A equals B" << endl;
        else if (common == static_cast<int>(A.size()))
            cout << "A is a proper subset of B" << endl;
        else if (common == static_cast<int>(B.size()))
            cout << "B is a proper subset of A" << endl;
        else if (common == 0)
            cout << "A and B are disjoint" << endl;
        else
            cout << "I'm confused!" << endl;
    }
    return 0;
}
```

**Why it works:**

`set<int>` 自動去重，計算交集個數 `common` 後，所有 5 種集合關係剛好互斥且涵蓋全部可能。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `1 2 3` / `1 2 3 4` | `A is a proper subset of B` | - | 測試真子集 |
| Boundary case | `1 2` / `2 1` | `A equals B` | - | 測試順序不同但相等 |
| Edge case | `1 2` / `3 4` | `A and B are disjoint` | - | 測試互斥集合 |
| Stress case (if applicable) | `1 2 3` / `2 3 4` | `I'm confused!` | - | 測試部分重疊集合 |

Note any tests that initially failed and how the final solution resolved them.


## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 未作答 | 使用 `getline` + `stringstream` + `set<int>` |
| Edge Cases | 未作答 | 需考慮重複元素、集合順序不同與 5 種輸出字句 |
| Output Handling | 未作答 | 依交集數量輸出對應句子 |
| Complexity | — | 預計 $O((|A|+|B|)\log(|A|+|B|))$ |
| Code Quality | — | — |

### Reflection

- **Root cause:** 本題當週未完成作答。
- **Lesson learned:** 透過AI的協助學會了 `std::set` 與 `stringstream` 的相關用法。
- **Next action:** 將 `std::set` 與 `stringstream` 活用於以後的題目中。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 496 - Simply Subsets | Gemini | 因本題原未作答，協助整理題意。 | 待本人親自理解程式邏輯、編譯測試並上傳 OJ 驗證後更新狀態。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
