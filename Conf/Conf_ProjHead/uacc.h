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
 

#ifndef _UACC_H
#define _UACC_H
/**
 ***************************************************************************************************
 * \moduledescription
 *                   Module Header File for Access Utility .
 *
 * \scope  API
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 *    Includes
 ***************************************************************************************************
 */
 
typedef struct
{
    uint32   Config_u32;                 /* Configuration information for access utility   */
    uint32   copyConfig_u32;             /* copy of config information for access utility  */
    uint8   *SrcBuf_pu8;                 /* Pointer to source buffer (bytes to be written) */
    uint8   *TgtBuf_pu8;                 /* Pointer to target buffer (read bytes)          */
    uint16   numSrcBytes_u16;            /* Number of bytes in source buffer               */
    uint16   numTgtBytes_u16;            /* Number of bytes in target buffer               */
    uint16   maxBufSize_u16;             /* Maximum size of target buffer                  */
    /* following variables are used by the utilities */
    uint16   numBytes_u16;               /* Total number of bytes                          */
    uint16   numBytesRemain_u16;         /* Number of remaining bytes                      */
    uint16   LenOffset_u16;              /* Address offset (used if a single area doesn't  */
                                         /* fit into buffer)                               */
    uint8    ctIndex_u8;                 /* Index of current element of table              */
    uint8    ctIndexMM_u8;               /* Current index for table of id. options -
                                            Multiple memory table */
    bool     stWrPerm_b;                 /* Permission to overwrite target buffer          */
    uint8    EepOrder_u8;                /* Order struct for EEPROM driver                 */
    uint8    ctBlock;                    /* current (logical) block number                 */
    uint8    stMode_u8;                  /* Mode for next call of access utility           */
    uint8    ctMsgPos_u8;                /* Current position in generated scaling table    */
}
UAcc_StaticPara_t;

extern UAcc_StaticPara_t UAcc_StaticPara_s;

#endif
