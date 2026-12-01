# 素数平方偏移界 $A\le159$ 的反例

Erdős–Straus 猜想的一个素数平方子问题问，给定满足 Tier 3 条件的素数 $p$，能否总找到偏移 $A\equiv3\pmod4$、$A\le159$，使 $x=(p^2+A)/4$ 能作为 $4/p^2=1/x+1/y+1/z$ 的一个分母。原项目报告在 $p\le10^8$ 的检验范围内未发现反例。以下给出超出该范围的精确反例，并用同一方法排除另一个实例的全部 $A\le1000$。 [原项目第 5 问](https://github.com/CribaGIT/erdos-straus-solver/blob/7dc52eef10c6146b5a3dc6731651fceb396e4f1e/CONJECTURE.md#open-questions)

取

$$
p=99709148226684482723742470146995782597909281.
$$

$p$ 是模 $12$ 余 $1$ 的素数，且 $c=(p+3)/4=24927287056671120680935617536748945649477321$ 也是模 $3$ 余 $1$ 的素数，因此 $p$ 满足 Tier 3。对这个 $p$，每个 $A\in\{3,7,\ldots,159\}$ 都无解。

## 构造和证明

给定整数 $B\ge3$，记 $M_B$ 为 $2$ 与所有整除某个候选偏移 $A\in\{3,7,\ldots\}$、$A\le B$ 的奇素数的乘积。取正整数 $k$，令

$$
c=M_Bk+1,\qquad p=4M_Bk+1.
$$

若 $c,p$ 同为素数，则 $3\mid M_B$ 保证 $p\equiv1\pmod{12}$、$c\equiv1\pmod3$，而且 $c=(p+3)/4$。于是 $p$ 满足 Tier 3。对于任意候选 $A\le B$，$p$ 对 $A$ 的每个素因子都同余于 $1$，故 $\gcd(p,A)=1$ 且 $\left(\frac pA\right)=1$。前一篇笔记证明，若 $A$ 可行则必有 $\left(\frac pA\right)=-1$。这排除了全部候选偏移。 [雅可比符号判据的证明](README.md#二次互反律给出的必要条件)

以下参数给出两组素数。第一行正是上面的反例。第二行用同一个判据排除全部 $A\le1000$。

| $B$ | $k$ | $c$ 的素性证书底数 | $p$ 的素性证书底数 |
| ---: | ---: | ---: | ---: |
| $159$ | $108$ | $61$ | $61$ |
| $1000$ | $897$ | $6$ | $373$ |

## 核验素性

每个待证素数 $n$ 的 $n-1$ 都有已知的完整分解。对 $c$，$n-1=M_Bk$。对 $p$，$n-1=4M_Bk$。$M_B$ 的素因子由不超过 $B$ 的候选偏移试除得到，$108=2^2\cdot3^3$，$897=3\cdot13\cdot23$。

脚本对表中相应底数 $g$ 检查

$$
g^{n-1}\equiv1\pmod n,\qquad
\gcd\bigl(g^{(n-1)/\ell}-1,n\bigr)=1
\quad\text{对每个素数 }\ell\mid n-1.
$$

这些条件构成确定性的素性证书。若 $s$ 是 $n$ 的任一素因子，则 $g$ 模 $s$ 的阶整除 $n-1$。第二组条件排除它整除任一 $(n-1)/\ell$，所以该阶就是 $n-1$，从而 $s-1\ge n-1$。这迫使 $s=n$。脚本另外检查 Tier 3 条件，以及 $p$ 对每个候选偏移的素因子的同余。

从仓库根目录运行以下命令即可复核两组证书。脚本只用 Python 标准库。

~~~sh
python3 erdos-straus-prime-square-shifts/verify_bounded_shift.py
~~~

## 任意固定界的条件性推论

Dickson 的线性素数猜想会推出，对任意固定 $B$ 都存在上述形式的反例。两条线性式 $M_Bk+1$ 和 $4M_Bk+1$ 没有固定素除子，因为 $k=0$ 时二者均为 $1$。若 Dickson 猜想成立，就有正整数 $k$ 使两式同时取素数值。这将排除所有统一的有限偏移界。目前确定核验的是表中的两个界。Erdős–Straus 原猜想询问的是允许任意分母时的分解。 [Green 与 Tao 对 Dickson 猜想的表述](https://annals.math.princeton.edu/wp-content/uploads/annals-v171-n3-p08-p.pdf) · [Erdős 第 242 题](https://www.erdosproblems.com/242)

本笔记由 OpenAI Codex 推导、撰写并运行脚本核验。
