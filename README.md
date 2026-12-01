# Cryptography Algorithms

A **practice repository** of cryptographic hash functions written from scratch in C++. No OpenSSL and no crypto library: messages are turned into bits, padded, split into blocks, and compressed with the round functions from the spec.

Covered here: **MD5** and **SHA-1**.

[![C++](https://img.shields.io/badge/C%2B%2B-Practice-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![MD5](https://img.shields.io/badge/Hash-MD5-111827)](https://www.rfc-editor.org/rfc/rfc1321)
[![SHA-1](https://img.shields.io/badge/Hash-SHA--1-1F6FEB)](https://csrc.nist.gov/publications/detail/fips/180/4/final)

---

## Topics covered

| Topic | Where it shows up |
| --- | --- |
| Cryptographic hash functions | Both programs turn any input file into a fixed-size digest |
| MD5 | `MD5/MD5.cpp` — 128-bit digest, 64 steps |
| SHA-1 | `SHA1/SHA1.cpp` — 160-bit digest, 80 steps |
| Merkle–Damgård style blocking | Message is processed in **512-bit** chunks |
| Padding | Append a `1` bit, zeros, then a **64-bit** length so the block ends on 512 bits |
| Initialization vector | Standard MD5 / SHA-1 starting words (`67452301`, `efcdab89`, …) |
| Round constants | MD5 `T[0..63]` and SHA-1 `K` for each group of 20 steps |
| Nonlinear round functions | Bitwise AND, OR, XOR, and NOT (`F`, `G`, `H`, `I`) |
| Circular shifts | Left rotates implemented on binary strings |
| Message schedule | SHA-1 expands 16 words into 80 with XOR and a rotate |
| Modular addition | 32-bit addition written as binary-string addition with carry |
| Endianness | MD5 reverses each digest word before the hex string |
| Encoding helpers | ASCII → 8-bit binary, hex ↔ binary |

Not in this repo: symmetric ciphers (AES, DES), public-key crypto (RSA, elliptic curves), signatures, HMAC, or key exchange. This set is hash functions only.

---

## Why these two

MD5 and SHA-1 are the usual first hash functions to implement by hand. The structure is the same idea both times — pad, split, mix, add back into the digest — and the details differ:

| | MD5 | SHA-1 |
| --- | --- | --- |
| Digest | 128 bits (4 words) | 160 bits (5 words) |
| Steps per block | 64 | 80 |
| Word expansion | Uses the 16 message words directly | Builds `W[16]…W[79]` |
| Extra step | Byte-swap each word before printing | Concatenates the five words |

Both read `input.txt` from the working directory and print the hex digest.

**Study use only.** MD5 and SHA-1 are broken for collision resistance. These programs are for learning the algorithms, not for passwords, signatures, or protecting data. Use SHA-256 or stronger in real software.

---

## Repository map

```text
Cryptography-algorithms/
├── MD5/
│   ├── MD5.cpp       # from-scratch MD5
│   └── input.txt     # sample: "Hi i am avinash"
└── SHA1/
    ├── SHA1.cpp      # from-scratch SHA-1
    └── input.txt     # sample: "abc"
```

`abc` is the classic SHA-1 test string. A correct SHA-1 of `abc` is `a9993e364706816aba3e25717850c26c9cd0d89d`. A correct MD5 of `Hi i am avinash` is `0ec6c06155e4fc3687b66e6754e8b13d`. This code is a practice port of the steps, written with bit strings rather than `uint32_t`, so treat the printed digest as the output of this implementation.

---

## How a hash runs

```text
input.txt
    │
    ▼
ASCII bytes → binary string
    │
    ▼
Pad to a multiple of 512 bits
    │
    ▼
For each 512-bit block
    MD5:  64 rounds of F/G/H/I, shifts, and T[i]
    SHA1: expand to 80 words, 80 rounds of F/G/H/I and K
    │
    ▼
Add the block result back into the IV
    │
    ▼
Hex digest on stdout
```

---

## Quick start

Requires a C++ compiler (`g++`). Run each program from its own folder so it finds `input.txt`.

```bash
git clone https://github.com/avinashdhakne/Cryptography-algorithms.git
cd Cryptography-algorithms

cd MD5
g++ MD5.cpp -o md5
./md5          # Windows: md5.exe

cd ../SHA1
g++ SHA1.cpp -o sha1
./sha1         # Windows: sha1.exe
```

Edit `input.txt`, then run again. The converters treat each character as a 7-bit ASCII value (0–127).

---

## What this practice demonstrates

- Reading a hash specification and turning it into code
- Bit-level thinking: padding, rotates, masks, and carry
- Why a hash is a fixed-size fingerprint of an arbitrary message
- The difference between a 4-word digest (MD5) and a 5-word digest (SHA-1)
- Keeping a learning implementation separate from a library you would ship

---

## Author

**Avinash Dhakne**  
GitHub: [@avinashdhakne](https://github.com/avinashdhakne)

---

## License

No license file is currently attached. Add an **MIT** (or similar) `LICENSE` if you want others to reuse the practice code.
