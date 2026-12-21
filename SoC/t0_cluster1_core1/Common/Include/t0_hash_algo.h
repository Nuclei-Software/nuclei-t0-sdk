
#ifndef _T0_HASH_ALGO_H_
#define _T0_HASH_ALGO_H_

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "t0_hash.h"

#define HASH_ALGO_TIMEOUT                       ((uint32_t) 0x10011111)    /*!< HASH calculation timeout cycle */
#define HASH_LEN_INTEGER(len, n)                ((len % n) ? (len - (len % n) + n) : len)  /* Integer len to multiple of n */

#define HASH_SHA512_BLOCK_SIZE                  128       /*!< The byte size of one block for SHA512 */       
#define HASH_SHA384_BLOCK_SIZE                  128       /*!< The byte size of one block for SHA384 */
#define HASH_SHA256_BLOCK_SIZE                  64        /*!< The byte size of one block for SHA256 */
#define HASH_SHA224_BLOCK_SIZE                  64        /*!< The byte size of one block for SHA224 */
#define HASH_SHA1_BLOCK_SIZE                    64        /*!< The byte size of one block for SHA1 */
#define HASH_MD5_BLOCK_SIZE                     64        /*!< The byte size of one block for MD5 */
#define HASH_SM3_BLOCK_SIZE                     64        /*!< The byte size of one block for SM3 */

#define HASH_SHA512_DIGEST_WORD_SIZE                 16   /*!< Digest word size for SHA512 */
#define HASH_SHA384_DIGEST_WORD_SIZE                 12   /*!< Digest word size for SHA384 */
#define HASH_SHA256_DIGEST_WORD_SIZE                 8    /*!< Digest word size for SHA256 */
#define HASH_SHA224_DIGEST_WORD_SIZE                 7    /*!< Digest word size for SHA224 */
#define HASH_SHA1_DIGEST_WORD_SIZE                   5    /*!< Digest word size for SHA1 */
#define HASH_MD5_DIGEST_WORD_SIZE                    4    /*!< Digest word size for MD5 */
#define HASH_SM3_DIGEST_WORD_SIZE                    8    /*!< Digest word size for SM3 */

/**
* @brief Compute the HASH MD5 digest, the data are filled by software or DMA
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param Input the address of source data will be writed to FIFO
* @param Ilen data length of the input buffer in byte
* @param Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_md5(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[4]);

/**
* @brief Compute the HASH SHA1 digest, the data are filled by software or DMA
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param Input the address of source data will be writed to FIFO
* @param Ilen data length of the input buffer in byte
* @param Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_sha1(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[5]);

/**
* @brief Compute the HASH SHA256 digest, the data are filled by software or DMA
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param Input the address of source data will be writed to FIFO
* @param Ilen data length of the input buffer in byte
* @param Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_sha256(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[8]);

/**
* @brief Compute the HASH SHA512 digest, the data are filled by software or DMA
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param Input the address of source data will be writed to FIFO
* @param Ilen data length of the input buffer in byte
* @param Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_sha512(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[16]);

/**
* @brief Compute the HASH SM3 digest, the data are filled by software or DMA
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param Input the address of source data will be writed to FIFO
* @param Ilen data length of the input buffer in byte
* @param Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_sm3(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[8]);

/**
* @brief Compute the HASH SHA224 digest, the data are filled by software or DMA
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param Input the address of source data will be writed to FIFO
* @param Ilen data length of the input buffer in byte
* @param Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_sha224(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[7]);

/**
* @brief Compute the HASH SHA384 digest, the data are filled by software or DMA
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param Input the address of source data will be writed to FIFO
* @param Ilen data length of the input buffer in byte
* @param Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_sha384(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[12]);

/**
* @brief HASH writing segment data one by one
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param algo algorithm selection
*         This parameter can be one of the following values:
*            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
*            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
*            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
* @param Input the address of source data will be writed to FIFO
* @param Ilen current segment length to write in byte
* @param Total totoal message length in byte
* @param num the number of segment, 0 means first segment, 1 means second segment, etc. and 0xFFFFFFFF means the last segment
* @param Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_multi_segment(HASH_HandleTypeDef* hHash, uint16_t algo, uint8_t *Input, uint32_t Ilen, uint64_t Total, uint32_t num, uint32_t Output[16]);

/**
* @brief HASH suspend after writing one block
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param algo algorithm selection
*         This parameter can be one of the following values:
*            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
*            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
*            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
* @param HASH_ContextSave point to the structure of HASH_Context contains for storing the needed parameters
* @param Input the address of source data will be writed to FIFO
* @param Ilen one block length to write in byte
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_suspend_operation(HASH_HandleTypeDef* hHash, uint16_t algo, HASH_Context* HASH_ContextSave, uint8_t *Input, uint32_t Ilen);

/**
* @brief HASH resume after suspending
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param algo algorithm selection
*         This parameter can be one of the following values:
*            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
*            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
*            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
* @param HASH_ContextRestore point to the structure of HASH_Context contains parameters used for resume
* @param Input the address of source data will be writed to FIFO
* @param Ilen current block length to write in byte
* @param Total_len message total length to write in byte
* @param Output calculated result buffer
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_resume_operation(HASH_HandleTypeDef* hHash, uint16_t algo, HASH_Context* HASH_ContextRestore, uint8_t *Input, uint32_t Ilen, uint32_t Total_len, uint32_t Output[16]);


ErrStatus hmac_hash_key(HASH_HandleTypeDef* hHash, uint16_t algo, uint8_t *Key, uint32_t Keylen, uint8_t block_size, uint8_t digest_len, uint8_t *out);

/**
* @brief  Compute the HMAC SHA1 digest, the data are filled by software or DMA.
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param  Key pointer to the Key used for HMAC.
* @param  Keylen length of the Key used for HMAC.  
* @param  Input pointer to the Input buffer to be treated.
* @param  Ilen length of the Input buffer.
* @param  Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hmac_sha1(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[5]);

/**
* @brief  Compute the HMAC MD5 digest, the data are filled by software or DMA.
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param  Key pointer to the Key used for HMAC.
* @param  Keylen length of the Key used for HMAC.  
* @param  Input pointer to the Input buffer to be treated.
* @param  Ilen length of the Input buffer.
* @param  Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hmac_md5(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[4]);

/**
* @brief  Compute the HMAC SHA224 digest, the data are filled by software or DMA.
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param  Key pointer to the Key used for HMAC.
* @param  Keylen length of the Key used for HMAC.  
* @param  Input pointer to the Input buffer to be treated.
* @param  Ilen length of the Input buffer.
* @param  Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hmac_sha224(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[7]);

/**
* @brief  Compute the HMAC SHA256 digest, the data are filled by software or DMA.
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param  Key pointer to the Key used for HMAC.
* @param  Keylen length of the Key used for HMAC.  
* @param  Input pointer to the Input buffer to be treated.
* @param  Ilen length of the Input buffer.
* @param  Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hmac_sha256(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[8]);

/**
* @brief  Compute the HMAC SHA384 digest, the data are filled by software or DMA.
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param  Key pointer to the Key used for HMAC.
* @param  Keylen length of the Key used for HMAC.  
* @param  Input pointer to the Input buffer to be treated.
* @param  Ilen length of the Input buffer.
* @param  Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hmac_sha384(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[12]);

/**
* @brief  Compute the HMAC SHA512 digest, the data are filled by software or DMA.
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param  Key pointer to the Key used for HMAC.
* @param  Keylen length of the Key used for HMAC.  
* @param  Input pointer to the Input buffer to be treated.
* @param  Ilen length of the Input buffer.
* @param  Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hmac_sha512(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[16]);

/**
* @brief  Compute the HMAC SM3 digest, the data are filled by software or DMA.
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param  Key pointer to the Key used for HMAC.
* @param  Keylen length of the Key used for HMAC.  
* @param  Input pointer to the Input buffer to be treated.
* @param  Ilen length of the Input buffer.
* @param  Output the returned digest
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hmac_sm3(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[8]);


/**
* @brief HASH Operation init
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* 
*/
void hash_operation_init(HASH_HandleTypeDef* hHash, uint8_t *buf);

/**
* @brief Appending message for HASH operation
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param algo algorithm selection
*         This parameter can be one of the following values:
*            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
*            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
*            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
* @param Input the address of source data will be writed to FIFO
* @param Ilen data length of the input buffer in byte
* @param block_size block size
*         This parameter can be one of the following values:
*            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
*            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
*            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
*            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
*            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
*            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
*            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_hash_update(HASH_HandleTypeDef* hHash, uint32_t algo, uint8_t *Input, uint32_t Ilen, uint8_t block_size);

/**
* @brief Appending last message and get the digest
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param algo algorithm selection
*         This parameter can be one of the following values:
*            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
*            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
*            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
* @param Output the address of digest data buffer
* @param block_size block size
*         This parameter can be one of the following values:
*            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
*            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
*            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
*            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
*            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
*            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
*            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
* @param digest_len output digest word length
*         This parameter can be one of the following values:
*            @arg HASH_SHA512_DIGEST_WORD_SIZE : SHA512 digest word length
*            @arg HASH_SHA384_DIGEST_WORD_SIZE : SHA384 digest word length
*            @arg HASH_SHA256_DIGEST_WORD_SIZE : SHA256 digest word length
*            @arg HASH_SHA224_DIGEST_WORD_SIZE : SHA224 digest word length
*            @arg HASH_SHA1_DIGEST_WORD_SIZE : SHA1 digest word length
*            @arg HASH_MD5_DIGEST_WORD_SIZE : MD5 digest word length
*            @arg HASH_SM3_DIGEST_WORD_SIZE : SM3 digest word length
* @param rev_flg output word endian switch flag
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_hash_finish(HASH_HandleTypeDef* hHash, uint32_t algo, uint32_t *Output, uint8_t block_size, uint8_t digest_len, uint8_t rev_flg);


/**
* @brief HMAC Operation init
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HMAC module
* 
*/
void hmac_operetion_init(HASH_HandleTypeDef* hHash, uint8_t *buf, uint8_t *keyBuf);

/**
* @brief Key pre-operation for HMAC calculation
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param algo algorithm selection
*         This parameter can be one of the following values:
*            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
*            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
*            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
* @param Key the address of key data buffer
* @param Keylen data length of the key data in byte
* @param block_size block size
*         This parameter can be one of the following values:
*            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
*            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
*            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
*            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
*            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
*            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
*            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
* @param digest_len output digest word length
*         This parameter can be one of the following values:
*            @arg HASH_SHA512_DIGEST_WORD_SIZE : SHA512 digest word length
*            @arg HASH_SHA384_DIGEST_WORD_SIZE : SHA384 digest word length
*            @arg HASH_SHA256_DIGEST_WORD_SIZE : SHA256 digest word length
*            @arg HASH_SHA224_DIGEST_WORD_SIZE : SHA224 digest word length
*            @arg HASH_SHA1_DIGEST_WORD_SIZE : SHA1 digest word length
*            @arg HASH_MD5_DIGEST_WORD_SIZE : MD5 digest word length
*            @arg HASH_SM3_DIGEST_WORD_SIZE : SM3 digest word length
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_hmac_starts(HASH_HandleTypeDef* hHash, uint16_t algo, uint8_t *Key, uint32_t Keylen, uint8_t block_size, uint8_t digest_len);

/**
* @brief Appending message for HMAC calculation
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param algo algorithm selection
*         This parameter can be one of the following values:
*            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
*            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
*            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
* @param Input the address of input message data buffer
* @param Ilen data length of the input message data in byte
* @param block_size block size
*         This parameter can be one of the following values:
*            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
*            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
*            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
*            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
*            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
*            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
*            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_hmac_update(HASH_HandleTypeDef* hHash, uint16_t algo, uint8_t *Input, uint32_t Ilen, uint8_t block_size);

/**
* @brief Appending last block message for HMAC calculation
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param algo algorithm selection
*         This parameter can be one of the following values:
*            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
*            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
*            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
*            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
* @param block_size block size
*         This parameter can be one of the following values:
*            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
*            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
*            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
*            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
*            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
*            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
*            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_hmac_finish(HASH_HandleTypeDef* hHash, uint16_t algo, uint8_t block_size);

/**
* @brief Key end operation to get HMAC result
* 
* @param hHash pointer to a HASH_HandleTypeDef structure that contains
*         the configuration information for HASH module
* @param Output point to output buffer
* @param block_size block size
*         This parameter can be one of the following values:
*            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
*            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
*            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
*            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
*            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
*            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
*            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
* @param digest_len output digest word length
*         This parameter can be one of the following values:
*            @arg HASH_SHA512_DIGEST_WORD_SIZE : SHA512 digest word length
*            @arg HASH_SHA384_DIGEST_WORD_SIZE : SHA384 digest word length
*            @arg HASH_SHA256_DIGEST_WORD_SIZE : SHA256 digest word length
*            @arg HASH_SHA224_DIGEST_WORD_SIZE : SHA224 digest word length
*            @arg HASH_SHA1_DIGEST_WORD_SIZE : SHA1 digest word length
*            @arg HASH_MD5_DIGEST_WORD_SIZE : MD5 digest word length
*            @arg HASH_SM3_DIGEST_WORD_SIZE : SM3 digest word length
* @param rev_flg output word endian switch flag
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus hash_hmac_ends(HASH_HandleTypeDef* hHash, uint8_t *Output, uint8_t block_size, uint8_t digest_len, uint8_t rev_flg);


#ifdef __cplusplus
}
#endif

#endif
