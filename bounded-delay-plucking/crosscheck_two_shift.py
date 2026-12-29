"""Independent direct-convolution and all-pairs ratio check for m=32..45."""
a = [1]
for m in range(2, 46):
    b = [0] * (len(a) + m - 1)
    for i, val in enumerate(a):
        for j in range(m):
            b[i + j] += val
    a = b
    if m < 32:
        continue
    def c(k):
        return a[k] if 0 <= k < len(a) else 0
    def delta(k):
        return c(k) - c(k - 1)
    bad = []
    for h in range(1, 2*m+2):
        pairs = [(-delta(j), delta(j-h))
                 for j in range((len(a)-1)//2+1, (len(a)-1)//2+h+1)]
        assert all(n >= 0 and d >= 0 for n,d in pairs)
        # All ordered pairs, not just adjacent ratios.
        if any(n*dd > nn*d for j,(n,d) in enumerate(pairs)
               for nn,dd in pairs[j+1:]):
            bad.append(h)
    print(m, bad)
    if m == 34:
        assert bad == [69]
        center = (len(a)-1+69)//2
        def mix(k):
            return c(k) + c(k-69)
        gap = mix(center-1)-mix(center)
        assert gap == mix(center+1)-mix(center) > 0
        assert gap == 3844588507799827389006184706915
        print("m=34 symmetric valley gap:", gap)
    elif m >= 35:
        assert not bad
