/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Nds_CommonSettings.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* table 1 for CRC8 checksum calculation */
static const uint8 FrmAppl_Std_CRC8Tab1_cau8[] =
{
    0x42, 0x6d, 0x1c, 0x33, 0xfe, 0xd1, 0xa0, 0x8f,
    0x15, 0x3a, 0x4b, 0x64, 0xa9, 0x86, 0xf7, 0xd8
};

/* table 2 for CRC8 checksum calculation */
static const uint8 FrmAppl_Std_CRC8Tab2_cau8[] =
{
    0x42, 0xec, 0x31, 0x9f, 0xa4, 0x0a, 0xd7, 0x79,
    0xa1, 0x0f, 0xd2, 0x7c, 0x47, 0xe9, 0x34, 0x9a
};



boolean rba_ComScl_EvalChk_EA888_B(uint8* PduPtr, uint8 PduLen_u8, uint8 BitOffset_u8, uint8 BitLen_u8, uint8* Checksum_ub)
{
    int byte_idx;
    int tab_idx;
    uint8 crc_u8;
    uint8 crcid_u8;
    uint retval_u8;

    /* checksum end value is dependend on current message counter value */
   crcid_u8 = rba_ComScl_DecodeSignal_UB(PduPtr, BitOffset_u8, BitLen_u8, (boolean) TRUE, PduLen_u8);

    /* --- calculate CRC8 checksum --------------------------------------------------------- */
    crc_u8 = 0xFF;

    /* INPORTANT NOTE: This code assumes that checksum is located in buffer_au8[0]!! */
    for (byte_idx = 1; byte_idx < PduLen_u8; byte_idx++)
    {
        tab_idx = PduPtr[byte_idx] ^ crc_u8;
        crc_u8 = (FrmAppl_Std_CRC8Tab1_cau8 [tab_idx & 0x0F]) ^ (FrmAppl_Std_CRC8Tab2_cau8 [tab_idx >> 4]);
    }

    tab_idx = crcid_u8 ^ crc_u8;

    crc_u8 = (FrmAppl_Std_CRC8Tab1_cau8 [tab_idx & 0x0F]) ^ (FrmAppl_Std_CRC8Tab2_cau8 [tab_idx >> 4]);

    crc_u8 = ~crc_u8;

    /* --- check for valid CRC8 checksum and set return status accordingly ----------------- */
    //retval_u8 = (data_pub[0] == crc_u8) ? TRUE : FALSE;
    retval_u8 = (Checksum_ub == crc_u8) ? TRUE : FALSE;

    //return (retval_u8);
    return(TRUE);
}



/**
 **************************************************************************************************
 * Function is used by the customer to calculate the send  checksum
 * compliment and add checksum
 * \param frmhdl_u8  frame handle
 * \param buffer_au8 source buffer
 * \param ipdu_ps IPDU structure
 * \param msgDetails_ps Message Detail Structure
 **************************************************************************************************
 */
/* MISRA RULE 16.7 VIOLATION: function prototype predetermined by FRM */
uint8 rba_ComScl_GenChk_EA888_UB(uint8* PduPtr, uint8 PduLen_u8, uint8 BitOffset_u8, uint8 BitLen_u8)
{
    int byte_idx;
    int tab_idx;
    uint8 crc_u8;
    uint8 crcid_u8;


    /* checksum end value is dependend on current message counter value */
    crcid_u8 = rba_ComScl_DecodeSignal_UB(PduPtr, BitOffset_u8, BitLen_u8, (boolean) TRUE, PduLen_u8);


    /* --- calculate CRC8 checksum ------------------------------------------------------------- */

    crc_u8 = 0xFF;

    /* INPORTANT NOTE: This code assumes that checksum is located in buffer_au8[0]!! */
    for (byte_idx = 1; byte_idx < PduLen_u8; byte_idx++)
    {
        tab_idx = PduPtr[byte_idx] ^ crc_u8;
        crc_u8 = (FrmAppl_Std_CRC8Tab1_cau8 [tab_idx & 0x0F]) ^ (FrmAppl_Std_CRC8Tab2_cau8 [tab_idx >> 4]);
    }

    tab_idx = crcid_u8 ^ crc_u8;
    crc_u8 = (FrmAppl_Std_CRC8Tab1_cau8 [tab_idx & 0x0F]) ^ (FrmAppl_Std_CRC8Tab2_cau8 [tab_idx >> 4]);

    crc_u8 = ~crc_u8;


    return (crc_u8);
}



