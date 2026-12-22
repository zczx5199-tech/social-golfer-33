# Checking the result by hand / 人手核對方法

NEW FILE. Use the table in `04_solutions/schedule_33_8rounds.csv`. No program is needed. 不需要任何程式。

## English

1. **Every round is complete.** In each round every number from 1 to 33 occurs once, in two groups of 4 and five groups of 5.
2. **The rotation.** Add 1 to every number, but 8→1, 16→9, 24→17, 32→25, and 33 stays. Round 1 becomes round 2, then 2→3, 3→4, 4→1. Round 5 becomes round 6, then 6→7, 7→8, 8→5. The order of groups, and of people in a group, does not matter. Check all eight.
3. **Nobody meets twice.** For each of the people 1, 9, 17, 25 and 33, write down everybody in the same group, round by round. No number may occur twice. By step 2 this covers everybody.
4. **Upper bound.** A round uses 2 × 6 + 5 × 10 = 62 pairs. There are 33 × 32 / 2 = 528 pairs. Nine rounds would need 558.

## 繁體中文

1. **每輪人齊。** 每一輪 1 至 33 各出現一次，共有兩組 4 人、五組 5 人。
2. **確認規律。** 每個號碼加 1，但 8→1、16→9、24→17、32→25，33 不變。第 1 輪應變成第 2 輪，然後 2→3、3→4、4→1。第 5 輪應變成第 6 輪，然後 6→7、7→8、8→5。組的次序和組內次序沒有關係。八個轉換都要查。
3. **沒有人重遇。** 分別查 1、9、17、25、33 號：逐輪抄下同組的人，任何號碼都不可出現兩次。由於第 2 步，查這 5 個人已代表所有人。
4. **上限。** 每輪用去 2 × 6 + 5 × 10 = 62 對。全部只有 33 × 32 ÷ 2 = 528 對。9 輪需要 558 對。

## Answers for step 3 / 第三步答案

| round | 1 | 9 | 17 | 25 | 33 |
|---|---|---|---|---|---|
| 1 | 5 9 13 33 | 1 5 13 33 | 3 18 28 31 | 2 4 11 26 | 1 5 9 13 |
| 2 | 7 16 30 31 | 15 21 24 | 11 13 20 | 8 22 23 28 | 2 6 10 14 |
| 3 | 23 24 26 29 | 2 8 31 32 | 10 16 22 | 5 19 20 30 | 3 7 11 15 |
| 4 | 3 10 25 32 | 11 18 23 | 2 24 27 30 | 1 3 10 32 | 4 8 12 16 |
| 5 | 8 18 20 27 | 3 6 16 19 | 21 25 29 33 | 17 21 29 33 | 17 21 25 29 |
| 6 | 2 19 21 28 | 4 7 10 20 | 5 6 23 32 | 12 15 31 | 18 22 26 30 |
| 7 | 4 14 15 17 | 12 28 30 | 1 4 14 15 | 6 7 18 24 | 19 23 27 31 |
| 8 | 6 11 12 22 | 14 25 27 | 7 8 19 26 | 9 14 27 | 20 24 28 32 |

Never met / 從未同組：1: none 沒有；9: 17 22 26 29；17: 9 12；25: 13 16；33: none 沒有。

This is allowed: the problem forbids meeting twice, not never meeting. 這是容許的，題目只禁止同組兩次。
