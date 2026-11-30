#ifndef __HI309X_PLAT_H__
#define __HI309X_PLAT_H__

#define HI309X_CHIP_VERSION_BASE 0x188003c4

typedef enum {
    CHIP_HI3093=1,
    CHIP_HI3095=2,
} hi309x_chip_version;

static inline hi309x_chip_version hi309x_get_chip_version(void)
{
    return (*(volatile unsigned int *)(HI309X_CHIP_VERSION_BASE) == 0x5a5a5a5a) ? CHIP_HI3095 : CHIP_HI3093;
}

#endif
