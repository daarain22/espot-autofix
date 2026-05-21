/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_EcuSecu$
* $Class_____:C$
* $Name______:rba_Ecusecu_Conf$
* $Variant___:AR40.3.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "Std_Types.h"
#include "rba_MemLay.h"
#include "rba_EcuSecu.h"
#include "rba_EcuSecu_CryObj_Cfg.h"
#include "rba_EcuSecu_Cfg.h"
#include "Mcu_Cfg_Machine.h"
#include "Mcu.h"


/*
 * Project-configurable EcuSecu Configuration Version Check
 *  - TRUE : a configuration version check should be performed at ECU startup
 *  - FALSE: no configuration version check is performed
 * Default value: FALSE to avoid any side effect with MX18 mini-project TestCds
 * Recommended value: TRUE for all production Software on devices with HSM, FALSE on devices without HSM
 * Side effect: when set to TRUE, a PKCS11 Initialize call is performed at ECU startup, EcuSecuSrv State becomes ACTIVE
 */
#if ((MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL) || (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL))
#define RBA_ECUSECU_CONFIG_VERSION_CHECK_ACTIVE FALSE
#else
#define RBA_ECUSECU_CONFIG_VERSION_CHECK_ACTIVE TRUE
#endif

/* Maximum time during which the Host shall wait for the HSM to have determined the ECU Mode
 * For EcuSecu Versions >= 1.11 the HSM startup time is garanteed to be < 15ms for all devices */
#define RBA_ECUSECU_MAX_SYNC_TIME_MS    20

// Array with the ASW parameters used by HSM for event logging.
/* MISRA RULE 8.8 VIOLATION: variable is not to be exported, only defined for debugger use purposes */
uint8 rba_EcuSecu_Conf_ASWParam_au8[RBA_ECUSECU_ASWPARAM_SIZE];

// HSM up-time counter is defined as a global variable for first-level debug purposes
/* MISRA RULE 8.8 VIOLATION: variable is not to be exported, only defined for debugger use purposes */
uint32 rba_EcuSecu_tiHsmUp_u32;

// EcuMode status structure is defined as a global variable for advanced debugging
/* MISRA RULE 8.8 VIOLATION: variable is not to be exported, only defined for debugger use purposes */
rba_EcuSecu_EcuMode_StM_tst rba_EcuSecu_EcuMode_st;

// EcuMode configuration check status is defined as a global variable for debugging purposes
/* MISRA RULE 8.8 VIOLATION: variable is not to be exported, only defined for debugger use purposes */
rba_EcuSecu_EcuMode_ChkCfg_Status_ten rba_EcuSecu_stChkCfg_en;

// Return types of subfunctions
typedef enum
{
    pending_e,
    done_e,
    error_e
} rba_EcuSecu_ret_ten;

// States for calling different sub functions
typedef enum
{
    GetEcuMode_e,
    GetVIN_e,
    GetOEMSERNUM_e,
    GetMILEAGE_e,
    GetDATE_e,
    GetSWTTNUM_e,
    GetSWVERNUM_e,
    GetKeyVersion_e,
    Getdone_e,
#if RBA_ECUSECU_CONFIG_VERSION_CHECK_ACTIVE
    ChkCfgVer_Init_e,
    ChkCfgVer_Run_e,
#endif
    Idle
} rba_EcuSecu_state_ten;

/* Init synchronization states, used for debug purposes */
/* MISRA RULE 5.3 VIOLATION: typedef defined for debugger use purposes */
typedef enum
{
    RBA_ECUSECU_INITSYNC_NOTSTARTED_E,
    RBA_ECUSECU_INITSYNC_DONE_NOWAIT_E,
    RBA_ECUSECU_INITSYNC_DONE_WAIT_E,
    RBA_ECUSECU_INITSYNC_FAILED_E
} rba_EcuSecu_stInitSync_ten;

// EcuSecu initialization synchronisation state, useful for debug purposes
/* MISRA RULE 8.8 VIOLATION: variable is not to be exported, only defined for debugger use purposes */
rba_EcuSecu_stInitSync_ten rba_EcuSecu_stInitSync_en = RBA_ECUSECU_INITSYNC_NOTSTARTED_E;

static rba_EcuSecu_ret_ten __GetVin(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8);
static rba_EcuSecu_ret_ten __GetBuilderIDNum(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8);
static rba_EcuSecu_ret_ten __GetMileage(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8);
static rba_EcuSecu_ret_ten __GetDate(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8);
static rba_EcuSecu_ret_ten __GetSWTTNum(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8);
static rba_EcuSecu_ret_ten __GetSWVerNum(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8);
static rba_EcuSecu_ret_ten __GetSilentAlEventLogKeyVer(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8);


/*!
***************************************************************************************************
* \brief : EcuSecu Init process
*          This process performs a Host-to-HSM synchronization, by waiting for the HSM to have
*          determined the ECU Mode. This is required for ASW functions calling GetEcuMode() very
*          early at ECU startup time. It ensures that these functions get the correct ECU mode always
*          and not a default value in case the Host Core boots faster than the HSM.
*
*          Recommendation: this process shall be scheduled before the first ASW process calling
*          GetEcuMode. In most cases this is the rba_Dme_Core0_Init() process of the DME driver,
*          but this shall be adapted according to the project's needs.
*
*          Note: this process is only required on Systems where the HSM is present and enabled.
*
***************************************************************************************************
*/
void rba_EcuSecu_Init_Proc(void)
{
    rba_MemLay_InfoTable_tst *Ptr;

    /* Function pointer ad_EcuSecu_GetExtInfo_pfn */
    uint32 result_u32 = rba_MemLay_GetInfTabEntry (RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, RBA_MEMLAY_ECUSECU_GETEXTINFO, &Ptr);

    if (E_OK == result_u32)
    {
        rba_EcuSecu_EcuMode_ExtInfo_tst rba_ExtInfo_st;
        /* MISRA RULE 11.1 VIOLATION: conversion to function pointer is safe in this context */
        rba_EcuSecu_EcuMode_GetExtInfotfct *ad_EcuSecu_GetExtInfo_pfn = (rba_EcuSecu_EcuMode_GetExtInfotfct*)rba_MemLay_GetAddresPtrFromInfotableEntry(Ptr);
        volatile uint32 tiStart_u32, tiEnd_u32, tiDuration_u32;

        /* prepare a GETECUMODE extended command */
        rba_ExtInfo_st.command_u8 = RBA_ECUSECU_ECUMODE_C_GETECUMODE;

        tiStart_u32 = Mcu_Rb_GetSysTicks();

        /* wait for the HSM to have determined the ECU mode, but only for a maximum (short) pre-defined time */
        do
        {
            /* call the ExtInfo API: result may not be immediatly available */
            ad_EcuSecu_GetExtInfo_pfn (&rba_ExtInfo_st);

            /* if required a project-specific Watchdog servicing call may be added here to avoid a Reset */

            /* measure the elapsed time waiting */
            tiEnd_u32       = Mcu_Rb_GetSysTicks();
            tiDuration_u32  = MCU_RB_TICKS_TO_MS(tiEnd_u32 - tiStart_u32);
        }
        while ((rba_ExtInfo_st.status_u8 == RBA_ECUSECU_ECUMODE_ST_PENDING) &&
               (tiDuration_u32 < RBA_ECUSECU_MAX_SYNC_TIME_MS));

        /* memorize the result of the synchronisation in a global variable for debug purposes */
        if (rba_ExtInfo_st.status_u8 == RBA_ECUSECU_ECUMODE_ST_OK)
        {
            /* synchronization was successfully performed */
            rba_EcuSecu_stInitSync_en = ((tiDuration_u32 == 0) ?
                                         RBA_ECUSECU_INITSYNC_DONE_NOWAIT_E : RBA_ECUSECU_INITSYNC_DONE_WAIT_E);
        }
        else
        {
            /* synchronization failed */
            rba_EcuSecu_stInitSync_en = RBA_ECUSECU_INITSYNC_FAILED_E;

            /*
             * There is a risk that further ASW functions will get the wrong ECU mode (Serial as default) when calling
             * the rba_EcuSecu_GetEcuMode() API.
             * Here a project-specific reaction may be added (DTC set, INCA variable...)
             */
        }
    }
}


/*!
***************************************************************************************************
* \brief : EcuSecu proc running in 100ms.
*
***************************************************************************************************
*/
void rba_EcuSecu_100ms_Proc(void)
{
    static rba_EcuSecu_state_ten rba_EcuSecu_States_en = GetEcuMode_e;
    //Start from index 1. Index 0 will hold the total size of the array
    static uint8 Idx_u8 = 1;
    // EcuMode variables
    static uint32 *adrHsmUpTimeCnt_pu32 = NULL_PTR;
    static rba_EcuSecu_EcuMode_GetEcuMode_tfct *adrEcuSecu_GetEcuMode_pfn = NULL_PTR;
    static uint8 cntr1OOms_u8;

    switch(rba_EcuSecu_States_en)
    {
        case GetEcuMode_e:
        {
            rba_MemLay_InfoTable_tst *Ptr;

            /* Get the pointer to the HSM up-time counter */
            uint32 result_u32 = rba_MemLay_GetInfTabEntry (RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, RBA_MEMLAY_COSECU_HSMUPTIMECT, &Ptr);
            if (E_OK == result_u32)
            {
                adrHsmUpTimeCnt_pu32 =  rba_MemLay_GetAddresPtrFromInfotableEntry(Ptr);
            }

            /* Get the pointer to the GetEcuMode function */
            result_u32 = rba_MemLay_GetInfTabEntry (RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, RBA_MEMLAY_ECUSECU_GETECUMODE, &Ptr);
            if (E_OK == result_u32)
            {
                /* MISRA RULE 11.1 VIOLATION: conversion to function pointer is safe in this context */
                adrEcuSecu_GetEcuMode_pfn =  (rba_EcuSecu_EcuMode_GetEcuMode_tfct*)rba_MemLay_GetAddresPtrFromInfotableEntry(Ptr);
            }

            rba_EcuSecu_States_en++;
        }
        break;

        case GetVIN_e:
        {
            if(__GetVin(&rba_EcuSecu_Conf_ASWParam_au8[Idx_u8],&Idx_u8) != pending_e)
            {
                rba_EcuSecu_States_en++;
            }
        }
        break;

        case GetOEMSERNUM_e:
        {
            if(__GetBuilderIDNum(&rba_EcuSecu_Conf_ASWParam_au8[Idx_u8],&Idx_u8) != pending_e)
            {
                rba_EcuSecu_States_en++;
            }
        }
        break;

        case GetMILEAGE_e:
        {
            if(__GetMileage(&rba_EcuSecu_Conf_ASWParam_au8[Idx_u8],&Idx_u8) != pending_e)
            {
                rba_EcuSecu_States_en++;
            }
        }
        break;

        case GetDATE_e:
        {
            if(__GetDate(&rba_EcuSecu_Conf_ASWParam_au8[Idx_u8],&Idx_u8) != pending_e)
            {
                rba_EcuSecu_States_en++;
            }
        }
        break;

        case GetSWTTNUM_e:
        {
            if(__GetSWTTNum(&rba_EcuSecu_Conf_ASWParam_au8[Idx_u8],&Idx_u8) != pending_e)
            {
                rba_EcuSecu_States_en++;
            }
        }
        break;

        case GetSWVERNUM_e:
        {
            if(__GetSWVerNum(&rba_EcuSecu_Conf_ASWParam_au8[Idx_u8],&Idx_u8) != pending_e)
            {
                rba_EcuSecu_States_en++;
            }
        }
        break;

        case GetKeyVersion_e:
        {
            if(__GetSilentAlEventLogKeyVer(&rba_EcuSecu_Conf_ASWParam_au8[Idx_u8],&Idx_u8) != pending_e)
            {
                rba_EcuSecu_States_en++;
            }
        }
        break;

        case Getdone_e:
        {
            rba_MemLay_InfoTable_tst *xPtr_pst;
            void * retGetInfo_pv = NULL_PTR;
            uint8**ad_EcuSecuSrv_ASWParam_ppu8 =  NULL_PTR;

            /* Get the EcuSecuSrv  API for sending the function pointer of the ASW function for getting the "Mileage", "Vehicle Speed" etc*/
            uint32 result_u32 = rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, RBA_ECUSECU_CONTIDENT_ASWPARAMPTR, &xPtr_pst);

            //Update the 0 index with the total data size
            rba_EcuSecu_Conf_ASWParam_au8[RBA_ECUSECU_ARRSIZE] = Idx_u8;

            if (E_OK == result_u32)
            {
                retGetInfo_pv =  rba_MemLay_GetAddresPtrFromInfotableEntry(xPtr_pst);
            }

            if(retGetInfo_pv != NULL_PTR)
            {
                // Set address of rba_EcuSecu_Conf_ASWParam_au8 to EcuSecu
                ad_EcuSecuSrv_ASWParam_ppu8 = (uint8**)retGetInfo_pv;

                *ad_EcuSecuSrv_ASWParam_ppu8 = (uint8*)&rba_EcuSecu_Conf_ASWParam_au8[0];
            }

            rba_EcuSecu_States_en++;
        }
        break;

#if RBA_ECUSECU_CONFIG_VERSION_CHECK_ACTIVE
        case ChkCfgVer_Init_e:
        {
            rba_MemLay_InfoTable_tst *Ptr;

            /* Function pointer ad_PKCS11_Initialize_pfn */
            uint32 result_u32 = rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, RBA_MEMLAY_PKCS11_INIT, &Ptr);
            if (E_OK == result_u32)
            {
                rba_EcuSecu_PKCS11Initialize_tfct *ad_PKCS11_Initialize_pfn;
                void * retGetInfo_pv;

                retGetInfo_pv =  rba_MemLay_GetAddresPtrFromInfotableEntry(Ptr);
                /* MISRA RULE 11.1 VIOLATION: conversion to function pointer is safe in this context */
                ad_PKCS11_Initialize_pfn = (rba_EcuSecu_PKCS11Initialize_tfct*)retGetInfo_pv;

                /* Initialize public key crypto system */
                result_u32 = ad_PKCS11_Initialize_pfn(NULL_PTR);

                if (result_u32 == RBA_ECUSECU_CKR_OK)
                {
                    /* operation terminated, go to the next step */
                    rba_EcuSecu_States_en++;
                }
                else
                {
                    /* operation did not succeed, perform retries */
                }
            }
        }
        break;

        case ChkCfgVer_Run_e:
        {
            rba_MemLay_InfoTable_tst *Ptr;

            /* Function pointer ad_EcuSecu_GetExtInfo_pfn */
            uint32 result_u32 = rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, RBA_MEMLAY_ECUSECU_GETEXTINFO, &Ptr);
            if (E_OK == result_u32)
            {
                /* use stack variables only to save resources, as config check is performed only once at statup */
                rba_EcuSecu_EcuMode_GetExtInfotfct *ad_EcuSecu_GetExtInfo_pfn;

                /* setup the configuration data: includes the expected CRC32, i.e. the Host-computed HSM config CRC32 */
                rba_EcuSecu_EcuMode_ChkCfg_Data_tst rba_ChkCfg_Data_st = { RBA_ECUSECU_CFG_HSM_CRC32, RBA_ECUSECU_ECUMODE_CHKCFG_ST_UNDEF_E };

                /* setup the extended info check configuration command */
                /* MISRA RULE 1.1 VIOLATION: langage extension is supported by the compiler */
                rba_EcuSecu_EcuMode_ExtInfo_tst     rba_ExtInfo_st = { RBA_ECUSECU_ECUMODE_C_CHKCFGVER,
                                                                       { .param_pv = &rba_ChkCfg_Data_st },
                                                                       sizeof(rba_ChkCfg_Data_st),
                                                                       0,
                                                                       sizeof(rba_EcuSecu_EcuMode_ExtInfo_tst)};

                /* get the getExtInfo EcuSecu function's address */
                /* MISRA RULE 11.1 VIOLATION: conversion to function pointer is safe in this context */
                ad_EcuSecu_GetExtInfo_pfn = (rba_EcuSecu_EcuMode_GetExtInfotfct*)rba_MemLay_GetAddresPtrFromInfotableEntry(Ptr);

                /* call the ExtInfo API to send a CHKCFGVER extended command */
                ad_EcuSecu_GetExtInfo_pfn (&rba_ExtInfo_st);

                if (rba_ExtInfo_st.status_u8 == RBA_ECUSECU_ECUMODE_ST_OK)
                {
                    /* store the configuration check status for debug purposes */
                    rba_EcuSecu_stChkCfg_en = rba_ChkCfg_Data_st.status_en;

                    if (rba_EcuSecu_stChkCfg_en == RBA_ECUSECU_ECUMODE_CHKCFG_ST_NOK_E)
                    {
                        /*
                         * Here an appropriate, project-specific configuration mismatch reaction can be defined
                         * (by default the only reaction is to set the global variable rba_EcuSecu_stChkCfg_en)
                         * Example: set a diagnostic trouble code, set an INCA variable, call some callback functions...
                         */
                    }

                    /* config check is terminated, move state machine forward one step */
                    rba_EcuSecu_States_en++;
                }
                else
                {
                    /* perform retries: operation may not be finished yet, or an error occured */
                }
            }
        }
        break;
#endif  // RBA_ECUSECU_CONFIG_VERSION_CHECK_ACTIVE

        default:
        break;
    } //switch(rba_EcuSecu_States_en)

    /* for the end-user, the HSM up-time counter is a very useful information
     * to quickly check if the HSM is running or not */
    if (adrHsmUpTimeCnt_pu32 != NULL_PTR)
    {
        /* refresh the HSM up-time counter */
        rba_EcuSecu_tiHsmUp_u32 = *adrHsmUpTimeCnt_pu32;
    }

    /* once every second (to minimize runtime), also get the complete EcuSecu Status information
     * this is useful for debug purposes, to check the detailed EcuSecuSrv/HSM Status in the UDE */
    if (adrEcuSecu_GetEcuMode_pfn != NULL_PTR)
    {
        cntr1OOms_u8++;

        if (cntr1OOms_u8 == 10)
        {
            /* retrieve the detailed EcuSecu status information */
            (void)adrEcuSecu_GetEcuMode_pfn (&rba_EcuSecu_EcuMode_st);
            cntr1OOms_u8 = 0;
        }
    }
}

/*!
***************************************************************************************************
* \brief : Sub-Function to get the VIN.
*
***************************************************************************************************
*/
static rba_EcuSecu_ret_ten __GetVin(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8)
{
    // Identifier byte for the Vehicle Identification Number
    *xArPtr_pu8  = RBA_ECUSECU_VIN;
    xArPtr_pu8++;
    // Size in bytes
    *xArPtr_pu8 = RBA_ECUSECU_VIN_SIZE;
    xArPtr_pu8++;
    // Actual Data
    *xArPtr_pu8 = 0x00;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x01;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x02;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x03;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x04;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x05;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x06;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x07;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x08;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x09;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0A;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0B;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0C;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0D;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0E;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0F;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x10;
    xArPtr_pu8++;

    *nrPtrLen_pu8 += RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_VIN_SIZE);

    return(done_e);
}
/*!
***************************************************************************************************
* \brief : Sub-Function to get Builder ID
*
***************************************************************************************************
*/
static rba_EcuSecu_ret_ten __GetBuilderIDNum(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8)
{
    // Identifier byte for the Builder ID
    *xArPtr_pu8 = RBA_ECUSECU_BUILDERID;
    xArPtr_pu8++;
    // Size in bytes
    *xArPtr_pu8 = RBA_ECUSECU_BUILDERID_SIZE;
    xArPtr_pu8++;
    // Actual Data
    *xArPtr_pu8 = 0x00;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x01;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x02;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x03;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x04;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x05;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x06;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x07;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x08;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x09;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0A;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0B;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0C;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0D;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0E;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0F;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x10;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x11;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x12;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x13;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x14;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x15;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x16;
    xArPtr_pu8++;

    *nrPtrLen_pu8 += RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_BUILDERID_SIZE);

    return(done_e);
}
/*!
***************************************************************************************************
* \brief : Sub-Function to get Mileage
*
***************************************************************************************************
*/
static rba_EcuSecu_ret_ten __GetMileage(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8)
{
    // Identifier byte for the Mileage
    *xArPtr_pu8 = RBA_ECUSECU_MILEAGE;
    xArPtr_pu8++;
    // Size in bytes
    *xArPtr_pu8 = RBA_ECUSECU_MILEAGE_SIZE;
    xArPtr_pu8++;
    // Actual Data
    *xArPtr_pu8 = 0x00;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x01;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x02;
    xArPtr_pu8++;

    *nrPtrLen_pu8 += RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_MILEAGE_SIZE);

    return(done_e);
}
/*!
***************************************************************************************************
* \brief : Sub-Function to get Date
*
***************************************************************************************************
*/
static rba_EcuSecu_ret_ten __GetDate(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8)
{
    // Identifier byte for the Date
    *xArPtr_pu8 = RBA_ECUSECU_DATE;
    xArPtr_pu8++;
    // Size in bytes
    *xArPtr_pu8 = RBA_ECUSECU_DATE_SIZE;
    xArPtr_pu8++;
    // Actual  data
    *xArPtr_pu8 = 0x00;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x01;
    xArPtr_pu8++;

    *nrPtrLen_pu8 += RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_DATE_SIZE);

    return(done_e);
}
/*!
***************************************************************************************************
* \brief : Sub-Function to get SW TT number
*
***************************************************************************************************
*/
static rba_EcuSecu_ret_ten __GetSWTTNum(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8)
{
    // Identifier byte for the SW TT Number
    *xArPtr_pu8 = RBA_ECUSECU_SWTTNUM;
    xArPtr_pu8++;
    // Size in bytes
    *xArPtr_pu8 = RBA_ECUSECU_SWTTNUM_SIZE;
    xArPtr_pu8++;
    // Actual Data
    *xArPtr_pu8 = 0x00;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x01;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x02;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x03;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x04;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x05;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x06;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x07;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x08;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x09;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x0A;
    xArPtr_pu8++;
    *nrPtrLen_pu8 += RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_SWTTNUM_SIZE);

    return(done_e);
}
/*!
***************************************************************************************************
* \brief : Sub-Function to get SW Version number
*
***************************************************************************************************
*/
static rba_EcuSecu_ret_ten __GetSWVerNum(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8)
{
    // Identifier byte for the SW Version Number
    *xArPtr_pu8 = RBA_ECUSECU_SWVERNUM;
    xArPtr_pu8++;
    // Size in bytes
    *xArPtr_pu8 = RBA_ECUSECU_SWVERNUM_SIZE;
    xArPtr_pu8++;
    // Actual Data
    *xArPtr_pu8 = 0x00;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x01;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x02;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x03;
    xArPtr_pu8++;
    *nrPtrLen_pu8 += RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_SWVERNUM_SIZE);

    return(done_e);
}

/*!
***************************************************************************************************
* \brief : Sub-Function to get the RSA Key version number for Silent Alarm and Event logging
*
***************************************************************************************************
*/
static rba_EcuSecu_ret_ten __GetSilentAlEventLogKeyVer(uint8* xArPtr_pu8,uint8* nrPtrLen_pu8)
{
    // Identifier byte for RSA Key version number
    *xArPtr_pu8 = RBA_ECUSECU_KEYVERNUM;
    xArPtr_pu8++;
    // Size in bytes
    *xArPtr_pu8 = RBA_ECUSECU_KEYVERNUM_SIZE;
    xArPtr_pu8++;
    // Actual Data
    *xArPtr_pu8 = 0x00;
    xArPtr_pu8++;
    *xArPtr_pu8 = 0x01;
    xArPtr_pu8++;
    *nrPtrLen_pu8 += RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_KEYVERNUM_SIZE);

    return(done_e);
}




