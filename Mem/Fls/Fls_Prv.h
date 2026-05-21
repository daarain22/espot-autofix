/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fls$
 * $Class_____:H$
 * $Name______:Fls_Prv$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef _FLS_PRV_H
#define _FLS_PRV_H

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FLS
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 ****************************************************************************************************
 * Includes
 ****************************************************************************************************
 */
#include "Fls.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#if (FLS_DEV_ERROR_DETECT != FALSE)
/* Error codes for API used for DET module */
#define FLS_E_PARAM_CONFIG          0x01        /* Error code for wrong parameter configuration */
#define FLS_E_PARAM_ADDRESS         0x02        /* Error code for address error */
#define FLS_E_PARAM_LENGTH          0x03        /* Error code for length error */
#define FLS_E_PARAM_DATA            0x04        /* Error code for data error */
#define FLS_E_UNINIT                0x05        /* Error code for an uninitialized module */
#define FLS_E_BUSY                  0x06        /* Error code for a busy module */
#define FLS_E_VERIFY_ERASE_FAILED   0x07        /* Error code for verify erase error*/
#define FLS_E_VERIFY_WRITE_FAILED   0x08        /* Error code for verify write error*/
#define FLS_E_TIMEOUT               0x09        /* Error code for a time out */
#define FLS_E_PARAM_POINTER         0x0A        /* API service called with NULL parameter */

/* API Service IDs used for DET module */
#define FLS_SID_INIT                0x00        /* Service ID for FLS Init function */
#define FLS_SID_ERASE               0x01        /* Service ID for FLS erase function */
#define FLS_SID_WRITE               0x02        /* Service ID for the FLS write function */
#define FLS_SID_CANCEL              0x03        /* Service ID for the FLS job cancel function */
#define FLS_SID_GETJOBRESULT        0x05        /* Service ID for the FLS get job result function */
#define FLS_SID_MAIN                0x06        /* Service ID for the FLS main function */
#define FLS_SID_READ                0x07        /* Service ID for the FLS read function */
#define FLS_SID_COMPARE             0x08        /* Service ID for the FLS compare function */
#define FLS_SID_SETMODE             0x09        /* Service ID for the FLS set mode function */
#define FLS_SID_GETVERSIONINFO      0x0A        /* Service ID for the FLS get version info function */
/* FLS_DEV_ERROR_DETECT == STD_ON */
#endif

/* Fls cancel defines */
#define FLS_RB_ST_CANCEL_NOT_REQUESTED	0x00	/* No cancel requested currently active */
#define FLS_RB_ST_CANCEL_REQUESTED		0x01	/* Cancel request is currently active */

/* Fls internal sector specific defines */
#define FLS_RB_GET_LOG_SEC_SIZE_INFO   0x01       /* Action to choose calculation of logical sector size */
#define FLS_RB_GET_LOG_SEC_NUM_INFO    0x10       /* Action to choose calculation of logical sector number */
#define FLS_RB_GET_LOG_SEC_INFO        0x11       /* Action to choose calculation of logical sector number & size */

/*
 ***************************************************************************************************
 * Type definition and enums
 ***************************************************************************************************
 */
/* Internal fls status enumerator */
typedef enum
{
    FLS_RB_NO_ORDER_E,                          /* No order currently placed */
    FLS_RB_READ_ORDER_E,                        /* Read order */
    FLS_RB_WRITE_ORDER_E,                       /* Write order */
    FLS_RB_ERASE_ORDER_E,                       /* Erase order */
    FLS_RB_COMPARE_ORDER_E,                     /* Compare order */
    FLS_RB_BLANK_CHECK_ORDER_E                  /* Blank check order */
}Fls_Rb_OrderType_ten;


/* Internal fls job data */
typedef struct
{
    Fls_AddressType adStart_uo;                /* Start address for current order */
    Fls_LengthType numBytes_uo;                /* Number of bytes for current order */
    Fls_LengthType numBytesMisAlign_uo;        /* Misaligned data bytes of the current order */
    union
    {
        uint8* Read_pu8;                        /* Read pointer to data buffer is needed for */
                                                /* writing data to read buffer */
        const uint8* Write_pcu8;                /* Write pointer (const) to data buffer */
    } Buffer_un;
    uint8  idxDevice_u8;                        /* Fls_ConfigType index */
    boolean stPolling_b;                        /* Indicate whether polling or programming mode is needed */
    Fls_LengthType numBytesDone_uo;             /* Number of bytes successfully programmed/read by the LLD */
    Fls_Rb_OrderType_ten OrderType_en;          /* Type of current order */
}Fls_Rb_Order_tst;

/*
 ***************************************************************************************************
 * Externals
 ***************************************************************************************************
 */
extern uint8 Fls_Rb_stCancel_u8;				    /* Status of cancel request  */
extern Fls_Rb_stSuspend_ten Fls_Rb_stSuspend_en;	/* Status of suspend request */
extern Fls_Rb_Order_tst Fls_Rb_Order_st[FLS_RB_QUEUE_SIZE]; /* FLS order structure */
extern uint8 Fls_Rb_Order_Idx_u8;				    /* Index of currently active order */
extern uint8 Fls_Rb_Order_Idx_Backup_u8;		    /* Backup of the order index */
extern uint32 Fls_NumBytesMaxRead_u32;              /* Maximum number of bytes to be read within one cycle */
                                                    /* of the Fls main */
extern uint32 Fls_NumBytesMaxWrite_u32;             /* Maximum number of bytes to be written within one cycle */
                                                    /* of the Fls main */
extern uint32 Fls_dMisalignProgBuffer_u32[(FLS_RB_PAGE_SIZE_MAX + 3) / 4];  /* Buffer to hold misaligned data */

#if (FLS_RB_ROBUST_PROG_STATUS_API != FALSE)
extern boolean Fls_Rb_WordLineError_b;
extern uint32 Fls_Rb_WordLineAddress_u32;
extern uint32 Fls_Rb_RobustProgBuffer_u32[RBA_FLS_WORDLINE_SIZE / 4];   /* Buffer to hold the previous programed data of a world-line */
extern uint32 Fls_Rb_ValidBytes_u32;
#endif

extern void Fls_Rb_Job_Status(Fls_Rb_stReturn_ten StatusRet_uo);
extern void Fls_Rb_Job_Cancel(void);
extern void Fls_Rb_Job_ActSuspEntry(void);
extern void Fls_Rb_Upd_Order_Idx(void);
extern void Fls_Rb_ResetInternalOrder(uint8 OrderIdx_u8);
extern uint8 Fls_Rb_GetDeviceIndex(Fls_AddressType StartAddress_uo, Fls_LengthType Length_uo);
extern Fls_Rb_LogSectInfoRet_tst Fls_Rb_GetLogSectorInfo(uint8 Fls_ModuleIdx_u8, Fls_AddressType StartAddress_uo, uint8 Fls_ActionType_uo);
extern Fls_Rb_stReturn_ten Fls_Rb_EraseSectors(void);
extern Fls_Rb_stReturn_ten Fls_Rb_WritePages(void);
extern Fls_Rb_stReturn_ten Fls_Rb_WriteMisalignedData(void);
extern Fls_Rb_stReturn_ten Fls_Rb_ReadData(Fls_LengthType NumBytes_uo);

#if(defined(RBA_FLSMPC_LPD_FLASH) || defined(RBA_FLSMPC_KMD_FLASH)|| defined(RBA_FLSSPC_70XX_FLASH))
extern uint16 Fls_Rb_RecalcSectorNumber(Fls_AddressType StartAddress_uo,uint16 numSector_u16);
#endif

#if (FLS_COMPARE_API != FALSE)
extern Fls_Rb_stReturn_ten Fls_Rb_CompareData(Fls_LengthType NumBytes_uo);
#endif

#if (FLS_RB_BLANK_CHECK_API != FALSE)
extern Fls_Rb_stReturn_ten Fls_Rb_CheckErasedValue(Fls_LengthType NumBytes_uo);
#endif

#if (FLS_DEV_ERROR_DETECT != FALSE)
extern Std_ReturnType Fls_Rb_DetCheckAdrRange(uint8 ApiId_u8, uint8 Fls_ModuleIdx_u8);
extern Std_ReturnType Fls_Rb_DetCheckLength(uint8 ApiId_u8, uint8 Fls_ModuleIdx_u8);
extern Std_ReturnType Fls_Rb_DetCheckBusy(uint8 ApiId_u8, uint8 Fls_ModuleIdx_u8);
extern Std_ReturnType Fls_Rb_DetCheckInit(uint8 ApiId_u8);
extern Std_ReturnType Fls_Rb_DetCheckAdrPtr(uint8 ApiId_u8, const uint8* TargetAddressPtr_cpu8);
extern Std_ReturnType Fls_Rb_DetCheckAdrAlignment(uint8 ApiId_u8, uint8 ModuleIdx_u8,
                                                  Fls_AddressType TargetAddress_uo);
extern Std_ReturnType Fls_Rb_DetCheckSector(uint8 ApiId_u8, uint8 Fls_ModuleIdx_u8,
                                            Fls_AddressType StartAddress_uo,
                                            Fls_LengthType Length_uo);
/* FLS_DEV_ERROR_DETECT */
#endif

/* _FLS_PRV_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
