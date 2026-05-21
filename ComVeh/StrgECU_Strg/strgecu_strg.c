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


/* global types */
#include "common.h"
#include "strgecu_strg_inf.h"
#include "strgecu_strg_priv.h"



/*
 ***************************************************************************************************
 * Function Name        : StrgECU_Strg_Proc_Ini
 * Function description : Init process. Initializes send messages.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                  Description
 *                        Strg_stSign           Sign of Steering Wheel Angle
 *                        Strg_phiWhl           Steering Wheel Angle(Low Resolution)
 *                        Strg_phiWhlAg         Steering Wheel Angle(High Resolution)
 *                        Strg_stSignADS        Sign of Steering Wheel Angle with ADS
 *                        Strg_phiWhlADS        Steering Wheel Angle with ADS(Low Resolution)
 *                        Strg_phiWhlAgADS      Steering Wheel Angle with ADS(High Resolution)
 *                        Strg_stADS            ADS code info
 *                        Strg_dphiWhlSpd       Steering Wheel Angle Speed
 *                        Strg_trqStrgWhl       Steering Wheel Angle Torque
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void StrgECU_Strg_Proc_Ini(void)
{
    /* initialize messages*/
    initValueRAM(0  ,&Strg_stSign);
    initValueRAM(0  ,&Strg_stSignADS);
    initValueRAM(0  ,&Strg_stADS);

    /* Initialisation of Steering Wheel Angle(Low Resolution) */
    initValueRAM(STRGWHL_ANGLE_ZERO  ,&Strg_phiWhl);
    initValueRAM(STRGWHL_ANGLE_ZERO  ,&Strg_phiWhlADS);
    /* Initialisation of Steering Wheel Angle(High Resolution) */
    initValueRAM(STRGWHL_AG_ZERO  ,&Strg_phiWhlAg);
    initValueRAM(STRGWHL_AG_ZERO  ,&Strg_phiWhlAgADS);

    /* Initialisation of Steering Wheel Angle Speed */
    initValueRAM(STRGWHL_SPD_ZERO  ,&Strg_dphiWhlSpd);

    /* Initialisation of Steering Wheel Angle Torque */
    initValueRAM(TRQ_ZERO ,&Strg_trqStrgWhl);

    /* Initialise the Signal qualities to default (12) value */
    DSM_RepSignalQuality(DSQ_StrgWhl, DSM_QUAL_DEFAULT);
    DSM_RepSignalQuality(DSQ_StrgWhlADS, DSM_QUAL_DEFAULT);
    DSM_RepSignalQuality(DSQ_StrgWhlTrq, DSM_QUAL_DEFAULT);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END


/*
 ***************************************************************************************************
 * Function Name        : StrgECU_Strg_Proc
 * Function description : Process for strgecu.
 *
 * Input messages       : Name                 Description
 *                        Com_stFrmRxEna       bit mask of enabled RX messages
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void StrgECU_Strg_Proc(void)
{
    /* Check if LWS1 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_LWS1_BP) )
    {
        /* get steering wheel angle, the sign of steering wheel angle,
         the Steering wheel angle speed and the sign of the Steering wheel angle speed from LWS1 */
        StrgECU_Strg_StrgWhl(FId_ComLWS1DefTmp, FId_ComLWS1Def, COM_RXFRM_LWS1_BP);
    }
    else
    {
        /* signal qualities are set to default during initialisation */
    }

    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_LH3_BP) )
    {
        /* get steering wheel angle torque, the sign of steering wheel angle torque,
         and the valid information of the Steering wheel angle torque from LH3 */
        StrgECU_Strg_StrgWhlTrq_inl();
    }
    else
    {
        /* signal qualities are set to default during initialisation */        
    }

    /* Check if LWI01 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_LWI01_BP) )
    {
        /* get steering wheel angle and the sign of steering wheel angle from LWI01 */
        StrgECU_Strg_StrgWhl(FId_ComLWI01DefTmp, FId_ComLWI01Def, COM_RXFRM_LWI01_BP);
    }
    else
    {
        /* signal qualities are set to default during initialisation */
    }

    /* Check if SCU01 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_SCU01_BP) )
    {
        /* get steering wheel angle and the sign of steering wheel angle from SCU01 */
        StrgECU_Strg_StrgWhlADS_inl();
    }
    else
    {
        /* signal qualities are set to default during initialisation */

        /*Set the tested flag for DFC_StrgWhlADS */
        ComCIL_SetTstFlag(&DFC_StrgWhlADS);
    }

    /* Check if GW05 frame is enabled */
    if ( ComCIL_GetFrmEna(Com_stFrmRxEna,(uint8) COM_RXFRM_GW05_BP) )
    {
        /* get ADS code info from GW05 */
        StrgECU_Strg_StADS_inl();
    }
    else
    {
        /* signal qualities are set to default during initialisation */
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 ***************************************************************************************************
 * Function Name        : StrgECU_Strg_StrgWhl
 * Function description : Get steering wheel angle and the sign of steering wheel angle.
 *
 * Input messages       : Name                 Description
 *                        Com_stPhiWhlSign     Steering Wheel Angle Sign
 *                        Com_phiWhlAg         Steering Wheel Angle
 *                        Com_stWhlSens        Steering Wheel Sensor Status
 *                        Com_stPhiWhl         Q-bit for Steering Wheel Angle
 *                        Com_stWhlSpdSign     Steering Wheel Angle Speed Sign
 *                        Com_dphiWhlSpd       Steering Wheel Angle Speed
 *
 * Output messages      : Name                 Description
 *                        Strg_stSign          Steering Wheel Angle Sign
 *                        Strg_phiWhl          Steering Wheel Angle(Low Resolution)
 *                        Strg_phiWhlAg        Steering Wheel Angle(High Resolution)
 *                        Strg_dphiWhlSpd      Steering Wheel Angle Speed
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void StrgECU_Strg_StrgWhl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 stRoot)
{
    uint8 stSigQual;
    bool stErrCond;

    if(stRoot == COM_RXFRM_LWS1_BP)
    {
        if (DSM_GetDscPermission(FId_ComLWS1DefTmp) != FALSE)
        {
            if (Strg_stStrgSensErrDet_C > STRGSENS_FADOUT_PERMERR)
            {
                /* report error pattern to DSM */
                (void)DSM_DebRepCheck( DFC_StrgSensPerm
                               ,(Com_stStrgWhlInt == COM_STRGWHLINT_PERMERR)?
                                 DSM_CHECK_RESULT_DEF :DSM_CHECK_RESULT_OK
                               ,0
                               , DT);
            }
            else
            {
                /* Reset the error debouncing for the Permanent Steering Sensor DFC */
                DSM_ResetDebounce(DFC_StrgSensPerm);
            }

            if(Strg_stStrgSensErrDet_C > STRGSENS_FADOUT_TMPERR)
            {
                /* report error pattern to DSM */
                (void)DSM_DebRepCheck( DFC_StrgSensTmp
                                       ,((Com_stStrgWhlInt == COM_STRGWHLINT_TMPERR) ?
                                         DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                                       ,0
                                       , DT);
            }
            else
            {
                /* Reset the error debouncing for the Temporary Steering Sensor DFC */
                DSM_ResetDebounce(DFC_StrgSensTmp);
            }

            /* get error condition */
            stErrCond = (bool)( (Com_stStrgWhlInt == COM_STRGWHLINT_NOINIT ) ||
                                (Com_stStrgWhlInt == COM_STRGWHLINT_TMPERR) ||
                                (Com_stStrgWhlInt == COM_STRGWHLINT_PERMERR) );
        }
        else
        {
            /* Reset the error debouncing for the LWS1 frame */
            DSM_ResetDebounce(DFC_StrgSensPerm);
            DSM_ResetDebounce(DFC_StrgSensTmp);
            stErrCond = FALSE;
        }

    }
    else if(stRoot == COM_RXFRM_LWI01_BP)
    {
        if (DSM_GetDscPermission(FId_ComLWI01DefTmp) != FALSE)
        {
            /* get error condition */
            stErrCond = (bool)(SrvB_GetBit(Com_stWhlSens, COM_STSTRG_NOADJ_BP) ||
                               SrvB_GetBit(Com_stPhiWhl, COM_STSTRG_QUAL_BP) ||
                               (Com_phiWhlAg == FRM_ERRVAL_S16) );
            
            /* report error pattern to DSM */
            (void) DSM_DebRepCheck( DFC_StrgWhl
                                  ,(stErrCond != FALSE)?DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                                  ,0
                                  , DT);
        }
        else
        {
            /* Reset the Steering Wheel  Sensor DFC */
            DSM_ResetDebounce(DFC_StrgWhl);
            stErrCond = FALSE;
        }

    }
    /* To remove MISRA Warning */
    else
    {
        /* To Remove Compiler Warning */
        stErrCond = FALSE;
    }

    /* check for CAN init value received and no error active */
    if  ( (Com_phiWhlAg == FRM_NEUTVAL_S16) && (stErrCond == FALSE))  
    {
        /* use default values in case of CAN init value received */
        stSigQual = DSM_QUAL_DEFAULT;

        /* set signal quality to DSM_QUAL_1 to indicate init value */
        DSM_RepSignalQuality(DSQ_StrgWhl, DSM_QUAL_1);
    }
    else
    {
        /* Examine if there is a preliminary error (TO, DLC) of LWI01 or LWS1 frame */
        /* This is a temporary solution .When Com_dphiWhlSpd is having an error value report DSQ */ 
        /*to DSM_QUAL_DEFAULT */
        stSigQual = ComCIL_SetSignalQual((uint8)COMCIL_SWTDEF_PREMFROZEN,
                                         &FIdDefTmp,
                                         &FIdDef,
                                         &DSQ_StrgWhl,
                                         (stErrCond ||(Com_dphiWhlSpd == FRM_ERRVAL_S32)),
                                         NULL);
    }

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case DSM_SIGNAL_OK:
        {
            /* Updating ASW message for " sign of steering wheel angle" from COM message */
            Strg_stSign = Com_stPhiWhlSign;

            /* Updating ASW message for "steering wheel angle(Low Resolution) " from COM message */
            Strg_phiWhl = SrvB_MulDiv16(Com_phiWhlAg, STRGECU_FACTWHLAG_RES, STRGECU_FACTWHLANGLE_RES);

            /* Updating ASW message for "steering wheel angle(High Resolution) " from COM message */
            Strg_phiWhlAg = Com_phiWhlAg;

            /*Checking for Neutral value  */
            if (Com_dphiWhlSpd == FRM_NEUTVAL_S32)
            {
                Strg_dphiWhlSpd = STRGWHL_SPD_ZERO;
            }
            else
            {
                /*Check for the sign bit information*/            
                if(SrvB_GetBit(Com_stWhlSpdSign, 0) != FALSE)
                {
                    /* Updating ASW message for "steering wheel angle speed" from COM message */
                    Strg_dphiWhlSpd = Com_dphiWhlSpd * MINUS_ONE;
                }
                else
                {
                    /* Updating ASW message for "steering wheel angle speed" from COM message */
                    Strg_dphiWhlSpd = Com_dphiWhlSpd;
                }
            
            }
            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case DSM_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case DSM_QUAL_DEFAULT:
        default:
        {
            /* set error value */
            Strg_stSign = 0;
            /* Steering Wheel Angle(Low Resolution) */
            Strg_phiWhl   = STRGWHL_ANGLE_ZERO;
            /* Steering Wheel Angle(High Resolution) */
            Strg_phiWhlAg = STRGWHL_AG_ZERO;
            /* Steering Wheel Angle Speed */
            Strg_dphiWhlSpd = STRGWHL_SPD_ZERO;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : StrgECU_Strg_StrgWhlADS_inl
 * Function description : Get steering wheel angle and the sign of steering wheel angle with Audi
                          Dynamic steering.
 *
 * Input messages       : Name                 Description
 *                        Com_stPhiWhlSignADS  Steering Wheel Angle Sign
 *                        Com_phiWhlAgADS      Steering Wheel Angle
 *
 * Output messages      : Name                 Description
 *                        Strg_stSignADS       Steering Wheel Angle Sign
 *                        Strg_phiWhlADS       Steering Wheel Angle(Low Resolution)
 *                        Strg_phiWhlAgADS     Steering Wheel Angle(High Resolution)
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */

static inline void StrgECU_Strg_StrgWhlADS_inl(void)
{
    uint8 stSigQual;

    /* check for CAN init value received */
    if (Com_phiWhlAgADS == FRM_NEUTVAL_S16)
    {
        /* use default values in case of CAN init value received */
        stSigQual = DSM_QUAL_DEFAULT;

        /* set signal quality to DSM_QUAL_1 to indicate init value */
        DSM_RepSignalQuality(DSQ_StrgWhlADS, DSM_QUAL_1);
    }
    else
    {
        /* Examine if there is a preliminary error (TO, DLC)  */
        stSigQual = ComCIL_SetSignalQual((uint8)COMCIL_SWTDEF_PREMFROZEN,
                                         &FId_ComSCU01DefTmp,
                                         &FId_ComSCU01Def,
                                         &DSQ_StrgWhlADS,
                                         Com_phiWhlAgADS == FRM_ERRVAL_S16,
                                         &DFC_StrgWhlADS);
    }

    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case DSM_SIGNAL_OK:
        {
            /* Updating ASW message from COM message */
            Strg_stSignADS = Com_stPhiWhlSignADS;
            /* Steering Wheel Angle(Low Resolution) */
            Strg_phiWhlADS = SrvB_MulDiv16(Com_phiWhlAgADS, STRGECU_FACTWHLAG_RES, STRGECU_FACTWHLANGLE_RES);
            /* Steering Wheel Angle(High Resolution) */
            Strg_phiWhlAgADS = Com_phiWhlAgADS;

            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case DSM_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case DSM_QUAL_DEFAULT:
        default:
        {
            /* set error value */
            Strg_stSignADS = 0;
            /* Steering Wheel Angle(Low Resolution) */
            Strg_phiWhlADS   = STRGWHL_ANGLE_ZERO;
            /* Steering Wheel Angle(High Resolution) */
            Strg_phiWhlAgADS = STRGWHL_AG_ZERO;
            break;
        }
    }
}

/*
 ***************************************************************************************************
 * Function Name        : StrgECU_Strg_StADS_inl
 * Function description : Get status of idle demand.
 *
 * Input messages       : Name                 Description
 *                        Com_stADS            ADS-coding info
 *
 * Output messages      : Name                 Description
 *                        Strg_stADS           ADS-coding info
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */

static inline void StrgECU_Strg_StADS_inl(void)
{
    /* Check if CAN version V6x is selected */
    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
    /* Reporting DFC only if there is no error in GW05 frame */
    if (DSM_GetDscPermission(FId_ComGW05DefTmp) != FALSE)
    {
        /* Perform the ESP_07 frame reception check and report the timeout status to DFC */
        (void)DSM_DebRepCheck( DFC_ComESP07TO
                              ,((SrvB_GetBit(Com_stRtdFrmTO, COM_STRTDFRMTO_ESP07_BP)) ?
                                 DSM_CHECK_RESULT_DEF  :DSM_CHECK_RESULT_OK)
                              ,0
                              ,(uint32)DT
                              );
    }
    else
    {
        /* Reset the error debouncing for the ESP_07 frame */
        DSM_ResetDebounce(DFC_ComESP07TO);
    }
    #endif
    /* Strg_stADS is calculated as follows:
       Strg_stADS = 0: Com_stADS == 0 || Com_stADS == 1
       Strg_stADS = 1: Com_stADS == 2
       In case of GW05 disabled, Strg_stADS shall be 0. Otherwise Strg_stADS can be calculated as
       described above, since Com_stADS is frozen on GW05 frame error => FId_ComGW05Def need
       not be checked.*/

    /* ADS code-info is in bit 1 of Com_stADS */
    Strg_stADS = (Com_stADS >> 1);
}

/*
 ***************************************************************************************************
 * Function Name        : StrgECU_Strg_StrgWhlTrq
 * Function description : Get steering wheel angle torque, the sign of steering wheel angle torque
 *                        and the steering wheel angle torque valid information.
 *
 * Input messages       : Name                      Description
 *                        Com_trqStrgWhl            Steering wheel angle torque
 *                        Com_stTrqStrgWhlSign      Steering wheel angle torque sign
 *                        Com_stTrqStrgWhlVld       Steering wheel angle torque valid information
 *
 * Output messages      : Name                      Description
 *                        Strg_trqStrgWhl           Steering wheel angle torque
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */

static inline void StrgECU_Strg_StrgWhlTrq_inl(void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of LH3 frame */
    stSigQual = ComCIL_SetSignalQual((uint8)COMCIL_SWTDEF_PREMFROZEN,
                                     &FId_ComLH3DefTmp,
                                     &FId_ComLH3Def,
                                     &DSQ_StrgWhlTrq,                              
                                     (((bool)(Com_trqStrgWhl == FRM_ERRVAL_S16)) || ((bool)Com_stTrqStrgWhlVld)),
                                     NULL);
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case DSM_SIGNAL_OK:
        {

            /*Check for the sign bit information*/            
            if(SrvB_GetBit(Com_stTrqStrgWhlSign, 0) != FALSE)
            {
                /* Updating ASW message for "steering wheel angle torque" from COM message */
                Strg_trqStrgWhl = Com_trqStrgWhl * MINUS_ONE;
            }
            else
            {
                /* Updating ASW message for "steering wheel angle torque" from COM message */
                Strg_trqStrgWhl = Com_trqStrgWhl;
            }

            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case DSM_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }

        /* signal quality is defect - set defect values */
        case DSM_QUAL_DEFAULT:
        default:
        {
            /* Steering Wheel Angle Torque */
            Strg_trqStrgWhl = TRQ_ZERO;

            break;
        }
    }
    
}
