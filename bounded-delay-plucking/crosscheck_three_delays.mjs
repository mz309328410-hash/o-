// Independent BigInt cross-check: relative shifts, sliding-window coefficients,
// and a different branching order from verify_three_delays.cpp.
// Run: node crosscheck_three_delays.mjs [lo=13] [hi=34]
function certify(n) {
  let a = [1n];
  for (let r = 2; r <= n - 2; ++r) {
    let b = [], v = 0n;
    for (let j = 0; j < a.length + r - 1; ++j) {
      v += (a[j] ?? 0n) - (a[j-r] ?? 0n);
      b.push(v);
    }
    a = b;
  }
  const d = j => (a[j] ?? 0n) - (a[j-1] ?? 0n);
  const C = Math.floor((a.length - 1)/2), w = 2*n-3;
  const e = (x,y) => x+y-Number(y>x);
  const moves = Array.from({length:w+1}, () => []);
  for (let x=0; x<n; ++x)
    for (let y=0; y<n; ++y)
      if (x!==y) moves[e(x,y)].push([x,y]);

  let candidates=0, witnesses=0, nodes=0, splitWitnesses=0, maxNodes=0;
  for (let h=1; h<=w; ++h)
    for (let j=C+1; j<=C+h; ++j)
      for (let k=j+1; k<=C+h; ++k) {
        if (d(j-h)*d(k)<=d(j)*d(k-h)) continue;
        for (let p=0; p<=w-h; ++p) {
          const q=p+h, J=j+p, K=k+p;
          ++candidates;
          const U=Array.from({length:w+1}, (_,z)=>d(J-z));
          const V=Array.from({length:w+1}, (_,z)=>-d(K-z));
          const W=U.map((u,z)=>u+V[z]);
          for (const [i,l] of moves[p]) for (const [s,t] of moves[q]) {
            ++witnesses;
            const F=new Set([i,s]), P=new Set([i,l,s,t]);
            // -1 undecided, 0 excluded, 1 included in T.
            const state=Array(n).fill(-1);
            for (const y of P) state[y]=1;
            const columns = A => Array.from({length:n}, (_,y)=>{
              let c=0n;
              for (const x of F) if (x!==y) c+=A[e(x,y)];
              return c;
            });
            const cW=columns(W), cU=columns(U), cV=columns(V);
            function lower(A,c) {
              let score=0n;
              const rows=Array(n).fill(0n);
              for (let y=0; y<n; ++y) if (state[y]===1) score+=c[y];
              for (let x=0; x<n; ++x) if (!F.has(x) && state[x]!==0) {
                let row=0n;
                for (let y=0; y<n; ++y) if (x!==y && state[y]!==0) {
                  const z=A[e(x,y)];
                  if (z<0n || state[y]===1) row+=z;
                }
                rows[x]=row;
                const r=row<0n?row:0n;
                if (state[x]===1) score+=r;
                else if (c[x]+r<0n) score+=c[x]+r;
              }
              return [score,rows];
            }
            let local=0;
            function verify() {
              ++local;
              const [b,rows]=lower(W,cW);
              if (b>=0n || lower(U,cU)[0]>=0n || lower(V,cV)[0]>=0n)
                return true;
              // Choose the undecided column with greatest total absolute
              // weight in rows whose current lower bound is negative.
              let y=-1, best=-1n;
              for (let z=0; z<n; ++z) if (state[z]===-1) {
                let score=0n;
                for (let x=0; x<n; ++x)
                  if (x!==z && !F.has(x) && state[x]!==0 && rows[x]<0n) {
                    const w=W[e(x,z)];
                    score+=w<0n?-w:w;
                  }
                if (score>best) {best=score; y=z;}
              }
              if (y<0) return false;
              state[y]=0;
              const absent=verify();
              state[y]=1;
              const present=absent && verify();
              state[y]=-1;
              return absent && present;
            }
            if (!verify())
              throw new Error(JSON.stringify({n,p,q,J,K,i,l,s,t}));
            nodes+=local;
            if (local>1) ++splitWitnesses;
            maxNodes=Math.max(maxNodes,local);
          }
        }
      }
  return {n,candidates,witnesses,nodes,splitWitnesses,maxNodes};
}

const lo=Number(process.argv[2]??13), hi=Number(process.argv[3]??34);
if (!Number.isInteger(lo)||!Number.isInteger(hi)||lo<13||hi>34||lo>hi)
  throw new Error("use integers 13 <= lo <= hi <= 34");
for (let n=lo; n<=hi; ++n) console.log(JSON.stringify(certify(n)));
