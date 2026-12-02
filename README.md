# LBYARCH MCO2: Dot Product Kernel (C vs. x86-64 Scalar SIMD)

## Project Overview

This project implements and benchmarks a double-precision vector dot product kernel in both **C** and **x86-64 assembly (MASM)** using scalar SIMD registers (`XMM0`, `XMM1`) and scalar SIMD floating-point instructions (`movsd`, `mulsd`, `addsd`):

$$sdot = \sum_{i=1}^{n} a_i b_i = a_1 b_1 + a_2 b_2 + \dots + a_n b_n$$

- **C Kernel (`dot_product_c.c`)**: Standard loop accumulating `A[i] * B[i]` into a `double` and storing the result at `*sdot`. Serves as the sanity-check answer key.
- **x86-64 Assembly Kernel (`dot_product_asm.asm`)**: Uses Windows x64 ABI (`ECX = n`, `RDX = A`, `R8 = B`, `R9 = sdot`) with scalar SIMD registers (`xmm0`, `xmm1`) and scalar SIMD instructions (`xorpd`, `movsd`, `mulsd`, `addsd`).
- **Driver (`main.c`)**: Allocates double-precision vectors `A` and `B`, initializes them with random values, times **only the kernel execution** over **20 runs** using `QueryPerformanceCounter`, verifies correctness of the x86-64 output against the C output, and tests vector sizes $n \in \{2^{20}, 2^{24}, 2^{30}\}$ (automatically falling back to $2^{29}$ or $2^{28}$ if $2^{30}$ exceeds available RAM).

---

## How to Build and Run (Visual Studio)

1. Open `LBYARCH_MCO2.sln` in **Visual Studio 2022** (ensure the **Desktop development with C++** workload is installed).
2. Set the platform to **`x64`**.
3. Build and run in **`Debug`** mode (`Ctrl + F5`) and record the output.
4. Switch the configuration to **`Release`** mode (`x64`), build and run (`Ctrl + F5`), and record the output.

---

## Comparative Execution Time (20-Run Average)

Average kernel-only execution times across 20 runs for vector sizes $2^{20}$, $2^{24}$, and $2^{28}$ ($2^{28}$ was used in place of $2^{30}$ to fit within system RAM).

### Debug Mode (`x64`)

| Vector Size ($n$) | C Kernel Avg Time (ms) | x86-64 Kernel Avg Time (ms) | Correctness Check |
| :--- | :--- | :--- | :--- |
| $2^{20}$ (1,048,576) | 2.223510 ms | 0.705090 ms | PASS |
| $2^{24}$ (16,777,216) | 28.603415 ms | 14.004430 ms | PASS |
| $2^{28}$ (268,435,456) | 478.779740 ms | 231.991575 ms | PASS |

### Release Mode (`x64`)

| Vector Size ($n$) | C Kernel Avg Time (ms) | x86-64 Kernel Avg Time (ms) | Correctness Check |
| :--- | :--- | :--- | :--- |
| $2^{20}$ (1,048,576) | 0.983450 ms | 0.509430 ms | PASS |
| $2^{24}$ (16,777,216) | 14.046395 ms | 16.007115 ms | PASS |
| $2^{28}$ (268,435,456) | 339.050175 ms | 263.288475 ms | PASS |
   
---

## Performance Analysis

1. **Debug Mode vs. Release Mode**:
   - In **Debug** mode (`/Od`), the C kernel does not optimize away stack loads/stores for loop variables (`i`, `sum`), whereas the hand-written x86-64 assembly kernel keeps the accumulator in `xmm0` and the index in `rax`. As a result, the x86-64 kernel is consistently **2.0× to 3.15× faster** than C (`0.71 ms` vs `2.22 ms` at $2^{20}$, `14.00 ms` vs `28.60 ms` at $2^{24}$, and `231.99 ms` vs `478.78 ms` at $2^{28}$).
   - In **Release** mode (`/O2`), MSVC optimizes the C kernel aggressively (register allocation, loop unrolling, and instruction scheduling), cutting C's runtime by ~2× at $2^{20}$ and $2^{24}$ (`0.98 ms` and `14.05 ms`). Consequently, the gap narrows significantly, with C slightly faster at $2^{24}$ (`14.05 ms` vs `16.01 ms`) and x86-64 faster at $2^{20}$ (`0.51 ms` vs `0.98 ms`) and $2^{28}$ (`263.29 ms` vs `339.05 ms`).
2. **Memory Bandwidth Bound**:
   - A dot product performs only 2 floating-point operations (`mulsd` + `addsd`) per 16 bytes loaded (`A[i]` and `B[i]`, 8 bytes each), giving a low arithmetic intensity of $0.125\text{ FLOP/byte}$.
   - For $n = 2^{20}$ (16 MiB total), data fits largely in L3 cache; for $n = 2^{24}$ (256 MiB) and $n = 2^{28}$ (4,096 MiB = 4 GiB, used in place of $2^{30}$ to fit within system RAM), both kernels are **memory-bandwidth bound**, so execution time scales roughly linearly with $n$ (16× more elements from $2^{24}$ to $2^{28}$ results in ~16–24× longer runtime).

---

## Screenshots

### C Kernel Output & Correctness Check
![image alt](https://github.com/CarlitoDebug/LBYARCH-MCO2/blob/27deb903445d285072061a90ec8fe74798a349e0/LBYARCH_MCO2/debug.jpg)

### x86-64 Assembly Kernel Output & Correctness Check
![image alt](https://github.com/CarlitoDebug/LBYARCH-MCO2/blob/3c03b1d7049daccff5d38f80da80aef658f1226b/LBYARCH_MCO2/release.jpg)


---

## Video Walkthrough (5–10 mins)

> *Insert link to your 5–10 minute video demonstrating source code, compilation, and execution of the C and x86-64 programs here.*
