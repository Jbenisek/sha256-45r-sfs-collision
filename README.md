# A Semi-Free-Start Collision for 45-Round SHA-256

Jeremy Benisek (CyberAxe), Dariia Porechna, Mitchell Travers, Brian Carpenter, Pontus Olovsson, Damian Kuthoore, Jordan Newman.
Don't Panic Business Technologies / HashSmash team and co-op group. 25 December 2026.
Paper: `A_Semi-Free-Start_Collision_for_45-Round_SHA-256_Benisek_Porechna_Travers_Carpenter_Olovsson_Kuthoore_Newman_v1.0_2026-12-25.pdf` (LaTeX source `paper.tex`, LNCS class in `source/`). Contact: jb@dontpanic.biz, @cyberaxe on X.

A concrete, bit-exact semi-free-start (SFS) collision for the unmodified NIST FIPS 180-4 SHA-256 compression
function reduced to its first 45 rounds: one freely chosen 256-bit chaining value and two distinct 512-bit message
blocks whose 45-round outputs agree, including the Davies-Meyer feed-forward. The two blocks agree on their first six
message words W[0..5] and on three interior zero-difference words W[11], W[13], W[14]; they differ on 7 of 16 input
words (W[6..10, 12, 15]). Across the 45 expanded schedule words, 14 are active (W[6..10, 12, 15..21, 30]) and 31 carry
zero difference. The internal states diverge after round 7, differ through round 30, and are identical again after
round 31 through round 45, so the pair collides for every round count 31 <= r <= 45 and diverges at round 46.
This is a result on the round-reduced compression function with a freely chosen chaining value; full 64-round
SHA-256 is unaffected (a 19-round margin remains).

The construction extends the independent 44-round b = 6 differential architecture of Bybay44343 by one round
(Pure Triple-Zero schedule words, a bit-exact gauge invariance on W[5], and a round-22/23 algebraic filter in the
GPU search); the paper gives the full trail, the discovery run and the comparison with every prior 40 to 44-round
SFS witness (0/8 shared chaining-value words, 0/32 shared message words). Previous published marks: 39 steps
(Li, Liu, Wang, EUROCRYPT 2024, ePrint 2024/349), 40 and 43 steps (Zhao, Wang, Hu, Zhang, Wang, ePrint 2026/3415),
44 rounds (Bybay44343, December 2026), and our own 41- and 42-round pairs
(https://github.com/Jbenisek/sha256-41r-sfs-collision, https://github.com/Jbenisek/sha256-42r-sfs-collision).

## Verify (two independent verifiers, no dependencies)

Python 3 standard library only - derives the SHA-256 constants from the primes and self-tests against `hashlib`:

```
python verify_sfs.py witnesses/witness_45r.json
```

C99 (zero dependencies):

```
gcc -O2 -std=c99 -Wall -Wextra -o verify_45r verify_45r_sfs.c
./verify_45r witnesses/witness_45r.json
```

Both print the differing schedule words, the rounds at which the states differ (7..30) and are equal (31..45),
and the common 45-round output
`e4a4bf11 06eb45ce f0f9c520 e928b179 f6f5238b 8ac2a584 16eca24d d10ab549`.

## Witness

`witnesses/witness_45r.json` holds the chaining value, the two message blocks and the 45-round output as 32-bit
words. `SHA256SUMS` lists every file in this repository.

## Images

`images/` holds the seven pages of the paper as PNG images with the title, authors and contact in the header
and footer, for sharing where PDF attachments are not accepted. Please credit the authors when sharing.

## License

The paper text and figures are released under CC BY 4.0; the verifiers and witness under Apache-2.0.
