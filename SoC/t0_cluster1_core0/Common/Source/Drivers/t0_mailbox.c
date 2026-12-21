/* Includes ------------------------------------------------------------------*/
#include "t0_mailbox.h"

/**
  * @brief  Host link to specified mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SUCCESS successfully linked 
  * @retval ERROR faild to link
  */
ErrStatus mailbox_host_link_to_mbx(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    
    /* Set to link */
    mailbox_mbx_link(mailbox, mbx_num);
    /* Ensure whether has linked */
    if (RESET == mailbox_get_mbx_link_status(mailbox, mbx_num)) {
        return ERROR;
    } 
    
}

/**
  * @brief  Host writes data to input mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  * @param  addr point to the input mailbox start address
  * @param  buf point to the buffer address
  * @param  len the length of word data
  */
void mailbox_host_write_data_to_mailbox_in(MAILBOX_TypeDef* mailbox, uint8_t mbx_num, uint32_t *addr, uint32_t *buf, uint32_t len)
{
    /* Write data to input mailbox*/
    for (uint32_t i = 0; i < len; i++) {
        addr[i] = buf[i];    
    }
    /* Write 1 to set status */
    mailbox_set_mbx_in_full(mailbox, mbx_num);
}

/**
  * @brief  Kernel writes data to output mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  * @param  addr point to the output mailbox start address
  * @param  buf point to the buffer address
  * @param  len the length of word data
  */
void mailbox_kernel_write_data_to_mailbox_out(MAILBOX_TypeDef* mailbox, uint8_t mbx_num, uint32_t *addr, uint32_t *buf, uint32_t len)
{
    /* Write data to input mailbox*/
    for (uint32_t i = 0; i < len; i++) {
        addr[i] = buf[i];    
    }
    /* Write 1 to set status */
    mailbox_set_mbx_out_full(mailbox, mbx_num);
}

/**
  * @brief  Host read data from output mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  * @param  addr point to the output mailbox start address
  * @param  buf point to the buffer address
  * @param  len the length of word data
  */
void mailbox_host_read_data_from_mailbox_out(MAILBOX_TypeDef* mailbox, uint8_t mbx_num, uint32_t *addr, uint32_t *buf, uint32_t len)
{
    /* Write data to input mailbox*/
    for (uint32_t i = 0; i < len; i++) {
        buf[i] = addr[i];    
    }
    /* Write 1 to clear */
    mailbox_set_mbx_out_full(mailbox, mbx_num);
}

/**
  * @brief  Kernel read data from input mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  * @param  addr point to the input mailbox start address
  * @param  buf point to the buffer address
  * @param  len the length of word data
  */
void mailbox_kernel_read_data_from_mailbox_in(MAILBOX_TypeDef* mailbox, uint8_t mbx_num, uint32_t *addr, uint32_t *buf, uint32_t len)
{
    /* Write data to input mailbox*/
    for (uint32_t i = 0; i < len; i++) {
        buf[i] = addr[i];    
    }
    /* Write 1 to clear statue */
    mailbox_set_mbx_in_full(mailbox, mbx_num);
}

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
FlagStatus mailbox_get_unlock_status(MAILBOX_TypeDef* mailbox, uint8_t host_id, uint8_t mbx_num)
{
    uint32_t temp = 0;
    temp = MAILBOX_LOCKOUT_REG(mailbox, mbx_num);
    if (temp & (BIT(0) << host_id)) {
        return RESET;    
    } else {
        return SET; 
    }
}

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
void mailbox_lock_out_ctrl(MAILBOX_TypeDef* mailbox, uint8_t host_id, uint8_t mbx_num, FunctionalState NewState)
{
    uint32_t temp = 0;
    temp = MAILBOX_LOCKOUT_REG(mailbox, mbx_num);
    if (NewState != DISABLE) {
        temp |= (BIT(0) << host_id);    
    } else {
        temp &= ~(BIT(0) << host_id);
    }
    switch (mbx_num) {
        case 0:
            mailbox->LOCKOUT0 = temp;
            break;
        case 1:
            mailbox->LOCKOUT1 = temp;
            break;
        case 2:
            mailbox->LOCKOUT2 = temp;
            break;
        case 3:
            mailbox->LOCKOUT3 = temp;
            break;
        default :
            break;
    }
}

/**
  * @brief  To link the specified mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_mbx_link(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    mailbox->CSR |= (MAILBOX_RF_CSR_MBX0_LINK << (4 * mbx_num));
}

/**
  * @brief  Checks whether the specified mailbox has linked.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SET The specified mailbox has linked
  * @retval RESET The specified mailbox has not linked
  */
FlagStatus mailbox_get_mbx_link_status(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    FlagStatus bitstatus = RESET;

    if ((mailbox->CSR & (MAILBOX_RF_CSR_MBX0_LINK << (4 * mbx_num))) != 0) {
        /* mailbox is linked */
        bitstatus = SET;
    } else {
        /* mailbox is unlinked */
        bitstatus = RESET;
    }

    /* Return the mailbox link status */
    return bitstatus;
}

/**
  * @brief  Return the number of mailbox that is linked to mailbox for kernel 
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return mailbox number that is avaliable to link
  */
int8_t mailbox_get_linked_mbx_num(MAILBOX_TypeDef* mailbox)
{
    for (int i = 0; i < MAILBOX_AVALIABLE_MAX_NUM; i++) {
        if (mailbox_get_mbx_link_status(mailbox, i) == SET) {
            return i;
        }
    }
    return -1;
}

/**
  * @brief  Host to unlink the specified mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_host_unlink_mbx(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    mailbox->CSR |= (MAILBOX_RF_CSR_MBX0_UNLINK << (4 * mbx_num));
}

/**
  * @brief  Checks whether the specified mailbox is avaliable to link.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SET The specified mailbox can link to
  * @retval RESET The specified mailbox can not link to
  */
FlagStatus mailbox_get_mbx_unlink_alb_status(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    FlagStatus bitstatus = RESET;

    if ((mailbox->CSR & (MAILBOX_RF_CSR_MBX0_UNLINK_AVAILABLE << (4 * mbx_num))) != 0) {
        /* mailbox is avaliable to link */
        bitstatus = SET;
    } else {
        /* mailbox is not avaliable to link */
        bitstatus = RESET;
    }

    /* Return the mailbox available to link status */
    return bitstatus;
}

/**
  * @brief  Return the number of mailbox that is avaliable to link for host
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return mailbox number that is avaliable to link
  */
int8_t mailbox_get_alb_to_link_mbx_num(MAILBOX_TypeDef* mailbox)
{
    for (int i = 0; i < MAILBOX_AVALIABLE_MAX_NUM; i++) {
        if (mailbox_get_mbx_unlink_alb_status(mailbox, i) == SET) {
            return i;
        }
    }

    return -1;
}

/**
  * @brief  To unlink the specified mailbox.
  *
  * @note   Only master host can unlink the mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_mast_host_unlink_mbx(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    mailbox->RESET |= (MAILBOX_RF_RESET_MBX0_UNLINK << (4 * mbx_num));
}

/**
  * @brief  Set mbx_in_full bit in CSR register to 1.
  *
  * @note   After finish to write to mailbox in, means setting full status, or finish to read means clearing full status.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_set_mbx_in_full(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    mailbox->CSR |= (MAILBOX_RF_CSR_MBX0_IN_FULL << (4 * mbx_num));
}

/**
  * @brief  Set mbx_out_full bit in CSR register to 1.
  *
  * @note   After finish to write to mailbox out, means setting full status, or finish to read means clearing full status.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_set_mbx_out_full(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    mailbox->CSR |= (MAILBOX_RF_CSR_MBX0_OUT_FULL << (4 * mbx_num));
}

/**
  * @brief  Checks whether the specified input mailbox is full.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SET The specified input mailbox is full
  * @retval RESET The specified input mailbox is not full
  */
FlagStatus mailbox_get_mbx_in_full_status(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    FlagStatus bitstatus = RESET;

    if ((mailbox->CSR & (MAILBOX_RF_CSR_MBX0_IN_FULL << (4 * mbx_num))) != 0) {
        /* input mailbox is full */
        bitstatus = SET;
    } else {
        /* input mailbox is not full */
        bitstatus = RESET;
    }

    /* Return the input mailbox full status */
    return bitstatus;
}

/**
  * @brief  Clear output mailbox full status
  *
  * @note   Only master host can clear it.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  */
void mailbox_master_host_clear_mbx_out_full(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    mailbox->RESET |= (MAILBOX_RF_RESET_MBX0_OUT_EMPTY << (4 * mbx_num));
}

/**
  * @brief  Checks whether the specified output mailbox is full.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @retval SET The specified output mailbox is full
  * @retval RESET The specified output mailbox is not full
  */
FlagStatus mailbox_get_mbx_out_full_status(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    FlagStatus bitstatus = RESET;

    if ((mailbox->CSR & (MAILBOX_RF_CSR_MBX0_OUT_FULL << (4 * mbx_num))) != 0) {
        /* output mailbox is full */
        bitstatus = SET;
    } else {
        /* output mailbox is not full */
        bitstatus = RESET;
    }

    /* Return the output mailbox full status */
    return bitstatus;
}

/**
  * @brief  Read the host id that links to the specified mailbox.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  * @param  mbx_num the number of mailbox, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM - 1)
  *
  * @return Host ID, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM-1)
  */
uint8_t mailbox_get_mbx_linked_id(MAILBOX_TypeDef* mailbox, uint8_t mbx_num)
{
    uint32_t temp = 0;
    uint32_t offset = 0;

    offset = (8 * (mbx_num % 4));    
    temp = MAILBOX_RF_LINKID0_MBX0_LINK_ID << offset;  
    temp &= MAILBOX_LINKID_REG(mailbox, mbx_num/4);
    /* Return the host ID */
    return (temp >> offset);
}

/**
  * @brief  Read host ID.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return Host ID, range from 0 to (MAILBOX_AVALIABLE_MAX_NUM-1)
  */
uint8_t mailbox_get_host_id(MAILBOX_TypeDef* mailbox)
{
    uint32_t temp = 0;
    
    temp = mailbox->OPT & MAILBOX_RF_OPT_MY_ID;
    /* Return the host ID */
    return (temp >> MAILBOX_RF_OPT_MY_ID_OFS);
}

/**
  * @brief  Return the number of actived host.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return the number of actived host
  */
uint8_t mailbox_get_actived_host_num(MAILBOX_TypeDef* mailbox)
{
    uint32_t temp = 0;
    
    temp = mailbox->OPT & MAILBOX_RF_OPT_ACTIVE_HOST_N;
    /* Return the number of actived host */
    return (temp >> MAILBOX_RF_OPT_ACTIVE_HOST_N_OFS);
}

/**
  * @brief  Read master ID.
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return master ID, range from 1~Max master number
  */
uint8_t mailbox_get_master_id(MAILBOX_TypeDef* mailbox)
{
    uint32_t temp = 0;
    
    temp = mailbox->OPT & MAILBOX_RF_OPT_MASTER_ID;
    /* Return the master ID */
    return (temp >> MAILBOX_RF_OPT_MASTER_ID_OFS);
}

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
void mailbox_it_config(MAILBOX_TypeDef* mailbox, uint32_t it_source, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        /* Enable the selected MAILBOX interrupt */
        mailbox->INTEN |= it_source;
    } else {
        /* Disable the selected MAILBOX interrupt */
        mailbox->INTEN &= ~it_source;
    }
}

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
FlagStatus mailbox_get_it_status(MAILBOX_TypeDef* mailbox, uint32_t it_source)
{
    FlagStatus bitstatus = RESET;

    if ((mailbox->INTST & it_source) != 0) {
        /* MAILBOX_IT is set */
        bitstatus = SET;
    } else {
        /* MAILBOX_IT is reset */
        bitstatus = RESET;
    }

    /* Return the MAILBOX_IT status */
    return bitstatus;
}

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
void mailbox_clear_it_status(MAILBOX_TypeDef* mailbox, uint32_t it_source)
{
    mailbox->INTST = it_source;
}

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
void mailbox_kernel_init(MAILBOX_TypeDef* mailbox, uint8_t host_num, uint32_t id_val, uint32_t id_mask)
{
    for (int i = 0; i < host_num; i++) {
        mailbox->RID_VAL[i] = id_val;
        mailbox->RID_MASK[i] = id_mask;
        mailbox->WID_VAL[i] = id_val;
        mailbox->WID_MASK[i] = id_mask;
    }
    mailbox->FROZE  = 1;  
}

/**
  * @brief  Get MAILBOX RTL version
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return The RTL version of the MAILBOX
  */
uint32_t mailbox_get_ip_version(MAILBOX_TypeDef* mailbox)
{
    return mailbox->IP_VER;
}

/**
  * @brief  Get MAILBOX git version
  *
  * @param  mailbox the struct of MAILBOX peripheral
  *
  * @return The git version of the MAILBOX
  */
uint32_t mailbox_get_git_version(MAILBOX_TypeDef* mailbox)
{
    return mailbox->GIT_VER;
}
