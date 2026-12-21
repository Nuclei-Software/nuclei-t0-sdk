
#ifndef _T0_CRYP_ALGO_H_
#define _T0_CRYP_ALGO_H_

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0_cryp.h"

#define CRYP_TIMEOUT                            ((uint32_t) 0xFFFFFFFF)     /*!< timeout cycle */
#define CRYP_LEN_INTEGER(len, n)                ((len % n) ? (len - (len % n) + n) : len)  /* Integer len to multiple of n */

/**
* @brief  Get DMA transfer status when appending data is DMA method
* 
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  dir
*         This parameter can be one of the following values:
*            @arg 0 : Get CRYP_TX_DMA full transfer irq status
*            @arg 1 : Get CRYP_RX_DMA full transfer irq status.
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus cryp_dma_status_get(CRYP_HandleTypeDef* hcryp, uint8_t dir);


/**
* @brief  Generate DecryptKey used AES/SM4 in CBC or ECB Mode
* 
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  algo algorithm select.
*         This parameter can be one of the following values:
*            @arg CRYP_RF_CR_ALGO_AES : AES algorithm.
*            @arg CRYP_RF_CR_ALGO_SM4 : SM4 algorithm.
* @param  keyaddr key values for generating DecryptKey.
* @param  Keysize key length.
*         This parameter can be one of the following values:
*            @arg 128 : Key length 128bit.
*            @arg 192 : Key length 192bit, only for AES algorithm.
*            @arg 256 : Key length 256bit, only for AES algorithm.
* @param  key_prepare pointer to the returned buffer storing the DecryptKey.
*/
void cryp_key_prepare(CRYP_HandleTypeDef* hcryp, uint32_t algo, uint8_t * keyaddr, uint16_t Keysize, uint8_t * key_prepare);

/**
* @brief  Encrypt and decrypt using AES in CBC Mode
* 
* @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*          This parameter can be one of the following values:
*            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
*            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
* @param  InitVectors Initialisation Vectors used for AES algorithm.
* @param  keyaddr Keys used for AES algorithm.
* @param  Keysize length of the Key
*         This parameter can be one of the following values:
*            @arg 128 : Key length 128bit.
*            @arg 192 : Key length 192bit.
*            @arg 256 : Key length 256bit.
* @param  Input pointer to the Input buffer.
* @param  Ilength length of the Input buffer.
* @param  Output pointer to the returned buffer.
* 
* @retval 0  operation done
* @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
* @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
* @retval 3 Error, Input buffer length is zero
* @retval 4 Error, timeout
*/
uint8_t cryp_aes_cbc(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t *InitVectors, uint8_t *keyaddr, uint16_t Keysize, uint8_t *Input, uint32_t Ilength, uint8_t *Output);

/**
* @brief  Encrypt and decrypt using AES in ECB Mode
* 
* @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*          This parameter can be one of the following values:
*            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
*            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
* @param  keyaddr Keys used for AES algorithm.
* @param  Keysize length of the Key
*         This parameter can be one of the following values:
*            @arg 128 : Key length 128bit.
*            @arg 192 : Key length 192bit.
*            @arg 256 : Key length 256bit.
* @param  Input pointer to the Input buffer.
* @param  Ilength length of the Input buffer.
* @param  Output pointer to the returned buffer.
* 
* @retval 0  operation done
* @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
* @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
* @retval 3 Error, Input buffer length is zero
* @retval 4 Error, timeout
*/
uint8_t cryp_aes_ecb(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint8_t *keyaddr, uint16_t Keysize, uint8_t *Input, uint32_t Ilength, uint8_t *Output);

/**
* @brief  Encrypt and decrypt using AES in CTR Mode
* 
* @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*          This parameter can be one of the following values:
*            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
*            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
* @param  InitVectors Initialisation Vectors used for AES algorithm.
* @param  keyaddr Keys used for AES algorithm.
* @param  Keysize length of the Key
*         This parameter can be one of the following values:
*            @arg 128 : Key length 128bit.
*            @arg 192 : Key length 192bit.
*            @arg 256 : Key length 256bit.
* @param  Input pointer to the Input buffer.
* @param  Ilength length of the Input buffer.
* @param  Output pointer to the returned buffer.
* 
* @retval 0  operation done
* @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
* @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
* @retval 3 Error, Input buffer length is zero
* @retval 4 Error, timeout
*/
uint8_t cryp_aes_ctr(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t *InitVectors, uint8_t *keyaddr, uint16_t Keysize, uint8_t *Input, uint32_t Ilength, uint8_t *Output);

/**
  * @brief  Encrypt and decrypt using AES in GCM Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  InitVectors Initialisation Vectors used for AES algorithm.
  * @param  key Key used for AES algorithm.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @param  Input pointer to the Input buffer.
  * @param  ILength length of the Input buffer.
  * @param  Header pointer to the additional authenticated buffer.
  * @param  HLength length of the additional authenticated buffer.
  * @param  Output pointer to the returned buffer.
  * @param  AuthTAG pointer to the AuthTAG buffer.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_aes_gcm(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t *InitVectors, uint32_t *key,
                         uint16_t Keysize, uint8_t *Input, uint32_t ILength,
                         uint8_t *Header, uint32_t HLength,
                         uint8_t *Output, uint8_t *AuthTAG);

/**
  * @brief  Encrypt and decrypt using AES in CCM Mode.
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  Nonce the nounce used for AES algorithm. It shall be unique for each processing.
  * @param  NonceSize length of the Nonce, must be a 7, 8, 9, 10, 11, 12 or 13.
  * @param  Key pointer to the key buffer.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @param  Input pointer to the Input buffer.
  * @param  ILength length of the Input buffer in bytes
  * @param  Header pointer to the header buffer.
  * @param  HLength length of the header buffer in bytes.
  * @param  HBuffer pointer to temporary buffer used to append the header
  *         HBuffer size must be equal to Hlength + 21
  * @param  Output pointer to the returned buffer.
  * @param  AuthTAG pointer to the authentication TAG buffer.
  * @param  TAGSize the size of the TAG (called also MAC).
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_aes_ccm(CRYP_HandleTypeDef* hcryp, 
                       uint8_t Mode,
                       uint8_t* Nonce, uint32_t NonceSize,
                       uint8_t *Key, uint16_t Keysize,
                       uint8_t *Input, uint32_t ILength,
                       uint8_t *Header, uint32_t HLength, uint8_t *HBuffer,
                       uint8_t *Output,
                       uint8_t *AuthTAG, uint32_t TAGSize);

/**
  * @brief  Generate authentication code using AES in GMAC Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter only can be the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  * @param  InitVectors Initialisation Vectors used for AES algorithm.
  * @param  key Key used for AES algorithm.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @param  Header pointer to the additional authenticated buffer.
  * @param  HLength length of the additional authenticated buffer.
  * @param  AuthTAG pointer to the AuthTAG buffer.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_aes_gmac(CRYP_HandleTypeDef* hcryp, uint8_t Mode,uint32_t *InitVectors, uint32_t *key,
                         uint16_t Keysize, uint8_t *Header, uint32_t HLength, uint8_t *AuthTAG);

/**
* @brief  Encrypt and decrypt using SM4 in CBC Mode
* 
* @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*          This parameter can be one of the following values:
*            @arg MODE_ENCRYPT: Encryption
*            @arg MODE_DECRYPT: Decryption
* @param  InitVectors Initialisation Vectors used for SM4 algorithm.
* @param  keyaddr Key used for SM4 algorithm, the length of the key must be 128bits.
* @param  Input pointer to the Input buffer.
* @param  Ilength length of the Input buffer.
* @param  Output pointer to the returned buffer.
* 
* @retval 0  operation done
* @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
* @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
* @retval 3 Error, Input buffer length is zero
* @retval 4 Error, timeout
*/
uint8_t cryp_sm4_cbc(CRYP_HandleTypeDef* hcryp, uint32_t Mode, uint32_t *InitVectors, uint8_t *keyaddr, uint8_t *Input, uint32_t Ilength, uint8_t *Output);

/**
* @brief  Encrypt and decrypt using SM4 in ECB Mode
* 
* @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*          This parameter can be one of the following values:
*            @arg MODE_ENCRYPT: Encryption
*            @arg MODE_DECRYPT: Decryption
* @param  keyaddr Key used for SM4 algorithm, the length of the key must be 128bits.
* @param  Input pointer to the Input buffer.
* @param  Ilength length of the Input buffer.
* @param  Output pointer to the returned buffer.
* 
* @retval 0  operation done
* @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
* @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
* @retval 3 Error, Input buffer length is zero
* @retval 4 Error, timeout
*/
uint8_t cryp_sm4_ecb(CRYP_HandleTypeDef* hcryp, uint8_t Mode,uint8_t *keyaddr, uint8_t *Input, uint32_t Ilength, uint8_t *Output);

/**
* @brief  Encrypt and decrypt using SM4 in CTR Mode
* 
* @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*          This parameter can be one of the following values:
*            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
*            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
* @param  InitVectors Initialisation Vectors used for SM4 algorithm.
* @param  keyaddr Keys used for SM4 algorithm, the length of the key must be 128bits.
* @param  Input pointer to the Input buffer.
* @param  Ilength length of the Input buffer.
* @param  Output pointer to the returned buffer.
* 
* @retval 0  operation done
* @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
* @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
* @retval 3 Error, Input buffer length is zero
* @retval 4 Error, timeout
*/
uint8_t cryp_sm4_ctr(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t *InitVectors, uint8_t *keyaddr, uint8_t *Input, uint32_t Ilength, uint8_t *Output);

/**
  * @brief  Encrypt and decrypt using SM4 in GCM Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg MODE_ENCRYPT: Encryption
  *            @arg MODE_DECRYPT: Decryption
  * @param  InitVectors Initialisation Vectors used for SM4 algorithm.
  * @param  key Key used for SM4 algorithm, the length of the key must be 128bits.
  * @param  Input pointer to the Input buffer.
  * @param  ILength length of the Input buffer.
  * @param  Header pointer to the additional authenticated buffer.
  * @param  HLength length of the additional authenticated buffer.
  * @param  Output pointer to the returned buffer.
  * @param  AuthTAG pointer to the AuthTAG buffer.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_sm4_gcm(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t *InitVectors, uint32_t *key,
                       uint8_t *Input, uint32_t ILength,
                       uint8_t *Header, uint32_t HLength,
                       uint8_t *Output, uint8_t *AuthTAG);

/**
  * @brief  Encrypt and decrypt using SM4 in CCM Mode.
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  Nonce the nounce used for SM4 algorithm. It shall be unique for each processing.
  * @param  NonceSize length of the Nonce, must be a 7, 8, 9, 10, 11, 12 or 13.
  * @param  Key Key used for SM4 algorithm, the length of the key must be 128bits.
  * @param  Input pointer to the Input buffer.
  * @param  ILength length of the Input buffer in bytes.
  * @param  Header pointer to the header buffer.
  * @param  HLength length of the header buffer in bytes.
  * @param  HBuffer pointer to temporary buffer used to append the header
  *         HBuffer size must be equal to Hlength + 21
  * @param  Output pointer to the returned buffer.
  * @param  AuthTAG pointer to the authentication TAG buffer.
  * @param  TAGSize the size of the TAG (called also MAC).
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_sm4_ccm(CRYP_HandleTypeDef* hcryp, 
                       uint8_t Mode,
                       uint8_t* Nonce, uint32_t NonceSize,
                       uint8_t *Key,
                       uint8_t *Input, uint32_t ILength,
                       uint8_t *Header, uint32_t HLength, uint8_t *HBuffer,
                       uint8_t *Output,
                       uint8_t *AuthTAG, uint32_t TAGSize);
/**
* @brief  Generate authentication code using SM4 in GMAC Mode
* 
*
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*          This parameter can be one of the following values:
*            @arg MODE_ENCRYPT: Encryption
*            @arg MODE_DECRYPT: Decryption
* @param  InitVectors Initialisation Vectors used for SM4 algorithm.
* @param  key Key used for SM4 algorithm, the length of the key must be 128bits.
* @param  Header pointer to the additional authenticated buffer.
* @param  HLength length of the additional authenticated buffer.
* @param  AuthTAG pointer to the AuthTAG buffer.
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus cryp_sm4_gmac(CRYP_HandleTypeDef* hcryp, uint8_t Mode,uint32_t *InitVectors, uint32_t *key, uint8_t *Header, uint32_t HLength, uint8_t *AuthTAG);


/**
* @brief  Encrypt and decrypt using DES in CBC Mode
* 
* @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*          This parameter can be one of the following values:
*            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
*            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
* @param  Key Key used for DES algorithm.
* @param  InitVectors Initialisation Vectors used for DES algorithm.
* @param  Ilength length of the Input buffer
* @param  Input pointer to the Input buffer.
* @param  Output pointer to the returned buffer.
* 
* @retval 0  operation done
* @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
* @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
* @retval 3 Error, Input buffer length is zero
* @retval 4 Error, timeout
*/
uint8_t cryp_des_cbc(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint8_t Key[8], uint8_t InitVectors[8], uint8_t *Input, uint32_t Ilength, uint8_t *Output);

/**
* @brief  Encrypt and decrypt using DES in ECB Mode
* 
* @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*           This parameter can be one of the following values:
*            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
*            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
* @param  Key Key used for DES algorithm.
* @param  Ilength length of the Input buffer.
* @param  Input pointer to the Input buffer.
* @param  Output pointer to the returned buffer.
* 
* @retval 0  operation done
* @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
* @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
* @retval 3 Error, Input buffer length is zero
* @retval 4 Error, timeout
*/
uint8_t cryp_des_ecb(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint8_t Key[8], uint8_t *Input, uint32_t Ilength, uint8_t *Output);

/**
* @brief  Encrypt and decrypt using TDES in CBC Mode
* 
* @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*           This parameter can be one of the following values:
*            @arg MODE_ENCRYPT: Encryption
*            @arg MODE_DECRYPT: Decryption
* @param  Key Key used for TDES algorithm.
* @param  Keysize length of the Key
*         This parameter can be one of the following values:
*            @arg 128 : Key length 128bit.
*            @arg 192 : Key length 192bit.
* @param  InitVectors Initialisation Vectors used for TDES algorithm.
* @param  Input pointer to the Input buffer.
* @param  Ilength length of the Input buffer.
* @param  Output pointer to the returned buffer.
* 
* @retval 0  operation done
* @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
* @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
* @retval 3 Error, Input buffer length is zero
* @retval 4 Error, timeout
*/
uint8_t cryp_tdes_cbc(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint8_t *Key, uint16_t Keysize, uint8_t InitVectors[8], uint8_t *Input, uint32_t Ilength, uint8_t *Output);

/**
* @brief  Encrypt and decrypt using TDES in ECB Mode
* 
* @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  Mode encryption or decryption Mode.
*           This parameter can be one of the following values:
*            @arg MODE_ENCRYPT: Encryption
*            @arg MODE_DECRYPT: Decryption
* @param  Key Key used for TDES algorithm.
* @param  Keysize length of the Key
*         This parameter can be one of the following values:
*            @arg 128 : Key length 128bit.
*            @arg 192 : Key length 192bit.
* @param  Ilength length of the Input buffer.
* @param  Input pointer to the Input buffer.
* @param  Output pointer to the returned buffer.
* 
* @retval 0  operation done
* @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
* @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
* @retval 3 Error, Input buffer length is zero
* @retval 4 Error, timeout
*/
uint8_t cryp_tdes_ecb(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint8_t *Key, uint16_t Keysize, uint8_t *Input, uint32_t Ilength, uint8_t *Output);


/**
  * @brief  Suspend after encrypt or decrypt one block
  *
  * @note can not use DMA to append data.
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  algo algorithm selection.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGO_DES: DES algorithm
  *            @arg CRYP_RF_CR_ALGO_TDES: TDES algorithm
  *            @arg CRYP_RF_CR_ALGO_AES: AES algorithm
  *            @arg CRYP_RF_CR_ALGO_SM4: SM4 algorithm
  * @param  algo_mode algorithm mode selection.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGOMODE_ECB: ECB mode
  *            @arg CRYP_RF_CR_ALGOMODE_CBC: CBC mode
  *            @arg CRYP_RF_CR_ALGOMODE_CTR: CTR mode, only for AES & SM4 algorithm
  *            @arg CRYP_RF_CR_ALGOMODE_GCM: GCM mode, only for AES & SM4 algorithm
  *            @arg CRYP_RF_CR_ALGOMODE_GCM: CCM mode, only for AES & SM4 algorithm
  * @param  CRYP_ContextRestore pointer to CRYP_Restore_Contents structure for restoring.
  * @param  InitVectors: Initialisation Vectors.
  * @param  keyaddr Key used for encrypt or decrypt.
  * @param  Keysize key length.
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @note For DES algorithm is invalid, and TDES algorithm has no option 256
  * @param  Input: pointer to the Input buffer.
  * @param  Ilength: length of the Input buffer.
  * @param  Output: pointer to the returned buffer.
  * @param  blockLen: one block length in bytes .
  *           AES & SM4 algorithm is 16, TDES & DES is 8
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_suspend_operation(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t algo, uint32_t algo_mode, CRYP_Restore_Contents *CRYP_ContextRestore, 
                                 uint32_t *InitVectors, uint8_t *keyaddr, uint16_t Keysize, uint8_t *Input, uint32_t Ilength, uint8_t *Output, uint8_t blockLen);
/**
* @brief  Resume to continue encrypt or decrypt
* 
* @note can not use DMA to append data.
* @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
*         the configuration information for CRYP module
* @param  CRYP_ContextRestore pointer to CRYP_Restore_Contents structure for restoring.
* @param  Input: pointer to the Input buffer.
* @param  Ilength: length of the Input buffer.
* @param  Output: pointer to the returned buffer.
* @param  blockLen: one block length in bytes
*           AES & SM4 algorithm is 16, TDES & DES is 8
* 
* @return An ErrStatus enumeration value:
*          - SUCCESS: Operation done
*          - ERROR: Operation failed
*/
ErrStatus cryp_resume_operation(CRYP_HandleTypeDef* hcryp, CRYP_Restore_Contents *CRYP_ContextRestore, uint8_t *Input, uint32_t Ilength, uint8_t *Output, uint8_t blockLen);

#ifdef __cplusplus
}
#endif
#endif
