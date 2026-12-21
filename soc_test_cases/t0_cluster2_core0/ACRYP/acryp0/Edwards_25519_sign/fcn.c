#include "fcn.h"

#define SHA512_BLOCK_SIZE 128

static const uint32_t ed25519_rr[N_LEN_RR] = {0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 1};
/* Constants used by ecp_use_ed25519() */
static const uint8_t ed25519_part_of_n[] = {
    0x14, 0xDE, 0xF9, 0xDE, 0xA2, 0xF7, 0x9C, 0xD6,
    0x58, 0x12, 0x63, 0x1A, 0x5C, 0xF5, 0xD3, 0xED,
};
static const uint8_t ed25519_b[] = {
    0x52, 0x03, 0x6C, 0xEE, 0x2B, 0x6F, 0xFE, 0x73,
    0x8C, 0xC7, 0x40, 0x79, 0x77, 0x79, 0xE8, 0x98,
    0x00, 0x70, 0x0A, 0x4D, 0x41, 0x41, 0xD8, 0xAB,
    0x75, 0xEB, 0x4D, 0xCA, 0x13, 0x59, 0x78, 0xA3,
};
static const uint8_t ed25519_g_x[] = {
    0x21, 0x69, 0x36, 0xD3, 0xCD, 0x6E, 0x53, 0xFE,
    0xC0, 0xA4, 0xE2, 0x31, 0xFD, 0xD6, 0xDC, 0x5C,
    0x69, 0x2C, 0xC7, 0x60, 0x95, 0x25, 0xA7, 0xB2,
    0xC9, 0x56, 0x2D, 0x60, 0x8F, 0x25, 0xD5, 0x1A,
};
static const uint8_t ed25519_g_y[] = {
    0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
    0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
    0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
    0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x58,
};

/* sqrt(-1) aka 2^((p-1)/4) */
static const uint8_t ed25519_sqrt_m1[] = {
    0x2B, 0x83, 0x24, 0x80, 0x4F, 0xC1, 0xDF, 0x0B,
    0x2B, 0x4D, 0x00, 0x99, 0x3D, 0xFB, 0xD7, 0xA7,
    0x2F, 0x43, 0x18, 0x06, 0xAD, 0x2F, 0xE4, 0x78,
    0xC4, 0xEE, 0x1B, 0x27, 0x4A, 0x0E, 0xA0, 0xB0,
};

uint32_t* acryp_ram = (uint32_t*) ACRYP0_RAM_BASE;   /*!< point to SRAM base address used by internal logic during computation */

/* mbedtls lib */
static void mbedtls_mpi_init( mbedtls_mpi *X );
static void mbedtls_ecp_point_init( mbedtls_ecp_point *pt );
static void mbedtls_ecp_point_init_xyzt( mbedtls_ecp_point_xyzt *pt );
static void mbedtls_ecp_group_init( mbedtls_ecp_group *group );
static void mbedtls_ecp_use_ed25519( mbedtls_ecp_group *grp );
static void mbedtls_mpi_free( mbedtls_mpi *X );
static void mbedtls_mpi_copy( mbedtls_mpi *X, const mbedtls_mpi *Y );
static void mbedtls_ecp_copy( mbedtls_ecp_point *P, const mbedtls_ecp_point *Q );
static int mbedtls_mpi_grow( mbedtls_mpi *X, size_t nblimbs );
static size_t mbedtls_clz( const mbedtls_mpi_uint x );
static int mbedtls_mpi_cmp_int( const mbedtls_mpi *X, mbedtls_mpi_sint z );
static int mbedtls_mpi_cmp_mpi( const mbedtls_mpi *X, const mbedtls_mpi *Y );
static size_t mbedtls_mpi_bitlen( const mbedtls_mpi *X );
static int mbedtls_mpi_get_bit( const mbedtls_mpi *X, size_t pos );
static void mbedtls_mpi_set_bit( mbedtls_mpi *X, size_t pos, uint8_t val );
static int mbedtls_mpi_lset( mbedtls_mpi *X, mbedtls_mpi_sint z );
static void mbedtls_mpi_resize_clear( mbedtls_mpi *X, size_t limbs );
static void mbedtls_ecp_set_zero_ext( mbedtls_ecp_point *pt );
static int mbedtls_mpi_shift_l( mbedtls_mpi *X, size_t count );
static int mbedtls_mpi_shift_r( mbedtls_mpi *X, size_t count );
static void mbedtls_mpi_bigendian_to_host( mbedtls_mpi_uint * const p, size_t limbs );
static mbedtls_mpi_uint mbedtls_mpi_uint_bigendian_to_host( mbedtls_mpi_uint x );
static mbedtls_mpi_uint mbedtls_mpi_uint_bigendian_to_host_c( mbedtls_mpi_uint x );
static void mbedtls_mpi_read_binary( mbedtls_mpi *X, const uint8_t *buf, size_t buflen );
static void mbedtls_mpi_read_binary_le( mbedtls_mpi *X, const uint8_t *buf, size_t buflen );
static void mbedtls_mpi_write_binary_le( const mbedtls_mpi *X, uint8_t *buf, size_t buflen );
static int mbedtls_ecp_point_write_binary( const mbedtls_ecp_group *grp, mbedtls_ecp_point *P, size_t *olen, uint8_t *buf, size_t buflen );
static void mbedtls_ecp_expand_ed25519( mbedtls_mpi *d, mbedtls_mpi *q, mbedtls_mpi *prefix );
static void mbedtls_mpi_sub_int( mbedtls_mpi *X, const mbedtls_mpi *A, mbedtls_mpi_sint b );
static int mbedtls_mpi_mod_int( mbedtls_mpi_uint *r, const mbedtls_mpi *A, mbedtls_mpi_sint b );
static void mbedtls_ecp_point_encode( const mbedtls_ecp_group *grp, mbedtls_mpi *q, const mbedtls_ecp_point *pt );
static int mbedtls_ecp_point_decode( const mbedtls_ecp_group *grp, mbedtls_ecp_point *pt, const mbedtls_mpi *q );
static int mbedtls_ecp_point_read_binary_edwards( const mbedtls_ecp_group *grp, mbedtls_ecp_point *pt, const uint8_t *buf, size_t ilen );
static mpi_uint mbedtls_mpi_sub_hlp( size_t n, mpi_uint *d, const mpi_uint *l, const mpi_uint *r );
static int mbedtls_mpi_sub_abs( mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B );
static int mbedtls_ecp_muladd_edwards(mbedtls_ecp_group *grp, mbedtls_ecp_point *R, const mbedtls_mpi *m, const mbedtls_ecp_point *P, const mbedtls_mpi *n, const mbedtls_ecp_point *Q );

/* Hardware accelerate driver */
static void mpi_sub_mpi( mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B );
static void mpi_mod_mpi( mbedtls_mpi *R, const mbedtls_mpi *A, const mbedtls_mpi *B );
static void mpi_add_mpi( mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B );
static void mpi_mul_mpi( mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B );
static void mpi_mul_mod( const mbedtls_ecp_group *grp, mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B );
static void mpi_sub_mod( const mbedtls_ecp_group *grp, mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B );
static void mpi_sub_int_mod( const mbedtls_ecp_group *grp, mbedtls_mpi *X, const mbedtls_mpi *A, mbedtls_mpi_uint c );
static int mpi_exp_mod( mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *E, const mbedtls_mpi *N, mbedtls_mpi *prec_RR );
static void ecp_mul_edxyz( mbedtls_ecp_group *grp, mbedtls_ecp_point *R, const mbedtls_mpi *m, const mbedtls_ecp_point *P);
static int ecp_mul_edxyzt( mbedtls_ecp_group *grp, mbedtls_ecp_point_xyzt *R, const mbedtls_mpi *m, const mbedtls_ecp_point *P);
static int ecp_add_edxyzt( mbedtls_ecp_group *grp, mbedtls_ecp_point_xyzt *R, mbedtls_ecp_point_xyzt *P, const mbedtls_ecp_point_xyzt *Q);
static int ecp_ptc_edxyzt( mbedtls_ecp_group *grp, mbedtls_ecp_point *R, const mbedtls_ecp_point_xyzt *P);
/*
 * Unallocate one MPI
 */
static void mbedtls_mpi_free( mbedtls_mpi *X )
{
    if( X == NULL )
        return;

    if( X->p != NULL )
    {
        memset( (uint8_t*)X->p, 0, X->n * ciL );
        free( X->p );
    }

    X->s = 1;
    X->n = 0;
    X->p = NULL;
}

/*
 * Enlarge to the specified number of limbs
 */
static int mbedtls_mpi_grow( mbedtls_mpi *X, size_t nblimbs )
{
    mbedtls_mpi_uint *p;

    if( X->n < nblimbs )
    {
        if( ( p = (mbedtls_mpi_uint*)calloc( nblimbs, ciL ) ) == NULL )
            return MBEDTLS_ERR_MPI_ALLOC_FAILED;

        if( X->p != NULL )
        {
            memcpy( p, X->p, X->n * ciL );
            memset( X->p, 0, X->n * ciL );
            free( X->p );
        }

        X->n = nblimbs;
        X->p = p;
    }
    return 0;
}

/* Resize X to have exactly n limbs and set it to 0. */
static void mbedtls_mpi_resize_clear( mbedtls_mpi *X, size_t limbs )
{
    if( limbs == 0 )
    {
        mbedtls_mpi_free( X );
        return;
    }
    else if( X->n == limbs )
    {
        memset( X->p, 0, limbs * ciL );
        X->s = 1;
        return;
    }
    else
    {
        mbedtls_mpi_free( X );
        mbedtls_mpi_grow( X, limbs );
    }
}

/*
 * Count leading zero bits in a given integer
 */
static size_t mbedtls_clz( const mbedtls_mpi_uint x )
{
    size_t j;
    mbedtls_mpi_uint mask = (mbedtls_mpi_uint) 1 << (biL - 1);

    for( j = 0; j < biL; j++ )
    {
        if( x & mask ) break;

        mask >>= 1;
    }

    return j;
}

/*
 * Set value from integer
 */
static int mbedtls_mpi_lset( mbedtls_mpi *X, mbedtls_mpi_sint z )
{
    if (0 != mbedtls_mpi_grow( X, 1 )) {
        return MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
    }
    memset( X->p, 0, X->n * ciL );

    X->p[0] = ( z < 0 ) ? -z : z;
    X->s    = ( z < 0 ) ? -1 : 1;
    return 0;
}

/*
 * Return the number of bits
 */
static size_t mbedtls_mpi_bitlen( const mbedtls_mpi *X )
{
    size_t i, j;

    if ( X->n == 0 )
        return( 0 );

    for ( i = X->n - 1; i > 0; i-- )
        if( X->p[i] != 0 )
            break;

    j = biL - mbedtls_clz( X->p[i] );

    return( ( i * biL ) + j );
}

/*
 * Left-shift: X <<= count
 */
static int mbedtls_mpi_shift_l( mbedtls_mpi *X, size_t count )
{
    size_t i, v0, t1;
    mbedtls_mpi_uint r0 = 0, r1;
    int ret;

    v0 = count / (biL);
    t1 = count & (biL - 1);

    i = mbedtls_mpi_bitlen( X ) + count;

    if ( X->n * biL < i )
        if (ret = mbedtls_mpi_grow( X, BITS_TO_LIMBS( i )) != 0) {
            return ret;
        }

    /*
     * shift by count / limb_size
     */
    if ( v0 > 0 ) {
        for ( i = X->n; i > v0; i-- )
            X->p[i - 1] = X->p[i - v0 - 1];

        for ( ; i > 0; i-- )
            X->p[i - 1] = 0;
    }

    /*
     * shift by count % limb_size
     */
    if ( t1 > 0 ) {
        for ( i = v0; i < X->n; i++ ) {
            r1 = X->p[i] >> (biL - t1);
            X->p[i] <<= t1;
            X->p[i] |= r0;
            r0 = r1;
        }
    }
    return 0;
}

/*
 * Right-shift: X >>= count
 */
static int mbedtls_mpi_shift_r( mbedtls_mpi *X, size_t count )
{
    size_t i, v0, v1;
    mbedtls_mpi_uint r0 = 0, r1;

    v0 = count /  biL;
    v1 = count & (biL - 1);

    if( v0 > X->n || ( v0 == X->n && v1 > 0 ) )
        return mbedtls_mpi_lset( X, 0 );

    /*
     * shift by count / limb_size
     */
    if( v0 > 0 )
    {
        for( i = 0; i < X->n - v0; i++ )
            X->p[i] = X->p[i + v0];

        for( ; i < X->n; i++ )
            X->p[i] = 0;
    }

    /*
     * shift by count % limb_size
     */
    if( v1 > 0 )
    {
        for( i = X->n; i > 0; i-- )
        {
            r1 = X->p[i - 1] << (biL - v1);
            X->p[i - 1] >>= v1;
            X->p[i - 1] |= r0;
            r0 = r1;
        }
    }

    return( 0 );
}

/*
 * Modulo: r = A mod b
 */
static int mbedtls_mpi_mod_int( mbedtls_mpi_uint *r, const mbedtls_mpi *A, mbedtls_mpi_sint b )
{
    size_t i;
    mbedtls_mpi_uint x, y, z;

    if( b == 0 )
        return( MBEDTLS_ERR_MPI_DIVISION_BY_ZERO );

    if( b < 0 )
        return( MBEDTLS_ERR_MPI_NEGATIVE_VALUE );

    /*
     * handle trivial cases
     */
    if( b == 1 )
    {
        *r = 0;
        return( 0 );
    }

    if( b == 2 )
    {
        *r = A->p[0] & 1;
        return( 0 );
    }

    /*
     * general case
     */
    for( i = A->n, y = 0; i > 0; i-- )
    {
        x  = A->p[i - 1];
        y  = ( y << biH ) | ( x >> biH );
        z  = y / b;
        y -= z * b;

        x <<= biH;
        y  = ( y << biH ) | ( x >> biH );
        z  = y / b;
        y -= z * b;
    }

    /*
     * If A is negative, then the current y represents a negative value.
     * Flipping it to the positive side.
     */
    if( A->s < 0 && y != 0 )
        y = b - y;

    *r = y;

    return( 0 );
}

static void mbedtls_mpi_sub_int( mbedtls_mpi *X, const mbedtls_mpi *A, mbedtls_mpi_sint b )
{

    mbedtls_mpi B;
    mbedtls_mpi_uint p[1];

    p[0] = ( b < 0 ) ? -b : b;
    B.s = ( b < 0 ) ? -1 : 1;
    B.n = 1;
    B.p = p;

    mpi_sub_mpi( X, A, &B );
}

/* Convert a big-endian byte array aligned to the size of mbedtls_mpi_uint
 * into the storage form used by mbedtls_mpi. */

static mbedtls_mpi_uint mbedtls_mpi_uint_bigendian_to_host_c( mbedtls_mpi_uint x )
{
    uint8_t i;
    uint8_t *x_ptr;
    mbedtls_mpi_uint tmp = 0;

    for( i = 0, x_ptr = (uint8_t*) &x; i < ciL; i++, x_ptr++ )
    {
        tmp <<= 8;
        tmp |= (mbedtls_mpi_uint) *x_ptr;
    }

    return( tmp );
}

static mbedtls_mpi_uint mbedtls_mpi_uint_bigendian_to_host( mbedtls_mpi_uint x )
{
    
    /* Fall back to C-based reordering if we don't know the byte order
     * or we couldn't use a compiler-specific builtin. */
    return( mbedtls_mpi_uint_bigendian_to_host_c( x ) );
}

static void mbedtls_mpi_bigendian_to_host( mbedtls_mpi_uint * const p, size_t limbs )
{
    mbedtls_mpi_uint *cur_limb_left;
    mbedtls_mpi_uint *cur_limb_right;
    if( limbs == 0 )
        return;

    /*
     * Traverse limbs and
     * - adapt byte-order in each limb
     * - swap the limbs themselves.
     * For that, simultaneously traverse the limbs from left to right
     * and from right to left, as long as the left index is not bigger
     * than the right index (it's not a problem if limbs is odd and the
     * indices coincide in the last iteration).
     */
    for( cur_limb_left = p, cur_limb_right = p + ( limbs - 1 );
         cur_limb_left <= cur_limb_right;
         cur_limb_left++, cur_limb_right-- )
    {
        mpi_uint tmp;
        /* Note that if cur_limb_left == cur_limb_right,
         * this code effectively swaps the bytes only once. */
        tmp             = mbedtls_mpi_uint_bigendian_to_host( *cur_limb_left  );
        *cur_limb_left  = mbedtls_mpi_uint_bigendian_to_host( *cur_limb_right );
        *cur_limb_right = tmp;
    }
}

/*
 * Compare signed values
 */
static int mbedtls_mpi_cmp_int( const mbedtls_mpi *X, mbedtls_mpi_sint z )
{
    mbedtls_mpi Y;
    mbedtls_mpi_uint p[1];

    *p  = ( z < 0 ) ? -z : z;
    Y.s = ( z < 0 ) ? -1 : 1;
    Y.n = 1;
    Y.p = p;

    return (mbedtls_mpi_cmp_mpi( X, &Y ));
}

/*
 * Copy the contents of Y into X.
 *
 * This function is not constant-time. Leading zeros in Y may be removed.
 *
 * Ensure that X does not shrink. This is not guaranteed by the public API,
 * but some code in the bignum module relies on this property, for example
 * in mpi_exp_mod().
 */
static void mbedtls_mpi_copy( mbedtls_mpi *X, const mbedtls_mpi *Y )
{
    size_t i;

    if( X == Y )
        return;

    if( Y->n == 0 )
    {
        if( X->n != 0 )
        {
            X->s = 1;
            memset( X->p, 0, X->n * ciL );
        }
        return;
    }

    for( i = Y->n - 1; i > 0; i-- )
        if( Y->p[i] != 0 )
            break;
    i++;

    X->s = Y->s;

    if( X->n < i )
    {
        mbedtls_mpi_grow( X, i );
    }
    else
    {
        memset( X->p + i, 0, ( X->n - i ) * ciL );
    }

    memcpy( (uint8_t *)X->p, (uint8_t *)Y->p, i * ciL );
}

/*
 * Get a specific bit
 */
static int mbedtls_mpi_get_bit( const mbedtls_mpi *X, size_t pos )
{
    if( X->n * biL <= pos )
        return( 0 );

    return( ( X->p[pos / biL] >> ( pos % biL ) ) & 0x01 );
}

/*
 * Set a bit to a specific value of 0 or 1
 */
static void mbedtls_mpi_set_bit( mbedtls_mpi *X, size_t pos, uint8_t val )
{
    size_t off = pos / biL;
    size_t idx = pos % biL;

    if( val != 0 && val != 1 )
        return;

    if( X->n * biL <= pos )
    {
        if( val == 0 )
            return;

        mbedtls_mpi_grow( X, off + 1 );
    }

    X->p[off] &= ~( (mbedtls_mpi_uint) 0x01 << idx );
    X->p[off] |= (mbedtls_mpi_uint) val << idx;
}

/*
 * Import X from unsigned binary data, little endian
 *
 * This function is guaranteed to return an MPI with exactly the necessary
 * number of limbs (in particular, it does not skip 0s in the input).
 */
static void mbedtls_mpi_read_binary_le( mbedtls_mpi *X, const uint8_t *buf, size_t buflen )
{
    size_t i;
    size_t const limbs = CHARS_TO_LIMBS( buflen );

    /* Ensure that target MPI has exactly the necessary number of limbs */
    mbedtls_mpi_resize_clear( X, limbs );

    for( i = 0; i < buflen; i++ )
        X->p[i / ciL] |= ((mbedtls_mpi_uint) buf[i]) << ((i % ciL) << 3);
}

/*
 * Import X from unsigned binary data, big endian
 *
 * This function is guaranteed to return an MPI with exactly the necessary
 * number of limbs (in particular, it does not skip 0s in the input).
 */
static void mbedtls_mpi_read_binary( mbedtls_mpi *X, const uint8_t *buf, size_t buflen )
{
    size_t const limbs    = CHARS_TO_LIMBS( buflen );
    size_t const overhead = ( limbs * ciL ) - buflen;
    uint8_t *Xp;

    /* Ensure that target MPI has exactly the necessary number of limbs */
    mbedtls_mpi_resize_clear( X, limbs );

    /* Avoid NULL source or destination argument, even if buflen is 0. */
    if ( buflen != 0 ) {
        Xp = (uint8_t*) X->p;
        memcpy( (uint8_t *)(Xp + overhead), (uint8_t *)buf, buflen );

        mbedtls_mpi_bigendian_to_host( X->p, limbs );
    }
}

/*
 * Set point to zero.
 */
static void mbedtls_ecp_set_zero_ext( mbedtls_ecp_point *pt )
{
    mbedtls_mpi_lset( &pt->X , 0 );
    mbedtls_mpi_lset( &pt->Y , 1 );
    mbedtls_mpi_lset( &pt->Z , 1 );
}

/*
 * Copy the contents of a point
 */
static void mbedtls_ecp_copy( mbedtls_ecp_point *P, const mbedtls_ecp_point *Q )
{
    mbedtls_mpi_copy( &P->X, &Q->X );
    mbedtls_mpi_copy( &P->Y, &Q->Y );
    mbedtls_mpi_copy( &P->Z, &Q->Z );
}

/**
 * Helper for mbedtls_mpi subtraction.
 *
 * Calculate l - r where l and r have the same size.
 * This function operates modulo (2^ciL)^n and returns the carry
 * (1 if there was a wraparound, and 0 otherwise).
 *
 * d may be aliased to l or r.
 *
 * \param n             Number of limbs of d, l and r.
 * \param[out] d        The result of the subtraction.
 * \param[in] l         The left operand.
 * \param[in] r         The right operand.
 *
 * \retval              1 if there was a wraparound.
 *                      0 otherwise.
 */
static mpi_uint mbedtls_mpi_sub_hlp( size_t n,
                                     mpi_uint *d,
                                     const mpi_uint *l,
                                     const mpi_uint *r )
{
    size_t i;
    mpi_uint c = 0, t, z;

    for( i = 0; i < n; i++ )
    {
        z = ( l[i] <  c );    t = l[i] - c;
        c = ( t < r[i] ) + z; d[i] = t - r[i];
    }

    return( c );
}

/*
 * Unsigned subtraction: X = |A| - |B|  (HAC 14.9, 14.10)
 */
static int mbedtls_mpi_sub_abs( mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B )
{
    size_t n;
    mbedtls_mpi_uint carry;

    for( n = B->n; n > 0; n-- )
        if( B->p[n - 1] != 0 )
            break;
    if( n > A->n )
    {
        /* B >= (2^ciL)^n > A */
        return MBEDTLS_ERR_MPI_NEGATIVE_VALUE;
    }

    mbedtls_mpi_grow( X, A->n );

    /* Set the high limbs of X to match A. Don't touch the lower limbs
     * because X might be aliased to B, and we must not overwrite the
     * significant digits of B. */
    if( A->n > n )
        memcpy( X->p + n, A->p + n, ( A->n - n ) * ciL );
    if( X->n > A->n )
        memset( X->p + A->n, 0, ( X->n - A->n ) * ciL );

    carry = mbedtls_mpi_sub_hlp( n, X->p, A->p, B->p );
    if ( carry != 0 ) {
        /* Propagate the carry to the first nonzero limb of X. */
        for( ; n < X->n && X->p[n] == 0; n++ )
            --X->p[n];
        /* If we ran out of space for the carry, it means that the result
         * is negative. */
        if ( n == X->n ) {
            return MBEDTLS_ERR_MPI_NEGATIVE_VALUE;
        }
        --X->p[n];
    }

    /* X should always be positive as a result of unsigned subtractions. */
    X->s = 1;
}

/*
 * Reduce a mbedtls_mpi mod p in-place, to use after mpi_add_mpi and mbedtls_mpi_mul_int.
 * We known P, N and the result are positive, so sub_abs is correct, and
 * a bit faster.
 */
#define MOD_ADD( N, grp_P )                                                       while( mbedtls_mpi_cmp_mpi( (N), grp_P ) >= 0 )                          mbedtls_mpi_sub_abs( (N), (N), grp_P )

static int mbedtls_ecp_muladd_edwards(mbedtls_ecp_group *grp, 
                       mbedtls_ecp_point *R,
                       const mbedtls_mpi *m, 
                       const mbedtls_ecp_point *P,
                       const mbedtls_mpi *n, 
                       const mbedtls_ecp_point *Q )
{
    size_t i;
    uint8_t bm, bn;
    mbedtls_ecp_point RP, RQ;
    mbedtls_ecp_point_xyzt KRP, KRQ, PROR;

    mbedtls_ecp_point_init( &RP );
    mbedtls_ecp_point_init( &RQ );
    mbedtls_ecp_point_init_xyzt( &KRP );
    mbedtls_ecp_point_init_xyzt( &KRQ );
    mbedtls_ecp_point_init_xyzt( &PROR );

    /* Read from P and Q before writing to R, in case P == R or Q == R */
    mbedtls_ecp_copy( &RP, P );
    mbedtls_ecp_copy( &RQ, Q );

    /* Set R to zero */
    mbedtls_ecp_set_zero_ext( R );

    /* RP.X, RP.Y, RQ.X, RQ.Y might be slightly larger than P, so reduce them */
    MOD_ADD( &RP.X, &grp->P );
    MOD_ADD( &RP.Y, &grp->P );
    MOD_ADD( &RQ.X, &grp->P );
    MOD_ADD( &RQ.Y, &grp->P );

    ecp_mul_edxyzt(grp, &KRP, m, &RP);
    ecp_mul_edxyzt(grp, &KRQ, n, &RQ);

    ecp_add_edxyzt(grp, &PROR, &KRP, &KRQ);

    /*grow length out of ecp_ptc_edxyzt */
    mbedtls_mpi_grow(&R->X,16);
    mbedtls_mpi_grow(&R->Y,16);
    mbedtls_mpi_grow(&R->Z,16);

    ecp_ptc_edxyzt(grp, R, &PROR);

    return( 0 );
}

/*
 * Compare signed values
 */
static int mbedtls_mpi_cmp_mpi( const mbedtls_mpi *X, const mbedtls_mpi *Y )
{
    size_t i, j;

    for( i = X->n; i > 0; i-- )
        if( X->p[i - 1] != 0 )
            break;

    for( j = Y->n; j > 0; j-- )
        if( Y->p[j - 1] != 0 )
            break;

    if( i == 0 && j == 0 )
        return( 0 );

    if( i > j ) return(  X->s );
    if( j > i ) return( -Y->s );

    if( X->s > 0 && Y->s < 0 ) return(  1 );
    if( Y->s > 0 && X->s < 0 ) return( -1 );

    for( ; i > 0; i-- )
    {
        if( X->p[i - 1] > Y->p[i - 1] ) return(  X->s );
        if( X->p[i - 1] < Y->p[i - 1] ) return( -X->s );
    }
    return 0;
}

static void mpi_mul_mod( const mbedtls_ecp_group *grp, mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B )
{
    mpi_mul_mpi( X, A, B );
    
    mpi_mod_mpi( X, X, &grp->P );
}

static void mpi_sub_mod( const mbedtls_ecp_group *grp, mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B )
{
    mpi_sub_mpi( X, A, B );
    while( X->s < 0 && mbedtls_mpi_cmp_int( (X), 0 ) != 0 )
        mpi_add_mpi( X, X, &grp->P );
}

static void mpi_sub_int_mod( const mbedtls_ecp_group *grp, mbedtls_mpi *X, const mbedtls_mpi *A, mbedtls_mpi_uint c )
{
    mbedtls_mpi_sub_int( X, A, c );
    while( X->s < 0 && mbedtls_mpi_cmp_int( (X), 0 ) != 0 )
        mpi_add_mpi( X, X, &grp->P );
}

static int mpi_exp_mod( mbedtls_mpi *X, const mbedtls_mpi *A,
                                const mbedtls_mpi *E, const mbedtls_mpi *N,
                                mbedtls_mpi *prec_RR )
{
    int ret = MBEDTLS_ERR_ERROR_CORRUPTION_DETECTED;
	mbedtls_mpi M;
	uint32_t N_len_a, N_len_e, N_len_n;
	mpi mexp_a, mexp_e, mexp_n, mexp_rr;
	uint32_t field = ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP;

    /* ACRYP GFP need N odd */
    if( mbedtls_mpi_cmp_int( N, 0 ) <= 0 || ( N->p[0] & 1 ) == 0 )
        return( ret = MBEDTLS_ERR_MPI_BAD_INPUT_DATA );

    if( mbedtls_mpi_cmp_int( E, 0 ) < 0 )
        return( ret = MBEDTLS_ERR_MPI_BAD_INPUT_DATA );

    if( mbedtls_mpi_bitlen( E ) > MBEDTLS_MPI_MAX_BITS ||
        mbedtls_mpi_bitlen( N ) > MBEDTLS_MPI_MAX_BITS )
        return ( ret = MBEDTLS_ERR_MPI_BAD_INPUT_DATA );

    mbedtls_mpi_init( &M );
    mpi_mod_mpi(&M, A ,N);

    if( mbedtls_mpi_cmp_int(&M, 0 ) < 0 )
        return( ret = MBEDTLS_ERR_MPI_BAD_INPUT_DATA );

    memset((uint8_t *)&acryp_ram[MEXP_A_ADDR], 0, MEXP_LEN * 6 * 4);

    N_len_a = M.n;
    N_len_e = E->n;
    N_len_n = N->n;

    /* copy to ACRYP SRAM */
    memcpy((uint8_t *)&acryp_ram[MEXP_A_ADDR], (uint8_t *)M.p,  N_len_a * 4);
    memcpy((uint8_t *)&acryp_ram[MEXP_E_ADDR], (uint8_t *)E->p, N_len_e * 4);
    memcpy((uint8_t *)&acryp_ram[MEXP_N_ADDR], (uint8_t *)N->p, N_len_n * 4);

    mexp_a.n = N_len_a;
    mexp_a.p = &acryp_ram[MEXP_A_ADDR];
    mexp_e.n = N_len_e;
    mexp_e.p = &acryp_ram[MEXP_E_ADDR];
    mexp_n.n = N_len_n;
    mexp_n.p = &acryp_ram[MEXP_N_ADDR];

    mexp_rr.n = ((N_len_n + 1) * 2 + 1);
    memset(&acryp_ram[MEXP_RR_ADDR], 0, (mexp_rr.n - 1) * 4);
    acryp_ram[MEXP_RR_ADDR + mexp_rr.n - 1] = 0x1;
    mexp_rr.p = &acryp_ram[MEXP_RR_ADDR];

    /* ACRYP op montmult */
    acryp_montmult_background_init(ACRYP0, field, &mexp_n, &mexp_rr);
    /* ACRYP op mexp */
    acryp_op_mexp_func(ACRYP0, &mexp_e, &mexp_a, MEXP_RES_ADDR);

    X->s = 1;
    if (X->n >= N_len_n) {
       X->n = N_len_n;
    } else {
        if(mbedtls_mpi_grow(X, N_len_n) == MBEDTLS_ERR_MPI_ALLOC_FAILED) {
            return( ret = MBEDTLS_ERR_MPI_ALLOC_FAILED );
        }
    }
    memcpy((uint8_t *)&X->p[0], (uint8_t *)&acryp_ram[MEXP_RES_ADDR], N_len_n * 4);

    return ret = 0;
}

/*
 * Hardware accelerate, Modulo: R = A mod B
 */
static void mpi_mod_mpi( mbedtls_mpi *R, const mbedtls_mpi *A, const mbedtls_mpi *B )
{
	uint32_t N_len_a, N_len_b;
	mbedtls_mpi_uint *a, *b;
	uint32_t i = 0;
    uint32_t carry = 0;
    uint32_t carry_next = 0;
	uint32_t field = ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP;
    if( mbedtls_mpi_cmp_int( B, 0 ) < 0 )
        return ;

    memset((uint8_t *)&acryp_ram[MOD_OP1_ADDR], 0, MOD_LEN * 2 * 4);

    N_len_a = A->n;
    N_len_b = B->n;

    if (N_len_a < N_len_b) {
        if (A->s == 1) {
            mbedtls_mpi_copy(R, A);
        } else {
            mpi_add_mpi(R, A, B);
        }
        return;
    }

    a = (mbedtls_mpi_uint*)calloc(( N_len_a + 1), ciL );
    b = (mbedtls_mpi_uint*)calloc(( N_len_b + 1), ciL );

    memcpy((uint8_t *)a, (uint8_t *)A->p, N_len_a * 4);
    memcpy((uint8_t *)b, (uint8_t *)B->p, N_len_b * 4);

    /* transfer input mpi negative to ACRYP storage format */
    if (A->s == -1) {
        carry = 1;
        carry_next = 0;
        for(i = 0;i < N_len_a + 1;i++) {
            if ((!a[i]) && carry) {
                carry_next = 1;
            } else {
                carry_next = 0;
            }
            a[i] = ~a[i] + carry;
            carry = carry_next;
        }
    }

    /* copy to ACRYP SRAM */
    memcpy((uint8_t *)&acryp_ram[MOD_OP1_ADDR], (uint8_t *)&a[0], (N_len_a + 1) * 4);
    memcpy((uint8_t *)&acryp_ram[MOD_OP2_ADDR], (uint8_t *)&b[0], (N_len_b + 1) * 4);
    free(a);
    free(b);

    /* ACRYP op mod */
    acryp_background_config_opmod(ACRYP0, field, N_len_a, N_len_b);
    acryp_op_mod_func(ACRYP0, MOD_OP1_ADDR, MOD_OP2_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);

    /* mod result no negative*/
    R->s = 1;

    if (R->n >= N_len_b) {
        R->n = N_len_b;
    } else {
        mbedtls_mpi_grow(R, N_len_b);
    }
    memcpy((uint8_t *)&R->p[0], (uint8_t *)&acryp_ram[MOD_OP1_ADDR], N_len_b * 4);
  
}

/*
 * Hardware accelerate, baseline multiplication: X = A * B
 */
static void mpi_mul_mpi( mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B )
{
    size_t i, j;
	int result_is_zero = 0;
	uint32_t N_len_a, N_len_b;
	uint32_t field = ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP;
    int index;
    uint32_t N_len_max, N_len_last, N_len_rst;

    memset((uint8_t *)&acryp_ram[MUL_OP1_ADDR], 0, MUL_LEN * 4 * 4);

    for( i = A->n; i > 0; i-- )
        if( A->p[i - 1] != 0 )
            break;
    if( i == 0 )
        result_is_zero = 1;

    for( j = B->n; j > 0; j-- )
        if( B->p[j - 1] != 0 )
            break;
    if( j == 0 )
        result_is_zero = 1;

    N_len_a = A->n;
    N_len_b = B->n;

    /* copy to ACRYP SRAM */
    memcpy((uint8_t *)&acryp_ram[MUL_OP1_ADDR], (uint8_t *)A->p, N_len_a * 4);
    memcpy((uint8_t *)&acryp_ram[MUL_OP2_ADDR], (uint8_t *)B->p, N_len_b * 4);

    /* ACRYP op mul */
    acryp_background_config_opmul(ACRYP0, field, N_len_a, N_len_b);
    acryp_op_mul_func(ACRYP0, MUL_OP1_ADDR, MUL_OP2_ADDR, MUL_RES_ADDR);

    if ( result_is_zero ) {
        X->s = 1;
    } else {
        X->s = A->s * B->s;
    }

    /* remove extra mpi zeros from the correct result */
    N_len_max = MAX_LEN(N_len_a, N_len_b);
    N_len_last = N_len_a + N_len_b - N_len_max;
    for (index = N_len_last; index >= 0; index--) {
        if ((acryp_ram[MUL_RES_ADDR + N_len_max + index]) != 0)
            break;
    }
    N_len_rst = N_len_max + index + 1;

    if (X->n >= N_len_rst) {
        X->n = N_len_rst;
    } else {
        mbedtls_mpi_grow(X, N_len_rst);
    }
    memcpy((uint8_t *)&X->p[0], (uint8_t *)&acryp_ram[MUL_RES_ADDR], N_len_rst * 4);
}

/*
 * Hardware accelerate, signed addition: X = A + B
 */
static void mpi_add_mpi( mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B )
{
    uint8_t operandFst, operandSec;
    uint32_t N_len_a, N_len_b, N_len_n;
	mac_coefficient_t mac_coe;
	uint32_t field = ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP;

    N_len_a = A->n;
    N_len_b = B->n;
    N_len_n = MAX_LEN(N_len_a, N_len_b);
    mbedtls_mpi_grow(X, N_len_n + 1);

    if (BIGNUM_P == A->s) {
        operandFst = 1;
    } else {
        operandFst = 0;
    }
    if (BIGNUM_P == B->s) {
        operandSec = 1;
    } else {
        operandSec = 0;
    }

    /* copy to ACRYP SRAM */
    memset((uint8_t *)&acryp_ram[MMAC_OP1_ADDR], 0, MMAC_LEN * 4 * 4);
    memcpy((uint8_t *)&acryp_ram[MMAC_OP2_ADDR], (uint8_t *)A->p, N_len_a * 4);
    memcpy((uint8_t *)&acryp_ram[MMAC_OP3_ADDR], (uint8_t *)B->p, N_len_b * 4);

    /* 0 (+/-) abs_a (+/-) abs_b */
    acryp_op_mmac_config(&mac_coe, ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_3TERMS, operandFst, operandSec);
    acryp_background_config_opmmac(ACRYP0, field, N_len_n);
    acryp_op_mmac_func(ACRYP0, &mac_coe, MMAC_OP1_ADDR, MMAC_OP2_ADDR, MMAC_OP3_ADDR, MMAC_RES_ADDR);

    /* op mmac result negative */
    if ((acryp_ram[MMAC_RES_ADDR + N_len_n] & 0x80000000) == 0x80000000) {
        X->s = -1;
        /* transfer to a positive number */
        acryp_op_mmac_config(&mac_coe, ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_2TERMS, 0, 0);
        acryp_op_mmac_func(ACRYP0, &mac_coe, MMAC_OP1_ADDR, MMAC_RES_ADDR, 0, MMAC_RES_ADDR);
    }
    /* op mmac result positive */
    else {
        X->s = 1;
    }

    /* positive num mpi no overflow*/
    if (acryp_ram[MMAC_RES_ADDR + N_len_n] == 0) {
        X->n = N_len_n;
    }
    /* positive num mpi overflow */
    else {
        X->n = N_len_n + 1;
    }
    memcpy((uint8_t *)&X->p[0], &acryp_ram[MMAC_RES_ADDR], X->n * 4);
}

/*
 * Hardware accelerate, signed subtraction: X = A - B
 */
static void mpi_sub_mpi( mbedtls_mpi *X, const mbedtls_mpi *A, const mbedtls_mpi *B )
{
    uint8_t operandFst, operandSec;
    uint32_t N_len_a, N_len_b, N_len_n;
	mac_coefficient_t mac_coe;
	uint32_t field = ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP;

    N_len_a = A->n;
    N_len_b = B->n;
    N_len_n = MAX_LEN(N_len_a, N_len_b);
    mbedtls_mpi_grow(X, N_len_n + 1);

    if (BIGNUM_P == A->s) {
        operandFst = 1;
    } else {
        operandFst = 0;
    }
    if (BIGNUM_P == B->s) {
        operandSec = 0;
    } else {
        operandSec = 1;
    }

    /* copy to ACRYP SRAM */
    memset((uint8_t *)&acryp_ram[MMAC_OP1_ADDR], 0, MMAC_LEN * 4 * 4);
    memcpy((uint8_t *)&acryp_ram[MMAC_OP2_ADDR], (uint8_t *)A->p, N_len_a * 4);
    memcpy((uint8_t *)&acryp_ram[MMAC_OP3_ADDR], (uint8_t *)B->p, N_len_b * 4);

    /* 0 (+/-) abs_a (+/-) abs_b */
    acryp_op_mmac_config(&mac_coe, ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_3TERMS, operandFst, operandSec);
    acryp_background_config_opmmac(ACRYP0, field, N_len_n);
    acryp_op_mmac_func(ACRYP0, &mac_coe, MMAC_OP1_ADDR, MMAC_OP2_ADDR, MMAC_OP3_ADDR, MMAC_RES_ADDR);

    /* op mmac result negative */
    if ((acryp_ram[MMAC_RES_ADDR + N_len_n] & 0x80000000) == 0x80000000) {
        X->s = -1;
        /* transfer to a positive number */
        acryp_op_mmac_config(&mac_coe, ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_2TERMS, 0, 0);
        acryp_op_mmac_func(ACRYP0, &mac_coe, MMAC_OP1_ADDR, MMAC_RES_ADDR, 0, MMAC_RES_ADDR);
    }
    /* op mmac result positive */
    else {
        X->s = 1;
    }

    /* positive num mpi no overflow*/
    if (acryp_ram[MMAC_RES_ADDR + N_len_n] == 0) {
        X->n = N_len_n;
    }
    /* positive num mpi overflow */
    else {
        X->n = N_len_n + 1;
    }
    memcpy((uint8_t *)X->p, &acryp_ram[MMAC_RES_ADDR], X->n * 4);
}

static int ecp_add_edxyzt( mbedtls_ecp_group *grp, mbedtls_ecp_point_xyzt *R, mbedtls_ecp_point_xyzt *P, const mbedtls_ecp_point_xyzt *Q)
{
    uint16_t i;
    mbedtls_mpi N_M2;

    memset((uint8_t *)&acryp_ram[0], 0, 256 * 4);

    mbedtls_mpi_init( &N_M2 );
    mbedtls_mpi_sub_int(&N_M2, &grp->P, 2);

    /*op_inv_N0*/
    uint32_t field = ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP;
    uint16_t Addr_N = ECC_N_ADDR;
    uint16_t N_len_n = grp->P.n;

    memcpy((uint8_t *)&acryp_ram[Addr_N],(uint8_t *)grp->P.p,N_len_n * 4);

    mpi mpi_n;
    acryp_mpi_init(&mpi_n);
    acryp_mpi_set(&mpi_n,BIGNUM_P,N_len_n,&acryp_ram[Addr_N]);

    uint16_t Addr_RR = ECC_RR_ADDR;
    uint16_t N_LEN_rr = (N_len_n + 1) * 2 + 1;

    memcpy((uint8_t *)&acryp_ram[Addr_RR],(uint8_t *)ed25519_rr,N_LEN_rr * 4);

    mpi mpi_rr;
    acryp_mpi_init(&mpi_rr);
    acryp_mpi_set(&mpi_rr,BIGNUM_P,N_LEN_rr,&acryp_ram[Addr_RR]);

    /*para d*/
    uint16_t Addr_D = ECC_D_ADDR;
    uint16_t N_len_d = grp->B.n;

    memcpy((uint8_t *)&acryp_ram[Addr_D],(uint8_t *)grp->B.p,N_len_d * 4);

    mpi mpi_d;
    acryp_mpi_init(&mpi_d);
    acryp_mpi_set(&mpi_d,1,N_len_d,&acryp_ram[Addr_D]);

    /*N_M2*/
    uint16_t Addr_N_M2 = ECC_N_M2_ADDR;
    uint16_t N_len_n_m2 = N_M2.n;

    memcpy((uint8_t *)&acryp_ram[Addr_N_M2],(uint8_t *)N_M2.p,N_len_n_m2 * 4);

    mpi mpi_n_m2;
    acryp_mpi_init(&mpi_n_m2);
    acryp_mpi_set(&mpi_n_m2,BIGNUM_P,N_len_n_m2,&acryp_ram[Addr_N_M2]);

    acryp_ecc_ed_mm_background_init(ACRYP0,field,&mpi_n,&mpi_rr,&mpi_d,&mpi_n_m2);

    /*Gx/Gy/Gz/Gt Init*/
    uint16_t Addr_Gx = ECC_GX_ADDR;
    uint16_t N_len_Gx = P->X.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Gx],(uint8_t *)P->X.p,N_len_Gx * 4);

    uint16_t Addr_Gy = ECC_GY_ADDR;
    uint16_t N_len_Gy = P->Y.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Gy],(uint8_t *)P->Y.p,N_len_Gy * 4);

    uint16_t Addr_Gz = ECC_GZ_ADDR;
    uint16_t N_len_Gz = P->Z.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Gz],(uint8_t *)P->Z.p,N_len_Gz * 4);

    uint16_t Addr_Gt = ECC_GT_ADDR;
    uint16_t N_len_Gt = P->T.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Gt],(uint8_t *)P->T.p,N_len_Gt * 4);

    /*Qx/Qy/Qz/Qt Init*/
    uint16_t Addr_Qx = ECC_QX_ADDR;
    uint16_t N_len_Qx = Q->X.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Qx],(uint8_t *)Q->X.p,N_len_Qx * 4);

    uint16_t Addr_Qy = ECC_QY_ADDR;
    uint16_t N_len_Qy = Q->Y.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Qy],(uint8_t *)Q->Y.p,N_len_Qy * 4);

    uint16_t Addr_Qz = ECC_QZ_ADDR;
    uint16_t N_len_Qz = Q->Z.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Qz],(uint8_t *)Q->Z.p,N_len_Qz * 4);

    uint16_t Addr_Qt = ECC_QT_ADDR;
    uint16_t N_len_Qt = Q->T.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Qt],(uint8_t *)Q->T.p,N_len_Qt * 4);

    mpi mpi_n_gx,mpi_n_gy,mpi_n_gz,mpi_n_gt,mpi_n_qx,mpi_n_qy,mpi_n_qz,mpi_n_qt;
    acryp_mpi_init(&mpi_n_gx);
    acryp_mpi_init(&mpi_n_gy);
    acryp_mpi_init(&mpi_n_gz);
    acryp_mpi_init(&mpi_n_gt);
    acryp_mpi_init(&mpi_n_qx);
    acryp_mpi_init(&mpi_n_qy);
    acryp_mpi_init(&mpi_n_qz);
    acryp_mpi_init(&mpi_n_qt);
    acryp_mpi_set(&mpi_n_gx,BIGNUM_P,N_len_Gx,&acryp_ram[Addr_Gx]);
    acryp_mpi_set(&mpi_n_gy,BIGNUM_P,N_len_Gy,&acryp_ram[Addr_Gy]);
    acryp_mpi_set(&mpi_n_gz,BIGNUM_P,N_len_Gz,&acryp_ram[Addr_Gz]);
    acryp_mpi_set(&mpi_n_gt,BIGNUM_P,N_len_Gt,&acryp_ram[Addr_Gt]);
    acryp_mpi_set(&mpi_n_qx,BIGNUM_P,N_len_Qx,&acryp_ram[Addr_Qx]);
    acryp_mpi_set(&mpi_n_qy,BIGNUM_P,N_len_Qy,&acryp_ram[Addr_Qy]);
    acryp_mpi_set(&mpi_n_qz,BIGNUM_P,N_len_Qz,&acryp_ram[Addr_Qz]);
    acryp_mpi_set(&mpi_n_qt,BIGNUM_P,N_len_Qt,&acryp_ram[Addr_Qt]);

    acryp_op_ed_curve_add_func(ACRYP0,&mpi_n_gx,&mpi_n_gy,&mpi_n_gz,&mpi_n_gt,&mpi_n_qx,&mpi_n_qy,&mpi_n_qz,&mpi_n_qt, MONTGOMERY_CURVE_25519);

    acryp_background_config_opmod(ACRYP0,field,N_len_Gx,N_len_n);
    acryp_op_mod_func( ACRYP0, ECC_GX_ADDR, ECC_N_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);
    acryp_background_config_opmod(ACRYP0,field,N_len_Gy,N_len_n);
    acryp_op_mod_func( ACRYP0, ECC_GY_ADDR, ECC_N_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);
    acryp_background_config_opmod(ACRYP0,field,N_len_Gz,N_len_n);
    acryp_op_mod_func( ACRYP0, ECC_GZ_ADDR, ECC_N_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);
    acryp_background_config_opmod(ACRYP0,field,N_len_Gt,N_len_n);
    acryp_op_mod_func( ACRYP0, ECC_GT_ADDR, ECC_N_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);

    mbedtls_mpi_grow(&R->X,8);
    mbedtls_mpi_grow(&R->Y,8);
    mbedtls_mpi_grow(&R->Z,8);
    mbedtls_mpi_grow(&R->T,8);

    memcpy((uint8_t *)&R->X.p[0], (uint8_t *)&acryp_ram[Addr_Gx], N_len_Gx * 4);
    memcpy((uint8_t *)&R->Y.p[0], (uint8_t *)&acryp_ram[Addr_Gy], N_len_Gy * 4);
    memcpy((uint8_t *)&R->Z.p[0], (uint8_t *)&acryp_ram[Addr_Gz], N_len_Gz * 4);
    memcpy((uint8_t *)&R->T.p[0], (uint8_t *)&acryp_ram[Addr_Gt], N_len_Gt * 4);

    return 0;
}

static int ecp_ptc_edxyzt( mbedtls_ecp_group *grp, mbedtls_ecp_point *R, const mbedtls_ecp_point_xyzt *P)
{
    uint16_t i;
    mbedtls_mpi N_M2;

    memset((uint8_t *)&acryp_ram[0], 0, 256 * 4);

    mbedtls_mpi_init( &N_M2 );
    mbedtls_mpi_sub_int(&N_M2, &grp->P, 2);

    /*op_inv_N0*/
    uint32_t field = ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP;
    uint16_t Addr_N = ECC_N_ADDR;
    uint16_t N_len_n = grp->P.n;

    memcpy((uint8_t *)&acryp_ram[Addr_N],(uint8_t *)grp->P.p,N_len_n * 4);

    mpi mpi_n;
    acryp_mpi_init(&mpi_n);
    acryp_mpi_set(&mpi_n,BIGNUM_P,N_len_n,&acryp_ram[Addr_N]);

    uint16_t Addr_RR = ECC_RR_ADDR;
    uint16_t N_LEN_rr = (N_len_n + 1) * 2 + 1;

    memcpy((uint8_t *)&acryp_ram[Addr_RR],(uint8_t *)ed25519_rr,N_LEN_rr * 4);

    mpi mpi_rr;
    acryp_mpi_init(&mpi_rr);
    acryp_mpi_set(&mpi_rr,BIGNUM_P,N_LEN_rr,&acryp_ram[Addr_RR]);

    /*para d*/
    uint16_t Addr_D = ECC_D_ADDR;
    uint16_t N_len_d = grp->B.n;

    memcpy((uint8_t *)&acryp_ram[Addr_D],(uint8_t *)grp->B.p,N_len_d * 4);

    mpi mpi_d;
    acryp_mpi_init(&mpi_d);
    acryp_mpi_set(&mpi_d,1,N_len_d,&acryp_ram[Addr_D]);

    /*N_M2*/
    uint16_t Addr_N_M2 = ECC_N_M2_ADDR;
    uint16_t N_len_n_m2 = N_M2.n;

    memcpy((uint8_t *)&acryp_ram[Addr_N_M2],(uint8_t *)N_M2.p,N_len_n_m2 * 4);

    mpi mpi_n_m2;
    acryp_mpi_init(&mpi_n_m2);
    acryp_mpi_set(&mpi_n_m2,BIGNUM_P,N_len_n_m2,&acryp_ram[Addr_N_M2]);

    acryp_ecc_ed_mm_background_init(ACRYP0,field,&mpi_n,&mpi_rr,&mpi_d,&mpi_n_m2);

    uint16_t Addr_Gx = ECC_GX_ADDR;
    uint16_t N_len_Gx = P->X.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Gx],(uint8_t *)P->X.p,N_len_Gx * 4);

    uint16_t Addr_Gy = ECC_GY_ADDR;
    uint16_t N_len_Gy = P->Y.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Gy],(uint8_t *)P->Y.p,N_len_Gy * 4);

    uint16_t Addr_Gz = ECC_GZ_ADDR;
    uint16_t N_len_Gz = P->Z.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Gz],(uint8_t *)P->Z.p,N_len_Gz * 4);

    mpi mpi_n_gx,mpi_n_gy,mpi_n_gz;
    acryp_mpi_init(&mpi_n_gx);
    acryp_mpi_init(&mpi_n_gy);
    acryp_mpi_init(&mpi_n_gz);
    acryp_mpi_set(&mpi_n_gx,BIGNUM_P,N_len_Gx,&acryp_ram[Addr_Gx]);
    acryp_mpi_set(&mpi_n_gy,BIGNUM_P,N_len_Gy,&acryp_ram[Addr_Gy]);
    acryp_mpi_set(&mpi_n_gz,BIGNUM_P,N_len_Gz,&acryp_ram[Addr_Gz]);

    acryp_op_ed_ptc_func(ACRYP0,&mpi_n_gx,&mpi_n_gy,&mpi_n_gz);

    acryp_background_config_opmod(ACRYP0,field,N_len_Gx,N_len_n);
    acryp_op_mod_func( ACRYP0, ECC_GX_ADDR, ECC_N_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);
    acryp_background_config_opmod(ACRYP0,field,N_len_Gy,N_len_n);
    acryp_op_mod_func( ACRYP0, ECC_GY_ADDR, ECC_N_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);

    memcpy((uint8_t *)&R->X.p[0], (uint8_t *)&acryp_ram[Addr_Gx], N_len_Gx * 4);
    memcpy((uint8_t *)&R->Y.p[0], (uint8_t *)&acryp_ram[Addr_Gy], N_len_Gy * 4);
    mbedtls_mpi_lset(&R->Z, 1);

    return 0;
}

static int ecp_mul_edxyzt( mbedtls_ecp_group *grp, mbedtls_ecp_point_xyzt *R,
                          const mbedtls_mpi *m, const mbedtls_ecp_point *P)
{
    uint16_t i;
    mbedtls_mpi N_M2;

    memset((uint8_t *)&acryp_ram[0], 0, 256 * 4);
    /* Set R to zero */
    
    mbedtls_mpi_lset( &R->Z , 1 );

    mbedtls_mpi_init( &N_M2 );
    mbedtls_mpi_sub_int(&N_M2, &grp->P, 2);

    /*op_inv_N0*/
    uint32_t field = ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP;
    uint16_t Addr_N = ECC_N_ADDR;
    uint16_t N_len_n = grp->P.n;

    memcpy((uint8_t *)&acryp_ram[Addr_N],(uint8_t *)grp->P.p,N_len_n * 4);

    mpi mpi_n;
    acryp_mpi_init(&mpi_n);
    acryp_mpi_set(&mpi_n,BIGNUM_P,N_len_n,&acryp_ram[Addr_N]);

    uint16_t Addr_RR = ECC_RR_ADDR;
    uint16_t N_LEN_rr = (N_len_n + 1) * 2 + 1;

    memcpy((uint8_t *)&acryp_ram[Addr_RR],(uint8_t *)ed25519_rr,N_LEN_rr * 4);

    mpi mpi_rr;
    acryp_mpi_init(&mpi_rr);
    acryp_mpi_set(&mpi_rr,BIGNUM_P,N_LEN_rr,&acryp_ram[Addr_RR]);

    /*para d*/
    uint16_t Addr_D = ECC_D_ADDR;
    uint16_t N_len_d = grp->B.n;

    memcpy((uint8_t *)&acryp_ram[Addr_D],(uint8_t *)grp->B.p,N_len_d * 4);

    mpi mpi_d;
    acryp_mpi_init(&mpi_d);
    acryp_mpi_set(&mpi_d,1,N_len_d,&acryp_ram[Addr_D]);

    /*N_M2*/
    uint16_t Addr_N_M2 = ECC_N_M2_ADDR;
    uint16_t N_len_n_m2 = N_M2.n;

    memcpy((uint8_t *)&acryp_ram[Addr_N_M2],(uint8_t *)N_M2.p,N_len_n_m2 * 4);

    mpi mpi_n_m2;
    acryp_mpi_init(&mpi_n_m2);
    acryp_mpi_set(&mpi_n_m2,BIGNUM_P,N_len_n_m2,&acryp_ram[Addr_N_M2]);

    acryp_ecc_ed_mm_background_init(ACRYP0,field,&mpi_n,&mpi_rr,&mpi_d,&mpi_n_m2);

    /*Gx/Gy/Gz/KEY Init*/
    uint16_t Addr_Gx = ECC_GX_ADDR;
    uint16_t N_len_Gx = P->X.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Gx],(uint8_t *)P->X.p,N_len_Gx * 4);

    uint16_t Addr_Gy = ECC_GY_ADDR;
    uint16_t N_len_Gy = P->Y.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Gy],(uint8_t *)P->Y.p,N_len_Gy * 4);

    uint16_t Addr_Gz = ECC_GZ_ADDR;
    uint16_t N_len_Gz = P->Z.n;

    memcpy((uint8_t *)&acryp_ram[Addr_Gz],(uint8_t *)P->Z.p,N_len_Gz * 4);

    uint16_t Addr_key = ECC_KEY_ADDR;
    uint16_t N_len_key = m->n;

    memcpy((uint8_t *)&acryp_ram[Addr_key],(uint8_t *)m->p,N_len_key * 4);

    mpi mpi_n_gx,mpi_n_gy,mpi_n_gz,mpi_n_key;
    acryp_mpi_init(&mpi_n_gx);
    acryp_mpi_init(&mpi_n_gy);
    acryp_mpi_init(&mpi_n_gz);
    acryp_mpi_init(&mpi_n_key);
    acryp_mpi_set(&mpi_n_gx,BIGNUM_P,N_len_Gx,&acryp_ram[Addr_Gx]);
    acryp_mpi_set(&mpi_n_gy,BIGNUM_P,N_len_Gy,&acryp_ram[Addr_Gy]);
    acryp_mpi_set(&mpi_n_gz,BIGNUM_P,N_len_Gz,&acryp_ram[Addr_Gz]);
    acryp_mpi_set(&mpi_n_key,BIGNUM_P,N_len_key,&acryp_ram[Addr_key]);

    /*OP_KMUL*/
    acryp_op_ed_curve_kmul_func(ACRYP0,&mpi_n_gx,&mpi_n_gy,&mpi_n_gz,&mpi_n_key,ACRYP_RF_CTRLOPT_PTC_C_PRJ,MONTGOMERY_CURVE_25519);

    uint16_t var_size = ACRYP0->VARSIZE;
    mbedtls_mpi_grow(&R->X,8);
    mbedtls_mpi_grow(&R->Y,8);
    mbedtls_mpi_grow(&R->Z,8);
    mbedtls_mpi_grow(&R->T,8);

    memcpy((uint8_t *)&R->X.p[0], (uint8_t *)&acryp_ram[ACRYP_INNER_AVLAIABLE_RAM_SIZE - 10 * var_size], N_len_Gx * 4);
    memcpy((uint8_t *)&R->Y.p[0], (uint8_t *)&acryp_ram[ACRYP_INNER_AVLAIABLE_RAM_SIZE - 11 * var_size], N_len_Gy * 4);
    memcpy((uint8_t *)&R->Z.p[0], (uint8_t *)&acryp_ram[ACRYP_INNER_AVLAIABLE_RAM_SIZE - 12 * var_size], N_len_Gx * 4);
    memcpy((uint8_t *)&R->T.p[0], (uint8_t *)&acryp_ram[ACRYP_INNER_AVLAIABLE_RAM_SIZE - 13 * var_size], N_len_Gx * 4);
    return 0;
}

/*
 * mbedtls initialize one MPI
 */
static void mbedtls_mpi_init( mbedtls_mpi *X )
{
    X->s = 1;
    X->n = 0;
    X->p = NULL;
}

/*
 * Specialized function for creating the Ed25519 group
 */
static void mbedtls_ecp_use_ed25519( mbedtls_ecp_group *grp )
{
    /* P = 2^255 - 19 */
    mbedtls_mpi_lset( &grp->P, 1 ) ;
    mbedtls_mpi_shift_l( &grp->P, 255 ) ;
    mbedtls_mpi_sub_int( &grp->P, &grp->P, 19 );
    grp->pbits = mbedtls_mpi_bitlen( &grp->P );

    /* N = 2^252 + 27742317777372353535851937790883648493 */
    mbedtls_mpi_read_binary( &grp->N, ed25519_part_of_n, sizeof( ed25519_part_of_n ) );
    mbedtls_mpi_set_bit( &grp->N, 252, 1 );

    /* A = -1 */
    mbedtls_mpi_sub_int( &grp->A, &grp->P, 1 );

    /* B = -121665/121666 (actually d of edwards25519) */
    mbedtls_mpi_read_binary( &grp->B, ed25519_b, sizeof( ed25519_b ) );

    /* (X(P),Y(P)) of edwards25519 in RFC7748. Also set Z so that
     * projective coordinates can be used. */
    mbedtls_mpi_read_binary( &grp->G.X, ed25519_g_x, sizeof( ed25519_g_x ) );
    mbedtls_mpi_read_binary( &grp->G.Y, ed25519_g_y, sizeof( ed25519_g_y ) );
    mbedtls_mpi_lset( &grp->G.Z, 1 );
}

static void mbedtls_ecp_expand_ed25519( mbedtls_mpi *d, mbedtls_mpi *q, mbedtls_mpi *prefix )
{
    HASH_HandleTypeDef hashHandle;
    uint8_t sha_buf[64];
    uint8_t key_buf[32];

    hashHandle.reg = HASH0;
    hashHandle.AppendingMode = HASH_APPENDIND_DATA_INT_QUERY;
    mbedtls_mpi_write_binary_le( d, key_buf, 32 );
    hash_sha512(&hashHandle, key_buf, 32, (uint32_t*)(sha_buf));
    uint_endian_switch((uint32_t*)(sha_buf), 64);

    sha_buf[0] &= ~0x7;
    sha_buf[31] &= ~0x80;
    sha_buf[31] |= 0x40;

    mbedtls_mpi_read_binary_le( q, sha_buf, 32 );
    if ( prefix ) {
        mbedtls_mpi_read_binary_le( prefix, sha_buf + 32, 32 );
    }
}

/*
 * Initialize (the MIDDLEWARE of) a point
 */
static void mbedtls_ecp_point_init( mbedtls_ecp_point *pt )
{
    mbedtls_mpi_init( &pt->X );
    mbedtls_mpi_init( &pt->Y );
    mbedtls_mpi_init( &pt->Z );
}

/*
 * Initialize (the MIDDLEWARE of) a point
 */
static void mbedtls_ecp_point_init_xyzt( mbedtls_ecp_point_xyzt *pt )
{
    mbedtls_mpi_init( &pt->X );
    mbedtls_mpi_init( &pt->Y );
    mbedtls_mpi_init( &pt->Z );
    mbedtls_mpi_init( &pt->T );
}

/*
 * Initialize (the MIDDLEWARE of) a point
 */
static void mbedtls_ecp_group_init( mbedtls_ecp_group *group )
{
    mbedtls_mpi_init( &group->A );
    mbedtls_mpi_init( &group->B );
    mbedtls_mpi_init( &group->P );
    mbedtls_mpi_init( &group->N );
    mbedtls_ecp_point_init(&group->G);
    group->pbits = 0;
    
}

/*
 * Export a point into unsigned binary data (SEC1 2.3.3 and RFC7748)
 */
static int mbedtls_ecp_point_write_binary( const mbedtls_ecp_group *grp, 
                             mbedtls_ecp_point *P,                            
                             size_t *olen,
                             uint8_t *buf, 
                             size_t buflen )
{
    size_t plen;
    mbedtls_mpi q;
    mbedtls_mpi_init( &q );

    /* We need to add an extra bit to store the least significant bit of X. */
    plen = ( grp->pbits + 1 + 7 ) >> 3;

    *olen = plen;
    if( buflen < *olen )
        return( MBEDTLS_ERR_ECP_BUFFER_TOO_SMALL );

    mbedtls_ecp_point_encode( grp, &q, P );

    mbedtls_mpi_write_binary_le( &q, buf, plen );
    mbedtls_mpi_free( &q );
}

/*
 * Hardware accelerate: Multiplication with Montgomery ladder in x/y/z coordinates,
 * for curves in Edwards form.
 */
static void ecp_mul_edxyz( mbedtls_ecp_group *grp, mbedtls_ecp_point *R, const mbedtls_mpi *m, const mbedtls_ecp_point *P)
{
    uint16_t i;
    
    mbedtls_mpi N_M2;

    memset((uint8_t *)&(acryp_ram[0]), 0, 256 * 4);
    /* Set R to zero */
    mbedtls_ecp_set_zero_ext( R );

    mbedtls_mpi_init( &N_M2 );
    mbedtls_mpi_sub_int(&N_M2, &grp->P, 2);

    /*op_inv_N0*/
    uint32_t field = ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP;
    uint16_t Addr_N = ECC_N_ADDR;
    uint16_t N_len_n = grp->P.n;

    memcpy((uint8_t *)&(acryp_ram[Addr_N]),(uint8_t *)grp->P.p,N_len_n * 4);

    mpi mpi_n;
    acryp_mpi_init(&mpi_n);
    acryp_mpi_set(&mpi_n,BIGNUM_P,N_len_n,&(acryp_ram[Addr_N]));

    uint16_t Addr_RR = ECC_RR_ADDR;
    uint16_t N_LEN_rr = (N_len_n + 1) * 2 + 1;

    memcpy((uint8_t *)&(acryp_ram[Addr_RR]),(uint8_t *)ed25519_rr,N_LEN_rr * 4);

    mpi mpi_rr;
    acryp_mpi_init(&mpi_rr);
    acryp_mpi_set(&mpi_rr,BIGNUM_P,N_LEN_rr,&(acryp_ram[Addr_RR]));

    /*para d*/
    uint16_t Addr_D = ECC_D_ADDR;
    uint16_t N_len_d = grp->B.n;

    memcpy((uint8_t *)&(acryp_ram[Addr_D]),(uint8_t *)grp->B.p,N_len_d * 4);

    mpi mpi_d;
    acryp_mpi_init(&mpi_d);
    acryp_mpi_set(&mpi_d,1,N_len_d,&(acryp_ram[Addr_D]));

    /*N_M2*/
    uint16_t Addr_N_M2 = ECC_N_M2_ADDR;
    uint16_t N_len_n_m2 = N_M2.n;

    memcpy((uint8_t *)&(acryp_ram[Addr_N_M2]),(uint8_t *)N_M2.p,N_len_n_m2 * 4);

    mpi mpi_n_m2;
    acryp_mpi_init(&mpi_n_m2);
    acryp_mpi_set(&mpi_n_m2,BIGNUM_P,N_len_n_m2,&(acryp_ram[Addr_N_M2]));

    acryp_ecc_ed_mm_background_init(ACRYP0,field,&mpi_n,&mpi_rr,&mpi_d,&mpi_n_m2);

    /*Gx/Gy/Gz/KEY Init*/
    uint16_t Addr_Gx = ECC_GX_ADDR;
    uint16_t N_len_Gx = P->X.n;

    memcpy((uint8_t *)&(acryp_ram[Addr_Gx]),(uint8_t *)P->X.p,N_len_Gx * 4);

    uint16_t Addr_Gy = ECC_GY_ADDR;
    uint16_t N_len_Gy = P->Y.n;

    memcpy((uint8_t *)&(acryp_ram[Addr_Gy]),(uint8_t *)P->Y.p,N_len_Gy * 4);

    uint16_t Addr_Gz = ECC_GZ_ADDR;
    uint16_t N_len_Gz = P->Z.n;

    memcpy((uint8_t *)&(acryp_ram[Addr_Gz]),(uint8_t *)P->Z.p,N_len_Gz * 4);

    uint16_t Addr_key = ECC_KEY_ADDR;
    uint16_t N_len_key = m->n;

    memcpy((uint8_t *)&(acryp_ram[Addr_key]),(uint8_t *)m->p,N_len_key * 4);

    mpi mpi_n_gx,mpi_n_gy,mpi_n_gz,mpi_n_key;
    acryp_mpi_init(&mpi_n_gx);
    acryp_mpi_init(&mpi_n_gy);
    acryp_mpi_init(&mpi_n_gz);
    acryp_mpi_init(&mpi_n_key);
    acryp_mpi_set(&mpi_n_gx,BIGNUM_P,N_len_Gx,&(acryp_ram[Addr_Gx]));
    acryp_mpi_set(&mpi_n_gy,BIGNUM_P,N_len_Gy,&(acryp_ram[Addr_Gy]));
    acryp_mpi_set(&mpi_n_gz,BIGNUM_P,N_len_Gz,&(acryp_ram[Addr_Gz]));
    acryp_mpi_set(&mpi_n_key,BIGNUM_P,N_len_key,&(acryp_ram[Addr_key]));

    /*OP_KMUL*/
    acryp_op_ed_curve_kmul_func(ACRYP0,&mpi_n_gx,&mpi_n_gy,&mpi_n_gz,&mpi_n_key,ACRYP_RF_CTRLOPT_PTC_C_AFF, MONTGOMERY_CURVE_25519);

    acryp_background_config_opmod(ACRYP0,field,N_len_Gx,N_len_n);
    acryp_op_mod_func( ACRYP0, ECC_GX_ADDR, ECC_N_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);
    acryp_background_config_opmod(ACRYP0,field,N_len_Gy,N_len_n);
    acryp_op_mod_func( ACRYP0, ECC_GY_ADDR, ECC_N_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);

    mbedtls_mpi_grow(&R->X,16);
    mbedtls_mpi_grow(&R->Y,16);
    mbedtls_mpi_grow(&R->Z,16);

    memcpy((uint8_t *)&R->X.p[0], (uint8_t *)&(acryp_ram[Addr_Gx]), N_len_Gx * 4);
    memcpy((uint8_t *)&R->Y.p[0], (uint8_t *)&(acryp_ram[Addr_Gy]), N_len_Gy * 4);
}

/*
 * Export X into unsigned binary data, little endian
 */
static void mbedtls_mpi_write_binary_le( const mbedtls_mpi *X, uint8_t *buf, size_t buflen )
{
    size_t stored_bytes = X->n * ciL;
    size_t bytes_to_copy;
    size_t i;

    if ( stored_bytes < buflen ) {
        bytes_to_copy = stored_bytes;
    } else {
        bytes_to_copy = buflen;

        /* The output buffer is smaller than the allocated size of X.
         * However X may fit if its leading bytes are zero. */
        for ( i = bytes_to_copy; i < stored_bytes; i++ ) {
            if ( GET_BYTE( X, i ) != 0 )
                return ;
        }
    }

    for ( i = 0; i < bytes_to_copy; i++ )
        buf[i] = GET_BYTE( X, i );

    if ( stored_bytes < buflen ) {
        /* Write trailing 0 bytes */
        memset( buf + stored_bytes, 0, buflen - stored_bytes );
    }
}

static void mbedtls_ecp_point_encode( const mbedtls_ecp_group *grp, mbedtls_mpi *q, const mbedtls_ecp_point *pt )
{
    if (mbedtls_mpi_cmp_int( &pt->Z, 1 ) != 0 )
        return;
    
    mbedtls_mpi_copy( q, &pt->Y );

    /* From 5.1.2, we shall copy LSB of x to the MSB of y */
    if ( mbedtls_mpi_get_bit( &pt->X, 0 ) ) {
        mbedtls_mpi_set_bit( q, grp->pbits, 1 );
    }
}

static int mbedtls_ecp_point_decode( const mbedtls_ecp_group *grp, mbedtls_ecp_point *pt, const mbedtls_mpi *q )
{
    int ret = MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
    mbedtls_mpi u, v, t;
    mbedtls_mpi_uint r;
    size_t plen;
    int x_0;

    mbedtls_mpi_init( &u ); 
    mbedtls_mpi_init( &v ); 
    mbedtls_mpi_init( &t );

    plen = ( mbedtls_mpi_bitlen( &grp->P ) + 1 + 7 ) >> 3;
    mbedtls_mpi_copy( &pt->Y, q );
    /* High bit of last digit is the least significant bit of the
     * x-coordinate. Save it and clear it. */
    x_0 = mbedtls_mpi_get_bit ( &pt->Y, (plen * 8) - 1 );
    mbedtls_mpi_set_bit( &pt->Y, (plen * 8) - 1, 0 );

    /* If the resulting y-coordinate is >= p, decoding fails. */
    if( mbedtls_mpi_cmp_mpi( &pt->Y, &grp->P ) >= 0 )
    {
        return MBEDTLS_ERR_MPI_BAD_INPUT_DATA;
    }

    /* To recover the x-coordinates, the curve equation implies
       x^2 = (y^2 - 1) / (d y^2 - a) (mod p). The denominator is always
       non-zero mod p. Let u = y^2 - 1 and v = d y^2 - a. */

    mpi_mul_mod( grp, &u, &pt->Y,  &pt->Y   );
    mpi_mul_mod( grp, &v, &grp->B, &u       );
    mpi_sub_mod( grp, &v, &v,      &grp->A  );
    mpi_sub_int_mod( grp, &u, &u, 1         );

    /* We use different algorithm to compute the square root of (u/v)
     * depending on p (mod 8). */
    mbedtls_mpi_mod_int( &r, &grp->P, 8 );

    if ( r == 3 || r == 7 ) {
        /* This corresponds to p = 3 (mod 4) and for instance Ed448. *
         * The candidate root is x = sqrt(u/v) = u (u v)^((p-3)/4) */
        mpi_mul_mod( grp, &pt->X,  &u, &v );
        mpi_sub_int_mod( grp, &t, &grp->P, 3 );
        mbedtls_mpi_shift_r( &t, 2 );
        mpi_exp_mod( &pt->X, &pt->X, &t, &grp->P, NULL );
        mpi_mul_mod( grp, &pt->X, &pt->X, &u );

        /* If v * x^2 = u (mod p), the recovered x-coordinate is x. Otherwise,
         * no square root exists, and the decoding fails. */
        mpi_mul_mod( grp, &t,   &pt->X,   &pt->X );
        mpi_mul_mod( grp, &t,   &t,      &v      );
        if ( mbedtls_mpi_cmp_mpi( &t, &u ) != 0 ) {
            return MBEDTLS_ERR_MPI_BAD_INPUT_DATA;
        }
    } else if ( r == 5 ) {
        /* This corresponds for instance to Ed25519. The candidate root is
         * x = sqrt(u/v) = u (u v)^((p-5)/8) */
        mpi_mul_mod( grp, &pt->X,  &u, &v );
        mpi_sub_int_mod( grp, &t, &grp->P, 5 );
        mbedtls_mpi_shift_r( &t, 3 );
        mpi_exp_mod( &pt->X, &pt->X, &t, &grp->P, NULL );
        mpi_mul_mod( grp, &pt->X, &pt->X, &u  );

        /* If v * x^2 = u (mod p), x is a square root. */
        mpi_mul_mod( grp, &t,   &pt->X,   &pt->X );
        mpi_mul_mod( grp, &t,   &t,      &v      );
        if ( mbedtls_mpi_cmp_mpi( &t, &u ) != 0 ) {
            /* Otherwise if v x^2 = -u (mod p), x * 2^((p-1)/4) is a square
             * root. */
            mpi_sub_mpi( &t, &grp->P, &t );
            if ( mbedtls_mpi_cmp_mpi( &t, &u ) != 0 ) {
                /* Otherwise decoding fails. */
                return MBEDTLS_ERR_MPI_BAD_INPUT_DATA;
            }

            /* x *= 2^((p-1)/4) */
            mbedtls_mpi_read_binary( &t, ed25519_sqrt_m1, sizeof( ed25519_sqrt_m1 ) );
            mpi_mul_mod( grp, &pt->X, &pt->X, &t );
        }
    } else {
        /* Not implemented for p = 1 (mod 8). */
        return MBEDTLS_ERR_ECP_FEATURE_UNAVAILABLE;
    }

    /* Use the x_0 bit to select the right square root. */
    if ( mbedtls_mpi_cmp_int( &pt->X, 0 ) == 0 && x_0 == 1 ) {
        return MBEDTLS_ERR_MPI_BAD_INPUT_DATA;
    }
    if ( mbedtls_mpi_get_bit( &pt->X, 0 ) != x_0 )
        mpi_sub_mpi( &pt->X, &grp->P, &pt->X );

    /* Set Z to 1 in projective coordinates. */
    mbedtls_mpi_lset( &pt->Z, 1 ) ;

    mbedtls_mpi_free( &u ); 
    mbedtls_mpi_free( &v ); 
    mbedtls_mpi_free( &t );
    return 0;
}

/*
 * Import and Edward point from binary data (RFC8032)
 */
static int mbedtls_ecp_point_read_binary_edwards( const mbedtls_ecp_group *grp, mbedtls_ecp_point *pt, const uint8_t *buf, size_t ilen )
{
    int ret = MBEDTLS_ERR_ECP_BAD_INPUT_DATA;
    size_t plen;
    mbedtls_mpi q;

    mbedtls_mpi_init( &q );

    /* We need to add an extra bit to store the least significant bit of X. */
    plen = ( mbedtls_mpi_bitlen( &grp->P ) + 1 + 7 ) >> 3;

    if( plen != ilen )
        return( MBEDTLS_ERR_ECP_BAD_INPUT_DATA );

    /* Interpret the string as an integer in little-endian representation. */
    mbedtls_mpi_read_binary_le( &q, buf, plen );
    ret = mbedtls_ecp_point_decode( grp, pt, &q );

    mbedtls_mpi_free( &q );
    return ret;
}

void uint_endian_switch( uint32_t *x, uint16_t len )
{
    uint32_t temp = 0;
    for (uint16_t i = 0; i < len; i += 4) {
        temp = x[i/4];
        x[i/4] = ((temp >> 24 & 0xFF)) | ((temp << 8) & 0xFF0000) | ((temp >> 8) & 0xFF00) | ((temp << 24) & 0xFF000000);
    }
}

void ed25519_sign(uint8_t *signature, uint8_t *pri, uint8_t *message, uint32_t len)
{
    HASH_HandleTypeDef hashHandle = {0};
    uint8_t ret = 0;

    hashHandle.reg = HASH0;
    hashHandle.AppendingMode = HASH_APPENDIND_DATA_INT_QUERY;
    /* EdDSA parameters get */
    mbedtls_ecp_group mbedtls_ed25519_grp;
    mbedtls_ecp_group_init(&mbedtls_ed25519_grp);
    mbedtls_ecp_use_ed25519(&mbedtls_ed25519_grp);

    /* expand private key */
    mbedtls_mpi mbedtls_mpi_pri_key;
    mbedtls_mpi mbedtls_mpi_pri_first_expand_q;
    mbedtls_mpi mbedtls_mpi_pri_second_expand_prefix;
    mbedtls_mpi_init(&mbedtls_mpi_pri_key);
    mbedtls_mpi_init(&mbedtls_mpi_pri_first_expand_q);
    mbedtls_mpi_init(&mbedtls_mpi_pri_second_expand_prefix);
    
    mbedtls_mpi_read_binary_le( &mbedtls_mpi_pri_key, pri, 32 );
    mbedtls_ecp_expand_ed25519(&mbedtls_mpi_pri_key, &mbedtls_mpi_pri_first_expand_q, &mbedtls_mpi_pri_second_expand_prefix);

    /* scalar multiplication */
    mbedtls_ecp_point mbedtls_mpi_point_q_res;
    mbedtls_ecp_point_init( &mbedtls_mpi_point_q_res );
    ecp_mul_edxyz(&mbedtls_ed25519_grp, &mbedtls_mpi_point_q_res, &mbedtls_mpi_pri_first_expand_q, &mbedtls_ed25519_grp.G);

    /* sha512 for private key second expand part & message */
    uint32_t hash_len = 32 + len;
    uint8_t *sha_buf;
    uint8_t tmp_buf[32] = {0};
    uint8_t hash_res[64] = {0};
    uint8_t last_len = hash_len % SHA512_BLOCK_SIZE;
    
    mbedtls_mpi_write_binary_le( &mbedtls_mpi_pri_second_expand_prefix, tmp_buf, 32 );
    sha_buf = (uint8_t*)calloc(hash_len, sizeof(uint8_t) );
    memcpy(sha_buf, (uint8_t *)tmp_buf, 32);
    memcpy(&sha_buf[32], (uint8_t *)message, len);

    hash_sha512(&hashHandle, sha_buf, hash_len, (uint32_t*)(hash_res));
    uint_endian_switch((uint32_t*)(hash_res), 64);
    
    mbedtls_mpi mbedtls_mpi_rq;
    mbedtls_mpi_init(&mbedtls_mpi_rq);
    mbedtls_mpi_read_binary_le( &mbedtls_mpi_rq, hash_res, 64 );
    mpi_mod_mpi( &mbedtls_mpi_rq, &mbedtls_mpi_rq, &mbedtls_ed25519_grp.N );

    /* scalar multiplication */
    mbedtls_ecp_point mbedtls_mpi_point_r_res;
    mbedtls_ecp_point_init( &mbedtls_mpi_point_r_res );
    ecp_mul_edxyz(&mbedtls_ed25519_grp, &mbedtls_mpi_point_r_res, &mbedtls_mpi_rq, &mbedtls_ed25519_grp.G);
    /* encode the point mpi_point_r_res to first 32 bytes of signature */
    mbedtls_mpi mbedtls_mpi_sig_first;
    mbedtls_mpi_init(&mbedtls_mpi_sig_first);
    mbedtls_ecp_point_encode( &mbedtls_ed25519_grp, &mbedtls_mpi_sig_first, &mbedtls_mpi_point_r_res );

    /* second 32 bytes of signature calculation */
    size_t olen = 0, olen2 = 0;
    mbedtls_ecp_point_write_binary( &mbedtls_ed25519_grp, &mbedtls_mpi_point_r_res, &olen, tmp_buf, sizeof(tmp_buf) );
    uint8_t tmp_buf2[32];
    mbedtls_ecp_point_write_binary( &mbedtls_ed25519_grp, &mbedtls_mpi_point_q_res, &olen2, tmp_buf2, sizeof(tmp_buf2) );
    hash_len = olen + olen2 + len;
    last_len = hash_len % SHA512_BLOCK_SIZE;
    sha_buf = (uint8_t*)calloc(hash_len, sizeof(uint8_t) );
    memcpy(sha_buf, (uint8_t *)tmp_buf, olen);
    memcpy(&sha_buf[olen], (uint8_t *)tmp_buf2, olen2);
    memcpy(&sha_buf[olen + olen2], (uint8_t *)message, len);
    
    hash_sha512(&hashHandle, sha_buf, hash_len, (uint32_t*)(hash_res));
    uint_endian_switch((uint32_t*)(hash_res), 64);

    /* get the second 32 bytes of signature */
    mbedtls_mpi mbedtls_mpi_h;
    mbedtls_mpi mbedtls_mpi_sig_second;
    mbedtls_mpi_init(&mbedtls_mpi_h);
    mbedtls_mpi_init(&mbedtls_mpi_sig_second);
    mbedtls_mpi_read_binary_le( &mbedtls_mpi_h, hash_res, 64 );
    mpi_mod_mpi( &mbedtls_mpi_h, &mbedtls_mpi_h, &mbedtls_ed25519_grp.N );
    mpi_mul_mpi(&mbedtls_mpi_h, &mbedtls_mpi_h, &mbedtls_mpi_pri_first_expand_q);
    
    mpi_add_mpi(&mbedtls_mpi_sig_second, &mbedtls_mpi_h, &mbedtls_mpi_rq);
    mpi_mod_mpi(&mbedtls_mpi_sig_second, &mbedtls_mpi_sig_second, &mbedtls_ed25519_grp.N);
    
    mbedtls_mpi_write_binary_le( &mbedtls_mpi_sig_first, tmp_buf, 32 );
    memcpy(signature, (uint8_t *)tmp_buf, 32);
    mbedtls_mpi_write_binary_le( &mbedtls_mpi_sig_second, tmp_buf, 32 );
    memcpy(&signature[32], (uint8_t *)tmp_buf, 32);
}
