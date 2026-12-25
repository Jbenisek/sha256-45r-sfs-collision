/*
 * verify_45r_sfs.c — Standalone zero-dependency C99 verifier for the 45-round SHA-256 SFS collision.
 * Compile & run: cc -O3 -std=c99 -Wall -Wextra verify_45r_sfs.c -o verify_45r_sfs && ./verify_45r_sfs
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

static const uint32_t K[64] = {
    0x428a2f98U,0x71374491U,0xb5c0fbcfU,0xe9b5dba5U,0x3956c25bU,0x59f111f1U,0x923f82a4U,0xab1c5ed5U,
    0xd807aa98U,0x12835b01U,0x243185beU,0x550c7dc3U,0x72be5d74U,0x80deb1feU,0x9bdc06a7U,0xc19bf174U,
    0xe49b69c1U,0xefbe4786U,0x0fc19dc6U,0x240ca1ccU,0x2de92c6fU,0x4a7484aaU,0x5cb0a9dcU,0x76f988daU,
    0x983e5152U,0xa831c66dU,0xb00327c8U,0xbf597fc7U,0xc6e00bf3U,0xd5a79147U,0x06ca6351U,0x14292967U,
    0x27b70a85U,0x2e1b2138U,0x4d2c6dfcU,0x53380d13U,0x650a7354U,0x766a0abbU,0x81c2c92eU,0x92722c85U,
    0xa2bfe8a1U,0xa81a664bU,0xc24b8b70U,0xc76c51a3U,0xd192e819U,0xd6990624U,0xf40e3585U,0x106aa070U,
    0x19a4c116U,0x1e376c08U,0x2748774cU,0x34b0bcb5U,0x391c0cb3U,0x4ed8aa4aU,0x5b9cca4fU,0x682e6ff3U,
    0x748f82eeU,0x78a5636fU,0x84c87814U,0x8cc70208U,0x90befffaU,0xa4506cebU,0xbef9a3f7U,0xc67178f2U
};
static inline uint32_t R(uint32_t x, int n){ return (x>>n)|(x<<(32-n)); }
static inline uint32_t S0(uint32_t x){ return R(x,2)^R(x,13)^R(x,22); }
static inline uint32_t S1(uint32_t x){ return R(x,6)^R(x,11)^R(x,25); }
static inline uint32_t s0(uint32_t x){ return R(x,7)^R(x,18)^(x>>3); }
static inline uint32_t s1(uint32_t x){ return R(x,17)^R(x,19)^(x>>10); }
static inline uint32_t Ch(uint32_t e,uint32_t f,uint32_t g){ return (e&f)^((~e)&g); }
static inline uint32_t Mj(uint32_t a,uint32_t b,uint32_t c){ return (a&b)^(a&c)^(b&c); }

int main(void){
    const uint32_t CV[8] = {0xde0a45f6U,0x5175fc1eU,0x07346bddU,0xbb28b0cdU,0xe8fa90cdU,0xacd555f1U,0x90148c48U,0xfaf0b8f5U};
    const uint32_t M1[16]= {0x75fefee1U,0x1dae56a0U,0x57c77c8fU,0x23c5c92dU,0xb32c10ebU,0x87e1f04fU,0x81a2b482U,0x47da730eU,
                            0x7f229611U,0x7266b3fdU,0xf580c425U,0xcf3a6a92U,0xb1c0c5c0U,0xc1e1eb5cU,0x71c58b84U,0x1939c467U};
    const uint32_t M2[16]= {0x75fefee1U,0x1dae56a0U,0x57c77c8fU,0x23c5c92dU,0xb32c10ebU,0x87e1f04fU,0x888a45e7U,0xab14d958U,
                            0xfed7ea29U,0xe0f568b5U,0x155f8370U,0xcf3a6a92U,0xb1c0c580U,0xc1e1eb5cU,0x71c58b84U,0x08c25c15U};
    const uint32_t HD[8] = {0xe4a4bf11U,0x06eb45ceU,0xf0f9c520U,0xe928b179U,0xf6f5238bU,0x8ac2a584U,0x16eca24dU,0xd10ab549U};

    int ndiff = 0; for(int i=0;i<16;i++) if(M1[i]!=M2[i]) ndiff++;
    uint32_t W1[46], W2[46];
    for(int i=0;i<16;i++){ W1[i]=M1[i]; W2[i]=M2[i]; }
    for(int t=16;t<46;t++){
        W1[t]=s1(W1[t-2])+W1[t-7]+s0(W1[t-15])+W1[t-16];
        W2[t]=s1(W2[t-2])+W2[t-7]+s0(W2[t-15])+W2[t-16];
    }
    uint32_t A[8], B[8], H1[8], H2[8];
    memcpy(A, CV, 32); memcpy(B, CV, 32);
    int first_diff=-1, last_diff=-1;
    for(int r=0;r<45;r++){
        uint32_t t1a=A[7]+S1(A[4])+Ch(A[4],A[5],A[6])+K[r]+W1[r], t2a=S0(A[0])+Mj(A[0],A[1],A[2]);
        A[7]=A[6];A[6]=A[5];A[5]=A[4];A[4]=A[3]+t1a;A[3]=A[2];A[2]=A[1];A[1]=A[0];A[0]=t1a+t2a;
        uint32_t t1b=B[7]+S1(B[4])+Ch(B[4],B[5],B[6])+K[r]+W2[r], t2b=S0(B[0])+Mj(B[0],B[1],B[2]);
        B[7]=B[6];B[6]=B[5];B[5]=B[4];B[4]=B[3]+t1b;B[3]=B[2];B[2]=B[1];B[1]=B[0];B[0]=t1b+t2b;
        if(memcmp(A,B,32)!=0){ if(first_diff<0) first_diff=r+1; last_diff=r+1; }
    }
    int eq_s = (memcmp(A,B,32)==0), eq_h = 1;
    for(int i=0;i<8;i++){ H1[i]=CV[i]+A[i]; H2[i]=CV[i]+B[i]; if(H1[i]!=H2[i] || H1[i]!=HD[i]) eq_h=0; }
    int tz_ok = (W1[11]==W2[11] && W1[13]==W2[13] && W1[14]==W2[14]);
    int q14_ok = 1; for(int t=31;t<45;t++) if(W1[t]!=W2[t]) q14_ok=0;
    printf("C99 INDEPENDENT FIPS-180-4 45-ROUND SFS CHECK: %s\n", (ndiff>0 && eq_s && eq_h && tz_ok && q14_ok) ? "PASS" : "FAIL");
    printf("  diff_input_words=%d/16 | TZ(11,13,14)=%d | Q14_quiet=%d | state_diff_rounds=%d..%d | dW[30]=+%08x dW[45]=%08x\n",
           ndiff, tz_ok, q14_ok, first_diff, last_diff, W1[30]-W2[30], W1[45]-W2[45]);
    printf("  H45(CV,M1) == H45(CV,M2) == %08x %08x %08x %08x %08x %08x %08x %08x\n",
           H1[0],H1[1],H1[2],H1[3],H1[4],H1[5],H1[6],H1[7]);
    return (ndiff>0 && eq_s && eq_h && tz_ok && q14_ok) ? 0 : 1;
}
