
#ifndef _T0_MAILBOX_H
#define _T0_MAILBOX_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "t0.h"

#define MAILBOX_RF_OPT_ACTIVE_HOST_N_OFS                6        /*!< MAILBOX RF OPT: OPT_ACTIVE_HOST_N Bits Offset */                
#define MAILBOX_RF_OPT_MASTER_ID_OFS                    12       /*!< MAILBOX RF OPT: OPT_MASTER_ID Bits Offset */
#define MAILBOX_RF_OPT_MY_ID_OFS                        18       /*!< MAILBOX RF OPT: OPT_MY_ID Bits Offset */

#define MAILBOX_RF_IP_VER_OFFSET                                             0x0 /*!< IP Version Number */
#define MAILBOX_RF_GIT_VER_OFFSET                                            0x4 /*!< Git Version Number */
#define MAILBOX_RF_CSR_OFFSET                                                0x8 /*!< MAILBOX control/status register */
#define MAILBOX_RF_RESET_OFFSET                                              0xc /*!< MAILBOX reset register */
#define MAILBOX_RF_LINKID0_OFFSET                                            0x10 /*!< MAILBOX link id register */
#define MAILBOX_RF_LOCKOUT0_OFFSET                                           0x18 /*!< MAILBOX lockout0 register */
#define MAILBOX_RF_INTEN_OFFSET                                              0x38 /*!< Individual enable control bits per interrupt input: 0b = Disable. 1b = Enalbe. */
#define MAILBOX_RF_INTST_OFFSET                                              0x3c /*!< These bits reflect the status of the interrupts: 0b = Inactive. 1b = Pending. Write 1 to to clear status bit. */
#define MAILBOX_RF_OPT_OFFSET                                                0x5c /*!< MAILBOX internal configure options */
#define MAILBOX_ACTIVE_HOST_NUM                                              (4) /*!< RTL support the max number of host */
#define MAILBOX_BASE_ADDR_OFFSET                                             0x2000          /*!< mailbox in or out address offset */
#define MAILBOX_AVALIABLE_MAX_NUM                                            (4)  /*!< RTL support the max number of mailbox */
#define MAILBOX_SPACE_OFFSET                                                 1024            /*!< mailbox space offset in byte */
#define MAILBOX_SIZE_IN_BYTE                                                 256             /*!< mailbox size in byte*/ 

 /* ===== MAILBOX RF IP_VER Register definition ===== */
#define MAILBOX_RF_IP_VER_IP_VER                       BITS(0,23)                
 
 /* ===== MAILBOX RF GIT_VER Register definition ===== */
#define MAILBOX_RF_GIT_VER_GIT_VER                      BITS(0,31)                
 
 /* ===== MAILBOX RF CSR Register definition ===== */
#define MAILBOX_RF_CSR_MBX0_IN                      BIT(0)                                      /*!< Read : can only be read as 1b by the Host linked to Mailbox 0: - 1'b0: non-full: non-full: Input Mailbox 0 is available and ready to receive a new token. - 1'b1: full: full: Input Mailbox 0 contains a token that is handed over to the Internal Controller.   Write : The linked host set this bit to 1 after writing a token into input Mailbox 0. This bit will be cleared after internal controler read token from input mailbox 0. */
#define MAILBOX_RF_CSR_MBX0_IN_OFS                  0U                                          /*!< MAILBOX RF CSR: MBX0_IN Bit Offset */
#define MAILBOX_RF_CSR_MBX0_IN_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAILBOX RF CSR: MBX0_IN Bit Value */  
#define MAILBOX_RF_CSR_MBX0_IN_NON_FULL                  0x0UL                                                 /*!< NON_FULL */
#define MAILBOX_RF_CSR_MBX0_IN_FULL                      BIT(0)                                                   /*!< FULL */

/**
  * @brief Check the MAILBOX_RF csr mbx0_in bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mbx0_in bit.
  * @retval 1 This is a valid mbx0_in bit.
  */
#define IS_MAILBOX_RF_CSR_MBX0_IN(regval)                (                                          ((regval) == MAILBOX_RF_CSR_MBX0_IN_NON_FULL            ) ||                                           ((regval) == MAILBOX_RF_CSR_MBX0_IN_FULL                )                                                   )

#define MAILBOX_RF_CSR_MBX0_OUT                     BIT(1)                                      /*!< Read : can only be read as 1b by the Host linked to Mailbox 0: - 1'b0: non-full: non-full: Output Mailbox 0 is empty. - 1'b1: full: full: Output Mailbox 0 contains an output token for this Host, who can now read the output Mailbox RAM. Write :  The Host for whom the token in Output Mailbox 0 is meant can clear the mbx0_out_full bit by a writing 1b here. The mbx0_out_full will be set by the Internal Controller. */
#define MAILBOX_RF_CSR_MBX0_OUT_OFS                 1U                                          /*!< MAILBOX RF CSR: MBX0_OUT Bit Offset */
#define MAILBOX_RF_CSR_MBX0_OUT_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< MAILBOX RF CSR: MBX0_OUT Bit Value */  
#define MAILBOX_RF_CSR_MBX0_OUT_NON_FULL                 0x0UL                                                 /*!< NON_FULL */
#define MAILBOX_RF_CSR_MBX0_OUT_FULL                     BIT(1)                                                   /*!< FULL */

/**
  * @brief Check the MAILBOX_RF csr mbx0_out bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mbx0_out bit.
  * @retval 1 This is a valid mbx0_out bit.
  */
#define IS_MAILBOX_RF_CSR_MBX0_OUT(regval)               (                                         ((regval) == MAILBOX_RF_CSR_MBX0_OUT_NON_FULL            ) ||                                          ((regval) == MAILBOX_RF_CSR_MBX0_OUT_FULL                )                                                   )

#define MAILBOX_RF_CSR_MBX0                         BIT(2)                                      /*!< Read : - 1'b0: non-link: non-link: This Host is not linked to Mailbox 0. - 1'b1: link: link: This Host is linked to Mailbox 0. Write :  Writing a 1b links Mailbox 0 to this Host - can only be done if Input Mailbox 0 was not filled at the time of this write action AND Input Mailbox 0 was not already linked to another Host. If the linking succeeded, then this bit will become 1b. Note : When this bit is set using a protected write access, the corresponding mbx_prot_acc bit in the MAILBOX_LINKID register will set for the corresponding mailbox: indicating all further accesses to the mailbox must be performed with a protected access. */
#define MAILBOX_RF_CSR_MBX0_OFS                     2U                                          /*!< MAILBOX RF CSR: MBX0 Bit Offset */
#define MAILBOX_RF_CSR_MBX0_VAL(regval)                 (BIT(2) & ((uint32_t)(regval) << 2))        /*!< MAILBOX RF CSR: MBX0 Bit Value */  
#define MAILBOX_RF_CSR_MBX0_NON_LINK                     0x0UL                                                 /*!< NON_LINK */
#define MAILBOX_RF_CSR_MBX0_LINK                         BIT(2)                                                   /*!< LINK */

/**
  * @brief Check the MAILBOX_RF csr mbx0 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mbx0 bit.
  * @retval 1 This is a valid mbx0 bit.
  */
#define IS_MAILBOX_RF_CSR_MBX0(regval)                   (                                             ((regval) == MAILBOX_RF_CSR_MBX0_NON_LINK            ) ||                                              ((regval) == MAILBOX_RF_CSR_MBX0_LINK                )                                                   )

#define MAILBOX_RF_CSR_MBX0_UNLINK                  BIT(3)                                      /*!< Read : available for link - 1'b0: unavailable: unavailable: Input Mailbox 0 is linked to a Host or filled with a token being processed. - 1'b1: available: available: Input Mailbox 0 is available for linking by this Host and does not contain a token. Write : unlink Writing a 1b un-links Mailbox 0 from this Host and clears the mbx0_linked bit in MAILBOX_STAT - may be written 1b at the same time as writing a 1b to the mbx0_in_full bit, indicating that the command can be handled and another Host can link to Input Mailbox 0. A static link to a Mailbox 0 is maintained by NOT writing a 1b here. Writing a 1b by a Host not linked to Mailbox 0 or writing a 0b by any Host has no effect. Note: If the mbx_prot_acc bit in the MAILBOX_LINKID register is set for the corresponding mailbox, the un-link operation must be performed with a protected write access. */
#define MAILBOX_RF_CSR_MBX0_UNLINK_OFS              3U                                          /*!< MAILBOX RF CSR: MBX0_UNLINK Bit Offset */
#define MAILBOX_RF_CSR_MBX0_UNLINK_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< MAILBOX RF CSR: MBX0_UNLINK Bit Value */  
#define MAILBOX_RF_CSR_MBX0_UNLINK_UNAVAILABLE             0x0UL                                                 /*!< UNAVAILABLE */
#define MAILBOX_RF_CSR_MBX0_UNLINK_AVAILABLE             BIT(3)                                                   /*!< AVAILABLE */

/**
  * @brief Check the MAILBOX_RF csr mbx0_unlink bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mbx0_unlink bit.
  * @retval 1 This is a valid mbx0_unlink bit.
  */
#define IS_MAILBOX_RF_CSR_MBX0_UNLINK(regval)            (                                      ((regval) == MAILBOX_RF_CSR_MBX0_UNLINK_UNAVAILABLE         ) ||                                       ((regval) == MAILBOX_RF_CSR_MBX0_UNLINK_AVAILABLE           )                                                   )

 /* ===== MAILBOX RF RESET Register definition ===== */
#define MAILBOX_RF_RESET_MBX0_OUT_EMPTY               BIT(1)                                      /*!< Set-only: The master Host can clear the mbx0_out_full bit in MBX_CSR by a writing 1b here. Writing a 1b by another Host or writing a 0b by any Host has no effect. */
#define MAILBOX_RF_RESET_MBX0_OUT_EMPTY_OFS           1U                                          /*!< MAILBOX RF RESET: MBX0_OUT_EMPTY Bit Offset */
#define MAILBOX_RF_RESET_MBX0_OUT_EMPTY_VAL(regval)       (BIT(1) & ((uint32_t)(regval) << 1))        /*!< MAILBOX RF RESET: MBX0_OUT_EMPTY Bit Value */  
#define MAILBOX_RF_RESET_MBX0_UNLINK                  BIT(3)                                      /*!< Set-only: The master Host can un-link Mailbox 0 from its current Host by writing a 1b here, clearing the mbx0_linked bit in MBX_CSR. Writing a 1b by another Host or writing a 0b by any Host has no effect. Note: The master Host must use a protected write-access; a non-protected access has no effect. */
#define MAILBOX_RF_RESET_MBX0_UNLINK_OFS              3U                                          /*!< MAILBOX RF RESET: MBX0_UNLINK Bit Offset */
#define MAILBOX_RF_RESET_MBX0_UNLINK_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< MAILBOX RF RESET: MBX0_UNLINK Bit Value */  
 
 /* ===== MAILBOX RF LINKID0 Register definition ===== */
#define MAILBOX_RF_LINKID0_MBX0_LINK_ID                 BIT(0)                                      /*!< indicates the Host cpu_id of the Host linked to input Mailbox 0. */
#define MAILBOX_RF_LINKID0_MBX0_ACCESS                  BIT(7)                                      /*!< -  1'b0: non-protected: non-protected: Mailbox 0 can be accessed by the Host using protected or non-protected access. -  1'b1: protected: protected: Mailbox 0 is only accessible if the Host uses protected access. */
#define MAILBOX_RF_LINKID0_MBX0_ACCESS_NON_PROTECTED             ((uint32_t)(0) << 7)                                               /*!< NON_PROTECTED */
#define MAILBOX_RF_LINKID0_MBX0_ACCESS_PROTECTED             ((uint32_t)(1) << 7)                                               /*!< PROTECTED */

/**
  * @brief Check the MAILBOX_RF linkid0 mbx0_access bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mbx0_access bit.
  * @retval 1 This is a valid mbx0_access bit.
  */
#define IS_MAILBOX_RF_LINKID0_MBX0_ACCESS(regval)            (                                      ((regval) == MAILBOX_RF_LINKID0_MBX0_ACCESS_NON_PROTECTED       ) ||                                       ((regval) == MAILBOX_RF_LINKID0_MBX0_ACCESS_PROTECTED           )                                                   )

 /* ===== MAILBOX RF LOCKOUT0 Register definition ===== */
#define MAILBOX_RF_LOCKOUT0_MBX0                         BIT(0)                                      /*!< Bit map indicating which Hosts are blocked from accessing mailbox 0, a 1b in bit [n] blocks Host cpu_id n. */
#define MAILBOX_RF_LOCKOUT0_MBX0_OFS                     0U                                          /*!< MAILBOX RF LOCKOUT0: MBX0 Bit Offset */
#define MAILBOX_RF_LOCKOUT0_MBX0_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAILBOX RF LOCKOUT0: MBX0 Bit Value */  
 
 /* ===== MAILBOX RF INTEN Register definition ===== */
#define MAILBOX_RF_INTEN_MBX0_IFRE                    BIT(0)                                      /*!< The Host is linked to mailbox 0, and that mailbox is currently not full. */
#define MAILBOX_RF_INTEN_MBX0_IFRE_OFS                0U                                          /*!< MAILBOX RF INTEN: MBX0_IFRE Bit Offset */
#define MAILBOX_RF_INTEN_MBX0_IFRE_VAL(regval)            (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAILBOX RF INTEN: MBX0_IFRE Bit Value */  
#define MAILBOX_RF_INTEN_MBX0_DONE                    BIT(1)                                      /*!< the output mailbox 0 contains a result token intended for the Host. */
#define MAILBOX_RF_INTEN_MBX0_DONE_OFS                1U                                          /*!< MAILBOX RF INTEN: MBX0_DONE Bit Offset */
#define MAILBOX_RF_INTEN_MBX0_DONE_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< MAILBOX RF INTEN: MBX0_DONE Bit Value */  
#define MAILBOX_RF_INTEN_MBX_LINKABLE                 BIT(16)                                      /*!< This interrupt signal indicates that at least one more mailbox can be linked by the Host accessing this register (there is a non-linked, empty input mailbox where the lockout bit is 0b for this Host). */
#define MAILBOX_RF_INTEN_MBX_LINKABLE_OFS             16U                                          /*!< MAILBOX RF INTEN: MBX_LINKABLE Bit Offset */
#define MAILBOX_RF_INTEN_MBX_LINKABLE_VAL(regval)         (BIT(16) & ((uint32_t)(regval) << 16))        /*!< MAILBOX RF INTEN: MBX_LINKABLE Bit Value */  
 
 /* ===== MAILBOX RF INTST Register definition ===== */
#define MAILBOX_RF_INTST_MBX0_IFRE                    BIT(0)                                      /*!< The Host is linked to mailbox 0, and that mailbox is currently not full. */
#define MAILBOX_RF_INTST_MBX0_IFRE_OFS                0U                                          /*!< MAILBOX RF INTST: MBX0_IFRE Bit Offset */
#define MAILBOX_RF_INTST_MBX0_IFRE_VAL(regval)            (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAILBOX RF INTST: MBX0_IFRE Bit Value */  
#define MAILBOX_RF_INTST_MBX0_DONE                    BIT(1)                                      /*!< the output mailbox 0 contains a result token intended for the Host. */
#define MAILBOX_RF_INTST_MBX0_DONE_OFS                1U                                          /*!< MAILBOX RF INTST: MBX0_DONE Bit Offset */
#define MAILBOX_RF_INTST_MBX0_DONE_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< MAILBOX RF INTST: MBX0_DONE Bit Value */  
#define MAILBOX_RF_INTST_MBX_LINKABLE                 BIT(16)                                      /*!< This interrupt signal indicates that at least one more mailbox can be linked by the Host accessing this register (there is a non-linked, empty input mailbox where the lockout bit is 0b for this Host). */
#define MAILBOX_RF_INTST_MBX_LINKABLE_OFS             16U                                          /*!< MAILBOX RF INTST: MBX_LINKABLE Bit Offset */
#define MAILBOX_RF_INTST_MBX_LINKABLE_VAL(regval)         (BIT(16) & ((uint32_t)(regval) << 16))        /*!< MAILBOX RF INTST: MBX_LINKABLE Bit Value */  
 
 /* ===== MAILBOX RF OPT Register definition ===== */
#define MAILBOX_RF_OPT_MBX_NUM                      BITS(0,3)                
#define MAILBOX_RF_OPT_MBX_SIZE                     BITS(4,5)                
#define MAILBOX_RF_OPT_MBX_SIZE_128_BYTES                ((uint32_t)(0) << 4)                                                   /*!< 128_BYTES */
#define MAILBOX_RF_OPT_MBX_SIZE_256_BYTES                ((uint32_t)(1) << 4)                                                   /*!< 256_BYTES */
#define MAILBOX_RF_OPT_MBX_SIZE_512_BYTES                ((uint32_t)(2) << 4)                                                   /*!< 512_BYTES */
#define MAILBOX_RF_OPT_MBX_SIZE_1K_BYTES                 ((uint32_t)(3) << 4)                                                   /*!< 1K_BYTES */

/**
  * @brief Check the MAILBOX_RF opt mbx_size bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mbx_size bits.
  * @retval 1 This is a valid mbx_size bits.
  */
#define IS_MAILBOX_RF_OPT_MBX_SIZE(regval)               (                                         ((regval) == MAILBOX_RF_OPT_MBX_SIZE_128_BYTES           ) ||                                          ((regval) == MAILBOX_RF_OPT_MBX_SIZE_256_BYTES           ) ||                                          ((regval) == MAILBOX_RF_OPT_MBX_SIZE_512_BYTES           ) ||                                          ((regval) == MAILBOX_RF_OPT_MBX_SIZE_1K_BYTES            )                                                   )

#define MAILBOX_RF_OPT_ACTIVE_HOST_N                BITS(6,7)                
#define MAILBOX_RF_OPT_MASTER_ID                    BIT(12)                                      /*!< Value on the cpu_id input that designates the master Host. */
#define MAILBOX_RF_OPT_PROT_AV                      BIT(17)                                      /*!< support the protection,This bit is always one. */
#define MAILBOX_RF_OPT_MY_ID                        BIT(18)                                      /*!< Host ID code for the Host that is actually reading this register, the value of the cpu_id input used during the read access. */
#define MAILBOX_RF_OPT_PROT                         BIT(23)                                      /*!< Indicates the current protection bit value of the Host actually reading this register. */
/**
  * @brief  Get mailbox specified LOCKOUT register value.
  * @param  HANDLE MAILBOX handle
  * @param  NUM specifies the LOCKOUT register.
  *          This parameter can be 0 ~ (4 - 1):
  * @retval The value of the appointed LOCKOUT register
  */
#define MAILBOX_LOCKOUT_REG(HANDLE, NUM)     (REG32((uint32_t)((uint32_t)(HANDLE) + MAILBOX_RF_LOCKOUT0_OFFSET + (0x04*(NUM)))))

/**
  * @brief  Get mailbox specified LINKID register value.
  * @param  HANDLE MAILBOX handle
  * @param  NUM specifies the LINKID register.
  *          This parameter can be 0 ~ ((4 - 1) / 4)
  * @retval The value of the appointed LINKID register
  */
#define MAILBOX_LINKID_REG(HANDLE, NUM)     (REG32((uint32_t)((uint32_t)(HANDLE) + MAILBOX_RF_LINKID0_OFFSET + (0x04*(NUM)))))

/**
  * @brief  Kernel cpu initial
  *
  * @note   Only system reset can clear the FROZE register after setting 1.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  host_num the number of actived host cpu, range from 1 to MAILBOX_ACTIVE_HOST_NUM
  * @param  id_val the value of ID_VAL register
  * @param  id_mask the value of ID_MASK register
  */
void mailbox_kernel_init(MAILBOX_TypeDef* mailbox, uint8_t host_id, uint32_t id_val, uint32_t id_mask);

/**
  * @brief  Host link to specified mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SUCCESS successfully linked 
  * @retval ERROR faild to link
  */
ErrStatus mailbox_host_link_to_mbx(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Host writes data to input mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  * @param  addr point to the input mailbox start address
  * @param  buf point to the buffer address
  * @param  len the length of word data
  */
void mailbox_host_write_data_to_mailbox_in(MAILBOX_TypeDef* mailbox, uint8_t mbx_num, uint32_t *addr, uint32_t *buf, uint32_t len);

/**
  * @brief  Kernel writes data to output mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  * @param  addr point to the output mailbox start address
  * @param  buf point to the buffer address
  * @param  len the length of word data
  */
void mailbox_kernel_write_data_to_mailbox_out(MAILBOX_TypeDef* mailbox, uint8_t mbx_num, uint32_t *addr, uint32_t *buf, uint32_t len);

/**
  * @brief  Host read data from output mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  * @param  addr point to the output mailbox start address
  * @param  buf point to the buffer address
  * @param  len the length of word data
  */
void mailbox_host_read_data_from_mailbox_out(MAILBOX_TypeDef* mailbox, uint8_t mbx_num, uint32_t *addr, uint32_t *buf, uint32_t len);

/**
  * @brief  Kernel read data from input mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  * @param  addr point to the input mailbox start address
  * @param  buf point to the buffer address
  * @param  len the length of word data
  */
void mailbox_kernel_read_data_from_mailbox_in(MAILBOX_TypeDef* mailbox, uint8_t mbx_num, uint32_t *addr, uint32_t *buf, uint32_t len);

/**
  * @brief  Enable or disable which host is blocked from accessing specified mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  host_id host id
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  * @param  NewState lock or unlock the mailbox for host.
  *           @arg ENABLE: The host is blocked from accessing specified mailbox.
  *           @arg DISABLE: The host can link to the specified mailbox.
  */
void mailbox_lock_out_ctrl(MAILBOX_TypeDef* mailbox, uint8_t host_id, uint8_t mbx_num, FunctionalState NewState);

/**
  * @brief  Return the status about which host is blocked from accessing specified mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  host_id host id
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SET the host has right to access the specified mailbox
  * @retval RESET the host has not right to access the specified mailbox
  */
FlagStatus mailbox_get_unlock_status(MAILBOX_TypeDef* mailbox, uint8_t host_id, uint8_t mbx_num);

/**
  * @brief  To unlink the specified mailbox.
  *
  * @note   Only master host can unlink the mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_mast_host_unlink_mbx(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  To link the specified mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_mbx_link(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Checks whether the specified mailbox is avaliable to link.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SET The specified mailbox can link to
  * @retval RESET The specified mailbox can not link to
  */
FlagStatus mailbox_get_mbx_unlink_alb_status(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Checks whether the specified mailbox has linked.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SET The specified mailbox has linked
  * @retval RESET The specified mailbox has not linked
  */
FlagStatus mailbox_get_mbx_link_status(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Return the number of mailbox that is avaliable to link for host
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return mailbox number that is avaliable to link
  */
int8_t mailbox_get_alb_to_link_mbx_num(MAILBOX_TypeDef* mailbox);

/**
  * @brief  Return the number of mailbox that is linked to mailbox for kernel 
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return mailbox number that is avaliable to link
  */
int8_t mailbox_get_linked_mbx_num(MAILBOX_TypeDef* mailbox);

/**
  * @brief  Host to unlink the specified mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_host_unlink_mbx(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Clear output mailbox full status
  *
  * @note   Only master host can clear it.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_master_host_clear_mbx_out_full(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Set mbx_in_full bit in CSR register to 1.
  *
  * @note   After finish to write to mailbox in, means setting full status, or finish to read means clearing full status.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_set_mbx_in_full(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Set mbx_out_full bit in CSR register to 1.
  *
  * @note   After finish to write to mailbox out, means setting full status, or finish to read means clearing full status.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_set_mbx_out_full(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Checks whether the specified input mailbox is full.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SET The specified input mailbox is full
  * @retval RESET The specified input mailbox is not full
  */
FlagStatus mailbox_get_mbx_in_full_status(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Checks whether the specified output mailbox is full.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SET The specified output mailbox is full
  * @retval RESET The specified output mailbox is not full
  */
FlagStatus mailbox_get_mbx_out_full_status(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Read master ID.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return master ID, range from 1~Max master number
  */
uint8_t mailbox_get_master_id(MAILBOX_TypeDef* mailbox);

/**
  * @brief  Return the number of actived host.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return the number of actived host
  */
uint8_t mailbox_get_actived_host_num(MAILBOX_TypeDef* mailbox);

/**
  * @brief  Read host ID.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return Host ID, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM-1)
  */
uint8_t mailbox_get_host_id(MAILBOX_TypeDef* mailbox);

/**
  * @brief  Read the host id that links to the specified mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @return Host ID, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM-1)
  */
uint8_t mailbox_get_mbx_linked_id(MAILBOX_TypeDef* mailbox, uint8_t mbx_num);

/**
  * @brief  Enables or disables the specified MAILBOX interrupts.
  *
  * @note   Only can enable the interrupt after linking to mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  it_source specifies the MAILBOX interrupt source to be enabled or disabled.
  *          This parameter can be any combination of the following values:
  *            @arg MAILBOX_RF_INTEN_MBXx_IFRE: The input mailbox x is currently not full interrupt, for kernel is full.
  *            @arg MAILBOX_RF_INTEN_MBXx_DONE: The output mailbox x contains a result interrupt, for kernel is free.
  *            @arg MAILBOX_RF_INTEN_MBX_LINKABLE: At least one more mailbox can be linked interrupt.
  * @param  NewState new state of the specified MAILBOX interrupt.
  *            @arg ENABLE: Enable the specified interrupt.
  *            @arg DISABLE: Disable the specified interrupt.
  */
void mailbox_it_config(MAILBOX_TypeDef* mailbox, uint32_t it_source, FunctionalState NewState);

/**
  * @brief  Checks whether the specified MAILBOX interrupt has occurred or not.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  it_source specifies the MAILBOX interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg MAILBOX_RF_INTST_MBXx_IFRE: Mailbox x is currently not full, for kernel cpu, the status is mailbox in full.
  *            @arg MAILBOX_RF_INTST_MBXx_DONE: The output mailbox x contains a result, for kernel cpu, the status is mailbox out free.
  *            @arg MAILBOX_RF_INTST_MBX_LINKABLE: At least one more mailbox can be linked.
  *
  * @retval SET The specified interrupt has occurred
  * @retval RESET The specified interrupt has not occurred
  */
FlagStatus mailbox_get_it_status(MAILBOX_TypeDef* mailbox, uint32_t it_source);

/**
  * @brief  Clear the specified MAILBOX interrupt status.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  it_source specifies the MAILBOX interrupt source to clear.
  *          This parameter can be combine of the following values:
  *            @arg MAILBOX_RF_INTST_MBXx_IFRE: Mailbox x is currently not full.
  *            @arg MAILBOX_RF_INTST_MBXx_DONE: The output mailbox x contains a result.
  *            @arg MAILBOX_RF_INTST_MBX_LINKABLE: At least onr more mailbox can be linked.
  *
  * @retval SET The specified interrupt has occurred
  * @retval RESET The specified interrupt has not occurred
  */
void mailbox_clear_it_status(MAILBOX_TypeDef* mailbox, uint32_t it_source);

/**
  * @brief  Get MAILBOX RTL version
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return The RTL version of the MAILBOX
  */
uint32_t mailbox_get_ip_version(MAILBOX_TypeDef* mailbox);

/**
  * @brief  Get MAILBOX git version
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return The git version of the MAILBOX
  */
uint32_t mailbox_get_git_version(MAILBOX_TypeDef* mailbox);

#ifdef __cplusplus
}
#endif

#endif
 