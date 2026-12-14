#define _GNU_SOURCE
#include <unistd.h>
#include <sys/syscall.h>
#include <stdint.h>
#include "psprecomp/cpu.h"
#include "psprecomp/recomp_rt.h"
#include "psprecomp/dispatch.h"

/* Implementacion de memfd_create compatible con Android API 24+ */
int memfd_create(const char *name, unsigned int flags) {
    return (int)syscall(__NR_memfd_create, name, flags);
}

void psp_at_003F8E44(void) { psp_dispatch(0x003F8E44u); }
void psp_at_003F9C54(void) { psp_dispatch(0x003F9C54u); }
void psp_at_003FD650(void) { psp_dispatch(0x003FD650u); }
void psp_at_004041CC(void) { psp_dispatch(0x004041CCu); }
void psp_at_00406330(void) { psp_dispatch(0x00406330u); }
void psp_func_003E00D8(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0100(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0128(void) { psp_cpu.r[2] = 0; }
void psp_func_003E01A0(void) { psp_cpu.r[2] = 0; }
void psp_func_003E01F0(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0218(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0240(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0260(void) { psp_cpu.r[2] = 0; }
void psp_func_003E028C(void) { psp_cpu.r[2] = 0; }
void psp_func_003E02AC(void) { psp_cpu.r[2] = 0; }
void psp_func_003E02D0(void) { psp_cpu.r[2] = 0; }
void psp_func_003E02F4(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0318(void) { psp_cpu.r[2] = 0; }
void psp_func_003E033C(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0360(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0384(void) { psp_cpu.r[2] = 0; }
void psp_func_003E03A8(void) { psp_cpu.r[2] = 0; }
void psp_func_003E03CC(void) { psp_cpu.r[2] = 0; }
void psp_func_003E03F0(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0400(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0414(void) { psp_cpu.r[2] = 0; }
void psp_func_003E041C(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0448(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0474(void) { psp_cpu.r[2] = 0; }
void psp_func_003E04A8(void) { psp_cpu.r[2] = 0; }
void psp_func_003E04DC(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0510(void) { psp_cpu.r[2] = 0; }
void psp_func_003E053C(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0568(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0594(void) { psp_cpu.r[2] = 0; }
void psp_func_003E05A0(void) { psp_cpu.r[2] = 0; }
void psp_func_003E05C0(void) { psp_cpu.r[2] = 0; }
void psp_func_003E05F0(void) { psp_cpu.r[2] = 0; }
void psp_func_003E05F8(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0604(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0610(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0630(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0650(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0660(void) { psp_cpu.r[2] = 0; }
void psp_func_003E06B0(void) { psp_cpu.r[2] = 0; }
void psp_func_003E06BC(void) { psp_cpu.r[2] = 0; }
void psp_func_003E06E8(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0708(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0714(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0728(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0734(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0748(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0754(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0770(void) { psp_cpu.r[2] = 0; }
void psp_func_003E07D8(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0800(void) { psp_cpu.r[2] = 0; }
void psp_func_003E080C(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0838(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0850(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0868(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0874(void) { psp_cpu.r[2] = 0; }
void psp_func_003E08A0(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0A10(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0AC8(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0AD4(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0AE8(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0B04(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0B10(void) { psp_cpu.r[2] = 0; }
void psp_func_003E0B1C(void) { psp_cpu.r[2] = 0; }
