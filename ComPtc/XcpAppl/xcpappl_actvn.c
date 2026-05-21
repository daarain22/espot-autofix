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

/**************************************************************************************************/
/*     Include Section                                                                            */
/**************************************************************************************************/

#include "common.h"
#include "xcpappl_priv.h"
#include "xcpappl_inf.h"

/**************************************************************************************************/
/*     Globals                                                                                     */
/**************************************************************************************************/

XcpAppl_stActvn_e XcpAppl_stActvn;

/***************************************************************************************************
 * Name:         XcpAppl_Actvn_Ini
 * Syntax:       void XcpAppl_Actvn_Ini(void)
 * Parameters:   None
 * Return value: None
 * Description:  Ini Process of activation/deactivion of XCP based on ECU state
 ***************************************************************************************************/
void XcpAppl_Actvn_Ini(void)
{

    /* function pointer to GetEcuMode function of EcuSecu */
    rba_EcuSecu_EcuMode_GetExtInfotfct *getExtInfo_pfn = NULL;
    /* structure used as parameter for GetEcuMode function of EcuSecu (not further used in code) */
    rba_EcuSecu_EcuMode_ExtInfo_tst extInfo;
    /* pointer to MemLay info tab entry */
    rba_MemLay_InfoTable_tst *infoTable_ptr = NULL;

    /* init the activation state */
    XcpAppl_stActvn = XCPAPPL_ACTVN_ERROR_E;

    /* get info table pointer from Memlay to determine ECU state application resp. series */
    if (rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, RBA_MEMLAY_ECUSECU_GETEXTINFO, &infoTable_ptr)
            == E_OK)
    {
        /* Get function pointer to GetEcuMode function of EcuSecu - cast between a pointer to function is needed */
        /* MISRA RULE 11.1 VIOLATION: Cast between a pointer to function is needed (CDG-MemLay-Demand) */
        getExtInfo_pfn = (rba_EcuSecu_EcuMode_GetExtInfotfct*) rba_MemLay_GetAddresPtrFromInfotableEntry(infoTable_ptr);

        if (getExtInfo_pfn != NULL)
        {
            /* send a GETECUMODE extended command */
            extInfo.command_u8 = RBA_ECUSECU_ECUMODE_C_GETECUMODE;
            /* MISRA RULE 1.1 VIOLATION: accessed structur has defined a nameless union as member */
            extInfo.data_au8[0] = 0x00u;
            getExtInfo_pfn(&extInfo);

            if ((extInfo.status_u8 == RBA_ECUSECU_ECUMODE_ST_OK) && (extInfo.length_u8 == 1))
            {
                /* MISRA RULE 1.1 VIOLATION: accessed structur has defined a nameless union as member */
                if (extInfo.data_au8[0] == RBA_ECUSECU_ECUMODE_SERIAL_E)
                {
                    /* ECU is in series mode -> XCP to be deactivated if not already done */
                    /* Hint: STIM and CAL are deactivated in series ECU by XCP driver by default */
                    (void) Xcp_SetControlMode((Xcp_GetControlMode()) & (~(XCP_RESOURCE_DAQ)));

                    /* check performed successfully */
                    XcpAppl_stActvn = XCPAPPL_ACTVN_SERIES_E;
                }
                else
                {
                    /* ECU is in development mode -> nothing to do as XCP is per default active */

                    /* check performed successfully */
                    XcpAppl_stActvn = XCPAPPL_ACTVN_APPLICATION_E;
                }

            }
            else if (extInfo.status_u8 == RBA_ECUSECU_ECUMODE_ST_PENDING)
            {
                /* HSM not ready yet, check needs to be completed in cyclic process */
                XcpAppl_stActvn = XCPAPPL_ACTVN_PENDING_E;
            }
            else
            {
                /* Something went wrong, ExtendedInfo returned invalid response processed properly */
            }

        }
        else
        {
            /* Something went wrong, GetEcuMode function pointer could not be retrieved */
        }
    }
    else
    {
        /* Something went wrong, pointer to memlay info table could not be retrieved */
    }

    if (XcpAppl_stActvn == XCPAPPL_ACTVN_ERROR_E)
    {
        /* Error reaction: disable STIM, DAQ, CAL and PAG*/
        /* Hint: STIM and CAL are deactivated in series ECU by XCP driver */
        (void) Xcp_SetControlMode((Xcp_GetControlMode()) & (~(XCP_RESOURCE_DAQ)));
    }

}

/***************************************************************************************************
 * Name:         XcpAppl_Actvn_Proc
 * Syntax:       void XcpAppl_Actvn_Proc(void)
 * Parameters:   None
 * Return value: None
 * Description:  Cylcic process of activation/deactivion of XCP based on ECU state, needed in case
 *               pending response from Ecu Secu
 ***************************************************************************************************/
void XcpAppl_Actvn_Proc(void)
{
    if (XcpAppl_stActvn == XCPAPPL_ACTVN_PENDING_E)
    {
        /* function pointer to GetEcuMode function of EcuSecu */
        rba_EcuSecu_EcuMode_GetEcuMode_tfct *getEcuMode_pfn = NULL;
        /* pointer to MemLay info tab entry */
        rba_MemLay_InfoTable_tst *infoTable_ptr = NULL;

        /* get info table pointer from Memlay to determine ECU state application resp. series */
        if (rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, RBA_MEMLAY_ECUSECU_GETECUMODE, &infoTable_ptr)
                == E_OK)
        {
            /* Get function pointer to GetEcuMode function of EcuSecu - cast between a pointer to function is needed */
            /* MISRA RULE 11.1 VIOLATION: Cast between a pointer to function is needed (CDG-MemLay-Demand) */
            getEcuMode_pfn = (rba_EcuSecu_EcuMode_GetEcuMode_tfct*) rba_MemLay_GetAddresPtrFromInfotableEntry(
                    infoTable_ptr);

            if (getEcuMode_pfn != NULL)
            {
                /* call GetEcuMode functionto determine ECU state application resp. series */
                if (getEcuMode_pfn(NULL_PTR) != RBA_ECUSECU_ECUMODE_APPLICATION_E)
                {
                    /* ECU is in series mode -> XCP to be deactivated if not already done */
                    /* Hint: STIM and CAL are deactivated in series ECU by XCP driver by default */
                    (void) Xcp_SetControlMode((Xcp_GetControlMode()) & (~(XCP_RESOURCE_DAQ)));

                    /* check performed successfully */
                    XcpAppl_stActvn = XCPAPPL_ACTVN_SERIES_E;
                }
                else
                {
                    /* ECU is in development mode -> nothing to do as XCP is per default active */

                    /* check performed successfully */
                    XcpAppl_stActvn = XCPAPPL_ACTVN_APPLICATION_E;
                }
            }
            else
            {
                /* Something went wrong, GetEcuMode function pointer could not be retrieved */
                XcpAppl_stActvn = XCPAPPL_ACTVN_ERROR_E;
            }
        }
        else
        {
            /* Something went wrong, pointer to memlay info table could not be retrieved */
            XcpAppl_stActvn = XCPAPPL_ACTVN_ERROR_E;
        }

        if (XcpAppl_stActvn == XCPAPPL_ACTVN_ERROR_E)
        {
            /* Error reaction: disable DAQ */
            /* Hint: STIM and CAL are deactivated in series ECU by XCP driver */
            (void) Xcp_SetControlMode((Xcp_GetControlMode()) & (~(XCP_RESOURCE_DAQ)));
        }
    }
}
