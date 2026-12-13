# 五道 IMO 数论题的中文证明

这组笔记供竞赛自学和复盘使用。题意按 [mathlib 的 IMO 档案](https://github.com/leanprover-community/mathlib4/tree/master/Archive/Imo) 重述，标题链接到各题的 Lean 文件。下文为中文推导，未对这些文字证明进行 Lean 验证。第 4 题沿用了原文件中的乘积恒等式。

## 1 · [1959 年第 1 题](https://github.com/leanprover-community/mathlib4/blob/master/Archive/Imo/Imo1959Q1.lean)　消去变量

证明对每个自然数 $n$，分数 $\frac{21n+4}{14n+3}$ 都已最简。

分子和分母的一次项系数之比是 $3:2$。把分母乘以 3，分子乘以 2，再相减得到

$$
3(14n+3)-2(21n+4)=1.
$$

任何公因数都整除左边，故最大公因数为 1。这里也包含 $n=0$。

## 2 · [1964 年第 1 题](https://github.com/leanprover-community/mathlib4/blob/master/Archive/Imo/Imo1964Q1.lean)　找出完整周期

正整数 $n$ 取哪些值时，$2^n-1$ 或 $2^n+1$ 能被 7 整除？

写成 $n=3q+r$，其中 $0\le r<3$。因为 $2^3\equiv1\pmod7$，有 $2^n\equiv2^r\pmod7$。

| $r$ | $2^n$ 除以 7 的余数 |
|---|---|
| 0 | 1 |
| 1 | 2 |
| 2 | 4 |

因此减 1 的情形恰好取所有正的 3 的倍数。加 1 需要余数为 6，故无解。

## 3 · [1988 年第 6 题](https://github.com/leanprover-community/mathlib4/blob/master/Archive/Imo/Imo1988Q6.lean)　韦达跳跃

设 $a,b$ 为正整数，且 $k=(a^2+b^2)/(ab+1)$ 是整数。证明 $k$ 是完全平方数。

假设存在一个非平方的商 $k$。固定这个 $k$，在所有产生它的正整数对中选取 $a+b$ 最小的一对，交换顺序使 $a\ge b$。

把等式写成关于 $x$ 的方程

$$
x^2-kbx+b^2-k=0.
$$

已知一个根是 $a$，另一个根 $c=kb-a$ 也是整数，且 $ac=b^2-k$。关键在于证明 $0<c<b$。

- 若 $c=0$，则 $k=b^2$，矛盾。
- 若 $c<0$，令 $t=-c\ge1$。将它代入方程得 $t^2+b^2+k(bt-1)=0$。因 $bt\ge1$，左边严格为正，矛盾。
- 故 $c>0$，且 $c=(b^2-k)/a<b^2/a\le b$。

于是 $(b,c)$ 产生相同的商，而 $b+c<a+b$，与最小性矛盾。若允许自然数取零，任一变量为零时商直接等于另一个变量的平方。

## 4 · [2001 年第 6 题](https://github.com/leanprover-community/mathlib4/blob/master/Archive/Imo/Imo2001Q6.lean)　把大小关系变成因数

正整数 $a>b>c>d$ 满足

$$
ac+bd=(a+b-c+d)(-a+b+c+d).
$$

证明 $ab+cd$ 是合数。

令 $P=ab+cd,\ Q=ac+bd,\ R=ad+bc$。由

$$
P-Q=(a-d)(b-c)>0,\qquad Q-R=(a-b)(c-d)>0
$$

可知 $P>Q>R>0$。我们将找出 $P$ 的一个非平凡因数。

题设右边是 $(b+d)^2-(a-c)^2$，整理得 $a^2-ac+c^2=b^2+bd+d^2$。因此

$$
\begin{aligned}
PR&=ac(b^2+d^2)+bd(a^2+c^2)\\
&=ac(b^2+d^2)+bd(ac+b^2+bd+d^2)\\
&=Q(b^2+bd+d^2).
\end{aligned}
$$

取 $g=\gcd(P,Q)$。若 $g=1$，由 $Q\mid PR$ 得 $Q\mid R$，与 $0<R<Q$ 矛盾。因此 $1<g\le Q<P$，这个 $g$ 就是所求因数。

## 5 · [2019 年第 4 题](https://github.com/leanprover-community/mathlib4/blob/master/Archive/Imo/Imo2019Q4.lean)　阶乘何时超过乘积？

求满足下式的全部正整数对 $(k,n)$。

$$
k!=\prod_{i=0}^{n-1}(2^n-2^i).
$$

**答案为 $(1,1)$ 和 $(3,2)$。**

记 $v_2(m)$ 为正整数 $m$ 中因子 2 的个数。每一项 $2^i(2^{n-i}-1)$ 的括号里都是奇数，故右边恰含 $T_n=n(n-1)/2$ 个因子 2。逐层计数 2、4、8 等的倍数得

$$
T_n=v_2(k!)=\sum_{j\ge1}\left\lfloor k/2^j\right\rfloor
<\sum_{j\ge1}k/2^j=k.
$$

严格不等号来自足够大的 $j$ 对应的项。于是 $k\ge T_n+1$。另一方面，原式右边的每个因子都小于 $2^n$，故 $k!<2^{n^2}$。

**排除全部 $n\ge5$。** 证明 $(T_n+1)!>2^{n^2}$。起点为 $11!=39916800>33554432=2^{25}$。由 $T_{n+1}=T_n+n$，从 $n$ 到 $n+1$ 时，阶乘多乘了 $n$ 个至少为 12 的数，因此增长倍数满足

$$
\frac{(T_{n+1}+1)!}{(T_n+1)!}\ge12^n=3^n 2^{2n}>2^{2n+1}.
$$

最后一项正是 $2^{(n+1)^2}/2^{n^2}$，归纳完成。这与刚得到的阶乘上界矛盾。

**检查小值。** 阶乘在正整数上严格递增。

| $n$ | 右边 | 判断 |
|---|---:|---|
| 1 | 1 | $1!$ |
| 2 | 6 | $3!$ |
| 3 | 168 | $5!<168<6!$ |
| 4 | 20160 | $7!<20160<8!$ |

所以没有遗漏的解。
