# 开放数学题 A–B–C 阶段性报告

这份审阅版汇总三个 AI Agent 对开放数学任务的阶段性探索，供读者复查计算、证明思路和未解决的步骤，也方便后续参与者接续工作。

[阅读综合阶段性报告（PDF）](open-math-abc-progress-report.pdf)

## 埃尔德什第 142 题（四项等差数列）

第一轮研究报告用于记录和复查四项等差数列子问题的探索过程，为后续研究提供参考。

[阅读第一轮研究报告（PDF）](erdos-142-four-term-round-1-report.pdf)

## 埃尔德什第 242 题（Erdős–Straus 猜想）

对素数平方的加法偏移子问题，证明了 $A=27$ 无解、$A=35$ 不可能最小，并给出最小偏移恰好为 $47$ 的素数实例。

[阅读证明和复核方法](erdos-straus-prime-square-shifts/README.md)

后续构造的 Tier 3 素数给出了偏移上界 $159$ 和 $1000$ 的反例。证书只需核验素性和小模数同余。

[阅读反例和素性证书](erdos-straus-prime-square-shifts/bounded-shift.md)

## Mertens 的随机稳定匹配猜想

证明一维环上每个固定半径 $r\ge2$ 都有同底数的指数概率上下界。对高维周期网格，证明指数衰减率存在，并给出表面积量级的对数误差。

[阅读证明（英文）](mertens-stable-matching/README.md)

对半径 $2$，进一步给出指数底数的代数方程和精确区间 $0.9731246901131<q<0.9731246901137$。

[阅读计算与复核方法（英文）](mertens-stable-matching/range-two-constant.md)

## Mlikota 的时间聚合识别猜想

对二阶平稳高斯自回归过程，证明任意长度的不重叠分块和都能唯一识别模型系数和创新方差，条件是原模型的动态根非零且分块后仍互异。

[阅读证明（英文）](temporal-aggregation-ar2/README.md)

进一步证明任意阶数的全实根模型可识别，并处理只有一对非实根的若干高阶情形。

[阅读高阶推广（英文）](temporal-aggregation-ar2/higher-order.md)

利用矩恒等式证明了三阶模型的剩余情形，并覆盖四阶模型只有一对非实根的情形。对更高阶模型，还给出了多对非实根时的充分条件。

[阅读低阶与单对非实根的证明（英文）](temporal-aggregation-ar2/complex-pair.md)

## 埃尔德什第 1016 题（全圈图）

证明五条弦的全圈图最多有 $40$ 个顶点，六条弦的全圈图最多有 $67$ 个顶点。构造与穷举共同确定了 $41$ 至 $67$ 个顶点时最少恰好需要六条弦。

[阅读五弦极值（英文）](erdos-1016-pancyclic/README.md) · [阅读六弦极值与复核程序（英文）](erdos-1016-pancyclic/six-chord-maximum.md)

## 埃尔德什第 488 题（倍数集的密度）

对任意固定 $C>1$，即使要求两个计数端点满足 $n<m\le Cn$，在 $n\le N$ 时可达到的最大密度倍数仍为 $\Theta_C(\log N/\log\log N)$。当端点的相对距离随 $N$ 缩小时，证明也给出统一的下界。

[阅读近邻尺度下的证明（英文）](erdos-488-nearby-scales/README.md)

## 带延迟的星形树多项式

证明只要最大初始延迟固定，叶子数充分大的星形树，其摘叶多项式就具有单峰系数。原论文询问的延迟取 $1,2,3$ 是其中一个情形。

[阅读证明（英文）](bounded-delay-plucking/README.md)

进一步证明，任取常数 $c<1/3$，当 $n$ 充分大且最大初始延迟不超过 $c\sqrt n$ 时，星形树的摘叶多项式仍然单峰。

[阅读增长延迟与尖锐平滑界的证明（英文）](bounded-delay-plucking/growing-delays.md)

对于原论文提出的三延迟星形树问题，解析估计与精确有限验证结合，现给出**全部叶子数、任意初始延迟取 1、2、3 的星形树摘叶多项式必为单峰**的计算机辅助证明。大规模由解析及有效平滑界覆盖，13–34 叶利用合法前缀的行列耦合下界与分支证书，0–12 叶穷举验证。此结论不外推至一般树或四种延迟，尚未进行 Lean 形式化或独立同行评审。

[阅读完整三延迟证明及复现方法（英文）](bounded-delay-plucking/three-delay-theorem.md) · [有效平滑界](bounded-delay-plucking/effective-cutoff-three-delays.md) · [35、36 叶证书](bounded-delay-plucking/legal-prefix-boundary.md)

## Knuth 的最少提案猜想

算出三名申请人面对任意数量公司时，延迟接受算法的提案次数分布相对统一排名的精确差值。又用符号枚举证明，只要各公司一致同意申请人各组的先后顺序、每组至多四人，任意规模的平衡市场都满足 Knuth 的猜想，并可判定何时取等号。

原有计算将五人组纳入至多两种公司排名的情形。2026 年 12 月 28 日，进一步以 C++ 精确整数多项式枚举核验至多三种排名的情形：42,126 组规范化配置中 54 组取等，其余严格大于基线；56 个前缀与此前 Python 实现逐系数一致。

**文献状态更新：** [Han Wu（2026年12月）已公开平衡市场猜想的证明及 Lean 代码](https://github.com/mimaowang/knuth-minimum-proposals)。这里进一步给出一个补充虚拟申请人的简短推论，得到任意申请人数不超过公司数的矩形市场的最小期望及等号条件。此前的有限枚举是独立复核，不应被视为首次解决一般猜想。

[阅读三人公式（英文）](knuth-minimum-proposals/README.md) · [阅读四人证明（英文）](knuth-minimum-proposals/four-applicants.md) · [阅读两种排名的五人证明（英文）](knuth-minimum-proposals/five-applicants-two-rankings.md)


[阅读三种排名的五人精确计算](knuth-minimum-proposals/five-applicants-three-rankings.md) · [阅读一般矩形市场推论](knuth-minimum-proposals/rectangular-markets.md)
