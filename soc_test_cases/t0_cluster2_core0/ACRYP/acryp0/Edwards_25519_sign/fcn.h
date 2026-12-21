#ifndef _FCN_H_
#define _FCN_H_

#include "nuclei_sdk_hal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifdef DEBUG
#define debug(argc,argv...) ({printf(argc,##argv);})
#else
#define debug(argc,argv...)
#endif

typedef  int32_t mbedtls_mpi_sint;
typedef uint32_t mbedtls_mpi_uint;
typedef struct mbedtls_mpi
{
    int s;              /*!<  Sign: -1 if the mpi is negative, 1 otherwise */
    size_t n;           /*!<  total # of limbs  */
    mbedtls_mpi_uint *p;          /*!<  pointer to limbs  */
} mbedtls_mpi;

typedef struct
{
    mbedtls_mpi X;          /*!< The X coordinate of the ECP point. */
    mbedtls_mpi Y;          /*!< The Y coordinate of the ECP point. */
    mbedtls_mpi Z;          /*!< The Z coordinate of the ECP point. */
} mbedtls_ecp_point;

typedef struct
{
    mbedtls_mpi X;          /*!< The X coordinate of the ECP point. */
    mbedtls_mpi Y;          /*!< The Y coordinate of the ECP point. */
    mbedtls_mpi Z;          /*!< The Z coordinate of the ECP point. */
    mbedtls_mpi T;          /*!< The T coordinate of the ECP point. */
} mbedtls_ecp_point_xyzt;

typedef struct
{
    mbedtls_mpi P;              /*!< The prime modulus of the base field. */
    mbedtls_mpi A;              /*!< For Short Weierstrass: \p A in the equation. For
                                     Montgomery curves: <code>(A + 2) / 4</code>. */
    mbedtls_mpi B;              /*!< For Short Weierstrass: \p B in the equation.
                                     For Montgomery curves: unused. */
    mbedtls_ecp_point G;        /*!< The generator of the subgroup used. */
    mbedtls_mpi N;              /*!< The order of \p G. */
    size_t pbits;               /*!< The number of bits in \p P.*/
    
} mbedtls_ecp_group;

#define N_LEN_ED25519_SPACE (10)
#define N_LEN_N             (8)
#define N_LEN_RR            ((N_LEN_N + 1) * 2 + 1)

#define N_LEN_D             (8)
#define N_LEN_GX            (8)
#define N_LEN_GY            (8)
#define N_LEN_GZ            (8)
#define N_LEN_GT            (8)
#define N_SIZE_KEY          (256)
#define N_LEN_KEY           (N_SIZE_KEY/32)

#define MOD_LEN         (20)
#define MMAC_LEN        (20)
#define MUL_LEN         (10)
#define MEXP_LEN        (10)

#define MOD_OP1_ADDR    (0)
#define MOD_OP2_ADDR    (MOD_OP1_ADDR + MOD_LEN)

#define MMAC_OP1_ADDR   (0)
#define MMAC_OP2_ADDR   (MMAC_OP1_ADDR + MMAC_LEN)
#define MMAC_OP3_ADDR   (MMAC_OP2_ADDR + MMAC_LEN)
#define MMAC_RES_ADDR   (MMAC_OP3_ADDR + MMAC_LEN)

#define MUL_OP1_ADDR    (0)
#define MUL_OP2_ADDR    (MUL_OP1_ADDR + MUL_LEN)
#define MUL_RES_ADDR    (MUL_OP2_ADDR + MUL_LEN)

/* ACRYP MEXP addr */
#define MEXP_A_ADDR         (0)
#define MEXP_E_ADDR         (MEXP_A_ADDR + MEXP_LEN)
#define MEXP_N_ADDR         (MEXP_E_ADDR + MEXP_LEN)
#define MEXP_RR_ADDR        (MEXP_N_ADDR + MEXP_LEN)
#define MEXP_RES_ADDR       (MEXP_RR_ADDR + 2 * MEXP_LEN)

#define ECC_N_ADDR          (0)
#define ECC_RR_ADDR         (10)
#define ECC_D_ADDR          (30)
#define ECC_N_M2_ADDR       (40)
#define ECC_GX_ADDR         (50)
#define ECC_GY_ADDR         (60)
#define ECC_GZ_ADDR         (70)
#define ECC_KEY_ADDR        (80)
#define ECC_GT_ADDR         (90)
#define ECC_QX_ADDR         (100)
#define ECC_QY_ADDR         (110)
#define ECC_QZ_ADDR         (120)
#define ECC_QT_ADDR         (130)

/** Generic error */
#define MBEDTLS_ERR_ERROR_GENERIC_ERROR       -0x0001
/** This is a bug in the library */
#define MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED -0x006E

/*
 * ECP error codes
 */
/** Bad input parameters to function. */
#define MBEDTLS_ERR_ECP_BAD_INPUT_DATA                    -0x4F80
/** The buffer is too small to write to. */
#define MBEDTLS_ERR_ECP_BUFFER_TOO_SMALL                  -0x4F00
/** The requested feature is not available, for example, the requested curve is not supported. */
#define MBEDTLS_ERR_ECP_FEATURE_UNAVAILABLE               -0x4E80
/** The signature is not valid. */
#define MBEDTLS_ERR_ECP_VERIFY_FAILED                     -0x4E00
/** Memory allocation failed. */
#define MBEDTLS_ERR_ECP_ALLOC_FAILED                      -0x4D80
/** Generation of random value, such as ephemeral key, failed. */
#define MBEDTLS_ERR_ECP_RANDOM_FAILED                     -0x4D00
/** Invalid private or public key. */
#define MBEDTLS_ERR_ECP_INVALID_KEY                       -0x4C80
/** The buffer contains a valid signature followed by more data. */
#define MBEDTLS_ERR_ECP_SIG_LEN_MISMATCH                  -0x4C00
/** Operation in progress, call again with the same parameters to continue. */
#define MBEDTLS_ERR_ECP_IN_PROGRESS                       -0x4B00

/** An error occurred while reading from or writing to a file. */
#define MBEDTLS_ERR_MPI_FILE_IO_ERROR                     -0x0002
/** Bad input parameters to function. */
#define MBEDTLS_ERR_MPI_BAD_INPUT_DATA                    -0x0004
/** There is an invalid character in the digit string. */
#define MBEDTLS_ERR_MPI_INVALID_CHARACTER                 -0x0006
/** The buffer is too small to write to. */
#define MBEDTLS_ERR_MPI_BUFFER_TOO_SMALL                  -0x0008
/** The input arguments are negative or result in illegal output. */
#define MBEDTLS_ERR_MPI_NEGATIVE_VALUE                    -0x000A
/** The input argument for division is zero, which is not allowed. */
#define MBEDTLS_ERR_MPI_DIVISION_BY_ZERO                  -0x000C
/** The input arguments are not acceptable. */
#define MBEDTLS_ERR_MPI_NOT_ACCEPTABLE                    -0x000E
/** Memory allocation failed. */
#define MBEDTLS_ERR_MPI_ALLOC_FAILED                      -0x0010

#define MAX_LEN(A, B)                                     ({uint16_t x = A;uint16_t y = B;x >= y ? x : y;})

#define ciL                                               (sizeof(mbedtls_mpi_uint))       /* chars in limb  */
#define biL                                               (ciL << 3)               /* bits  in limb  */
#define biH                                               (ciL << 2)               /* half limb size */

/*
 * Convert between bits/chars and number of limbs
 * Divide first in order to avoid potential overflows
 */
#define BITS_TO_LIMBS(i)                                  ( (i) / biL + ( (i) % biL != 0 ) )
#define CHARS_TO_LIMBS(i)                                 ( (i) / ciL + ( (i) % ciL != 0 ) )
/* Get a specific byte, without range checks. */
#define GET_BYTE( X, i )                                  ( ( ( X )->p[( i ) / ciL] >> ( ( ( i ) % ciL ) * 8 ) ) & 0xff )
#define MBEDTLS_MPI_MAX_SIZE                              1024     /**< Maximum number of bytes for usable MPIs. */
#define MBEDTLS_MPI_MAX_BITS                              ( 8 * MBEDTLS_MPI_MAX_SIZE )

void uint_endian_switch( uint32_t *x, uint16_t len );
void ed25519_sign(uint8_t *signature, uint8_t *pri, uint8_t *message, uint32_t len);

#endif
