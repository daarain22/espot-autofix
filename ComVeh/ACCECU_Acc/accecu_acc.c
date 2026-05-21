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

/* module interface */
#include "accecu_acc_inf.h"
#include "accecu_acc_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * ACCECU_ACC_Proc_Ini.
 *
 * Initialisation the ASW messages which are updated from ACCECU messages.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso  DSM_RepSignalQuality
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void ACCECU_ACC_Proc_Ini(void)
{
    /* Initialise the ASW messages */
    /*ACC_aDes         = ACC_ZERO; */       /* Desired acceleration */
    /* ACC_bAccIntv     = FALSE;      */    /* Release Acceleration demand */
    ACC_bAccNeutr    = TRUE;                /* Neutral value status for desired acceleration */
    /* ACC_st           = 0;          */    /* Status of ACC for application software */
    /* ACC_bDeclOvrRun  = FALSE;      */    /* Status of ACC overrun for application software */
    /* ACC_bOvrRunPhd   = FALSE;      */    /* For preventing Overrun shutoff */
    /* ACC_bDODynLim    = FALSE;      */    /* Limited ACC drive off dynamic */
    /* ACC_bFrmRx       = FALSE;      */    /* ACC message was received */
    ACC_daNgvDes      = Com_daACCDes_C;     /* Negative Desired acceleration */
    ACC_daPsvDes      = Com_daACCDes_C;     /* Positive Desired acceleration */
    /* ACC_bStop        = FALSE ;     */    /* Staus of ACC Stop */
    /* ACC_stDyn        = 0;          */    /* Status of ACC Dynamic */
    /* ACC_aPtdDvtNgv   = ACCHI_ZERO;   */  /* Positive permissible control variance information */
    /* ACC_aPtdDvtPsv   = ACCHI_ZERO;   */  /* Negative permissible control variance information */
    /* ACC_bBrkMin      = FLASE;        */  /* Minimum brake requirement */
    /* ACC_trqDes       = TRQPRPHIGH_ZERO; */  /* Desired torques */
    /* ACC_bEPBActv = FALSE; */  /* Initialize EPB actuator Info */

    initValueRAM(0  ,&ACC_stTyp);      /* Initialize ACC Type */
    initValueRAM(0  ,&ACC_stStrtStop); /* Initialize ACC Start Stop Info */

    /* Init DSQs */
    ComCIL_InitSignalQuality(DSQ_ACCIntv);
    ComCIL_InitSignalQuality(DSQ_ACCSt);
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * ACCECU_ACC_Proc
 *
 * This is a 20msec process, which updates the ASW messages with the messages received from AccECU
 * based on the signal qualities and activation/deactivation of frames.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_GetFrmEna
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void ACCECU_ACC_Proc(void)
{
    /* Check if ACCA frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ACCA_BP)) != FALSE )
    {
        /* Update the ASW msgs with ACCA frame COM msgs based on the signal quality DSQ_ACCIntv */
        ACCECU_ACC_ACCIntv(COM_RXFRM_ACCA_BP, FId_ComACCADefTmp, FId_ComACCADef);

        /* Update the ASW msgs with ACCA frame COM msgs based on the signal quality DSQ_ACCSt */
        ACCECU_ACC_ACCSt(COM_RXFRM_ACCA_BP, FId_ComACCADefTmp, FId_ComACCADef);
    }
    /* Check if ACC1-Recieve frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ACC1_RX_BP)) != FALSE )
    {
        /* Update the ASW msgs with ACC01 frame COM msgs based on the signal quality DSQ_ACCIntv */
        ACCECU_ACC_ACCIntv(COM_RXFRM_ACC1_RX_BP, FId_ComACC1DefTmp, FId_ComACC1Def);

        /* Update the ASW msgs with ACC01 frame COM msgs based on the signal quality DSQ_ACCSt */
        ACCECU_ACC_ACCSt(COM_RXFRM_ACC1_RX_BP, FId_ComACC1DefTmp, FId_ComACC1Def);
    }
    /* Check if ACC01 frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ACC01_BP)) != FALSE )
    {
        /* Update the ASW msgs with ACC01 frame COM msgs based on the signal quality DSQ_ACCIntv */
        ACCECU_ACC_ACCIntv(COM_RXFRM_ACC01_BP, FId_ComACC01DefTmp, FId_ComACC01Def);

        /* Update the ASW msgs with ACC01 frame COM msgs based on the signal quality DSQ_ACCSt */
        ACCECU_ACC_ACCSt(COM_RXFRM_ACC01_BP, FId_ComACC01DefTmp, FId_ComACC01Def);
    }
    /* Check if ACC05 frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ACC05_BP)) != FALSE )
    {
        /* Update the ASW msgs with ACC05 frame COM msgs based on the signal quality DSQ_ACCIntv */
        ACCECU_ACC_ACCIntv(COM_RXFRM_ACC05_BP, FId_ComACC05DefTmp, FId_ComACC05Def);

        /* Update the ASW msgs with ACC05 frame COM msgs based on the signal quality DSQ_ACCSt */
        ACCECU_ACC_ACCSt(COM_RXFRM_ACC05_BP, FId_ComACC05DefTmp, FId_ComACC05Def);
    }
    else
    {
        /* Retain the initial value (DSM_QUAL_DEFAULT) of DSQs */
    }

    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP1_BP)) != FALSE )
    {
        ACCECU_ACC_NoPlaus_inl();
    }
    else
    {
        /* Take the init values */
    }

    /* Check if ACCA frame is received once (needed for CrCtl/ACC pausibility check) */
    if (ACC_bFrmRx == FALSE)
    {
        ACCECU_ACC_CheckFrmRx_inl();
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * ACCECU_ACC_ACCIntv
 *
 * This function is used to update the ASW messages with COM messages of ACCA/ACC01/ACC1_RX
 * frame based on the signal quality DSQ_st.DSQ_ACCIntv.
 *
 * Signal quality for Desired Acceleration from ACCA frame:
 * The signal quality DSQ_st.DSQ_ACCIntv is set under the following conditions to DSM_QUAL_DEFAULT:
 * · The frame ACCA is not activated for reception (Com_stFrmRxEna[5].1= 0) or
 * · An error indicator was received (Com_aACCDes == MAXSINT16) or
 * · A final CAN frame error for the Frame ACCA is present (DINH_stFId. FId_ComACCADef.5= 0)
 *
 * Signal quality for Desired Acceleration from the frame ACC01:
 * The signal quality DSQ_st.DSQ_ACCIntv is set under the following conditions to DSM_QUAL_DEFAULT:
 * · The frame ACC01 is not activated for the reception (Com_stFrmRxEna[9].5 =0) or
 * · A final CAN Frame error for the frame ACC01 is present (DINH_stFId.FId_ComACC01Def.5 = 0)
 *
 * Signal quality for Desired Acceleration from ACC1_RX frame:
 * The signal quality DSQ_st.DSQ_ACCIntv is set under the following conditions to DSM_QUAL_DEFAULT:
 * · The frame ACC1_RX is not activated for reception (Com_stFrmRxEna[5].2= 0) or
 * · An error indicator was received (Com_rtrqACCDes == MAXSINT16) or
 * · A final CAN frame error for the Frame ACC1_RX is present (DINH_stFId. FId_ComACC1Def.5= 0)
 *
 * ACCA:
 *  When the Signal quality is DSM_QUAL_OK :
 * .In case Com_aACCPtdDvtPsv = MAXSINT16 or MINSINT16,the messages ACC_aPtdDvtPsv set to 0 m/s²,
 *  otherwise updated by COM message.
 * .In case Com_aACCPtdDvtNgv = MAXSINT16 or MINSINT16,the messages ACC_aPtdDvtNgv  set to 0 m/s² ,
 *  otherwise updated by COM message.
 * .Incase Com_daACCPsvDes=MAXSINT16or MINSINT16 or Com_daACCPsvDes is less than
 *  0.04 m/s², the messages ACC_daPsvDes updated by Com_daACCDes_C, otherwise updated by COM message.
 * .Incase Com_daACCNgvDes=MAXSINT16or MINSINT16 or Com_daACCNgvDes  is less than
 *  0.04 m/s²,the messages ACC_daNgvDes updated by Com_daACCDes_C, otherwise updated by COM message.
 *
 * ACC_01:
 * When the Signal quality is DSM_QUAL_OK :
 * .Com_aACCPtdDvtPsv & Com_aACCPtdDvtNgv  updated by COM message
 * .Incase Com_daACCNgvDes or Com_daACCPsvDes is less than 0.04 m/s², ACC_daNgvDes & ACC_daPsvDes
 *  upadted by Com_daACCDes_C, otherwise updated by COM message.
 * When the Signal quality is not ok then ACC_daPsvDes & ACC_daNgvDes updated by Com_daACCDes_C
 *
 * ACC1_RX:
 * When the Signal quality is DSM_QUAL_OK :
 * .ACC_st, ACC_bOvrRunPhd, ACC_bAccIntv, ACC_bAccNeutr, ACC_trqDes, updated by COM message
 *
 *
 * \param   FrmBitIdx
 * \arg     frame active status, ACCA, ACC1_RX, ACC01.
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of ACCA/ACC01/ACC1_RX frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of ACCA/ACC01/ACC1_RX frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void ACCECU_ACC_ACCIntv(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;
    bool  bErrPat;

    /* Set the error pattern condition based on the frame enable */
    if (FrmBitIdx == COM_RXFRM_ACCA_BP)
    {
        bErrPat = (bool)(Com_aACCDes == FRM_ERRVAL_S16);
    }
    else if (FrmBitIdx == COM_RXFRM_ACC1_RX_BP)
    {
        bErrPat = (bool)(Com_rtrqACCDes == FRM_ERRVAL_S16);
    }
    else
    {
        bErrPat = FALSE;
    }

    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_ACCIntv,
                                        bErrPat,
                                        NULL);

    /* Set ASW messages depending on the signal quality DSQ_ACCIntv */
    switch(stSigQual)
    {
        /* If the Signal quality is OK then update the ASW messages with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Check if ACC01 frame is selected */
            if (FrmBitIdx == COM_RXFRM_ACC01_BP)
            {
                /* Update the Desired acceleration information */
                ACC_aDes = Com_aACCDes;

                /* Update the Release Acceleration demand status from ACC_01 signal */
                ACC_bAccIntv = (Com_stACC == COM_STACC_ACTV) ||
                               (Com_stACC == COM_STACC_OVRD);

                /* Update the ACC Neutral status */
                ACC_bAccNeutr = !(ACC_bAccIntv);

                /*Some existing ACC-ECUs send 0x00 instead of the neutral value 0xFE but 0x00 is
                no usefull information */
               if(Com_daACCNgvDes < ACC_DADES_NEUTR)
               {
                   /* Update the Negative max permissible gradients
                   (Desired acceleration) information with Calibration value  */
                   ACC_daNgvDes = Com_daACCDes_C;
               }
               else
               {
                   /* Update the Negative Desired acceleration information with COM message  */
                   ACC_daNgvDes = Com_daACCNgvDes;
               }
               if (Com_daACCPsvDes < ACC_DADES_NEUTR)
               {
                   /* Update the Positive max permissible gradients
                   (Desired acceleration) information with Calibration value  */
                   ACC_daPsvDes = Com_daACCDes_C;
               }
               else
               {
                   /* Update the Positive Desired acceleration information with COM message  */
                   ACC_daPsvDes = Com_daACCPsvDes;
               }
               /* Upadting the Positive permissible control variance information with COM message*/
                ACC_aPtdDvtPsv = Com_aACCPtdDvtPsv ;

               /* Upadting the negative permissible control variance information with COM message*/
                ACC_aPtdDvtNgv = Com_aACCPtdDvtNgv ;


            }
            else if (FrmBitIdx == COM_RXFRM_ACCA_BP)
            {
                /* Update the Desired acceleration information */
                ACC_aDes = Com_aACCDes;

                /* Update the Release Acceleration demand status from ACCA signal */
                ACC_bAccIntv = Com_stACCIntv;

                /* Check for the Neutral value (MINSINT16) status for desired acceleration */
                if (Com_aACCDes == FRM_NEUTVAL_S16)
                {
                    /* Neutral value recieved */
                    ACC_bAccNeutr = TRUE;
                    /* Upadte ASW message ACC_aDes to 0m/s2 */
                    ACC_aDes = ACC_ZERO;
                }
                else
                {
                    /* Neutral value not recieved */
                    ACC_bAccNeutr = FALSE;

                    /* Upadte by COM message */
                    ACC_aDes = Com_aACCDes;
                }
                /* Since Com_daACCPsvDes & Com_daACCPsvDes contains the same information hence
                   Checking Error Value (0xFF) or Neutral Value (0xFE) for only Com_daACCPsvDes.
                   Some existing ACC-ECUs send 0x00 instead of the neutral value 0xFE but 0x00 is
                   no usefull information */
                if ((Com_daACCPsvDes  == FRM_ERRVAL_S16) ||(Com_daACCPsvDes == FRM_NEUTVAL_S16)
                     || (Com_daACCPsvDes < ACC_DADES_NEUTR))
                {
                   /* Update the Positive & Negative max permissible gradients
                   (Desired acceleration) information with Calibration value  */
                   ACC_daPsvDes = Com_daACCDes_C;
                   ACC_daNgvDes = Com_daACCDes_C;
                }
                else
                {
                    /* Update the Positive& Negative max permissible gradients(Desired acceleration)
                     information With COM messages */
                   ACC_daPsvDes = Com_daACCPsvDes;
                   ACC_daNgvDes = Com_daACCNgvDes;
                }
                /* Since Com_aACCPtdDvtPsv & Com_aACCPtdDvtPsv contains the same information hence
                   Checking Error Value (0xFF) or Neutral Value (0xFE) for only Com_aACCPtdDvtPsv */
                if ((Com_aACCPtdDvtPsv == FRM_ERRVAL_S16) ||(Com_aACCPtdDvtPsv == FRM_NEUTVAL_S16) )
                {
                    /* Upadting the Positive & Negative  permissible control variance information */
                   ACC_aPtdDvtNgv = ACCHI_ZERO;
                   ACC_aPtdDvtPsv = ACCHI_ZERO;
                }
                else
                {
                   /* Upadting the Negative & Positive permissible control variance information */
                   ACC_aPtdDvtNgv =  Com_aACCPtdDvtNgv;
                   ACC_aPtdDvtPsv =  Com_aACCPtdDvtPsv;
                }
            }
            else if (FrmBitIdx == COM_RXFRM_ACC1_RX_BP)
            {
                /* Update the Release Acceleration demand status from ACC1_RX frame */
                ACC_bAccIntv = Com_stACCIntv;
                /* Neutral pattern does not exist */
                ACC_bAccNeutr = FALSE;

                #if (HEVTYP_SY == 0)
                /* translate into high resolution wheel torque */
                ACC_trqDes = ComCIL_TransCANTRQ2TRQHIGH( Com_rtrqACCDes,
                                                         COMCIL_REL2WHLHIGH,
                                                         Com_trqMaxNorm_C,
                                                         CoETS_trqUnFltLtd,
                                                         RngMod_trqClthMin,
                                                         PT_trqLos,
                                                         PT_rTrq,
                                                         VehMot_rTrqDfftl
                                                       );
                #else
                /* translate into high resolution wheel torque */
                ACC_trqDes = ComCIL_TransCANTRQ2TRQHIGH( Com_rtrqACCDes,
                                                         COMCIL_REL2WHLHIGH,
                                                         Com_trqMaxNorm_C,
                                                         TRQ_ZERO,
                                                         Com_trqFrc,
                                                         PT_trqLos,
                                                         PT_rTrq,
                                                         VehMot_rTrqDfftl
                                                       );
                #endif
            }
            else if (FrmBitIdx == COM_RXFRM_ACC05_BP)
            {
                /* Update the Release Acceleration demand status from ACC05 frame */
                ACC_bAccIntv = Com_stACCIntv;

                #if (HEVTYP_SY == 0)
                /* translate into high resolution wheel torque */
                ACC_trqDes = ComCIL_TransCANTRQ2TRQHIGH( Com_trqACCDes,
                                                         COMCIL_INR2WHLHIGH,
                                                         TRQ_ZERO,
                                                         CoETS_trqUnFltLtd,
                                                         RngMod_trqClthMin,
                                                         PT_trqLos,
                                                         PT_rTrq,
                                                         VehMot_rTrqDfftl
                                                       );
                #else
                /* translate into high resolution wheel torque */
                ACC_trqDes = ComCIL_TransCANTRQ2TRQHIGH( Com_trqACCDes,
                                                         COMCIL_INR2WHLHIGH,
                                                         TRQ_ZERO,
                                                         TRQ_ZERO,
                                                         Com_trqFrc,
                                                         PT_trqLos,
                                                         PT_rTrq,
                                                         VehMot_rTrqDfftl
                                                       );
                #endif
            }
            else
            {
                /* NO Code */
            }
            break;
        }

        /* If the Signal quality is preliminary frozen then freeze the values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* ASW messages are freezed */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            ACC_aDes       = ACC_ZERO;
            ACC_bAccIntv   = FALSE;
            ACC_bAccNeutr  = TRUE;
            ACC_daNgvDes   = Com_daACCDes_C;
            ACC_daPsvDes   = Com_daACCDes_C;
            ACC_aPtdDvtNgv = ACCHI_ZERO;
            ACC_aPtdDvtPsv = ACCHI_ZERO;
            ACC_trqDes     = TRQPRPHIGH_ZERO;
            break;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * ACCECU_ACC_ACCSt
 *
 * This function is used to update the ASW messages with COM messages of ACCA (or ACC01)
 * frame based on the signal quality DSQ_st.DSQ_ACCSt.
 * Signal quality for ACC system status information from the ACCA frame:
 * The signal quality DSQ_st.DSQ_ACCSt is set to DSM_QUAL_DEFAULT under the following conditions:
 * · the frame ACCA is not activated for the reception (Com_stFrmRxEna[5].1 =0) or
 * · a final CAN frame error for the frame ACCA is present (DINH_stFId.FId_ComACCADef.5 =0)
 * Signal quality for ACC system status information from the frame ACC01:
 * The signal quality DSQ_st.DSQ_ACCSt is set to DSM_QUAL_DEFAULT under the following conditions:
 * · the frame ACC01 is not activated for the reception (Com_stFrmRxEna[9].5 = 0) or
 * · a final CAN frame error for the frame ACC01 is present (DINH_stFId.FId_ComACC01Def.5 =0)
 *
 * \param   FrmBitIdx
 * \arg     frame active status, ACCA, ACC1_RX, ACC01.
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of ACCA/ACC01/ACC1_RX frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of ACCA/ACC01/ACC1_RX frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual  SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void ACCECU_ACC_ACCSt(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* ACC status mapping for ACC01 frame */
    const sint8 ACCSt_ACC01_cs8[] =
    {
        ACC_OFF_INI,          /* 0. ACC_OFF */
        ACC_OFF_INI,          /* 1. ACC_INIT */
        ACC_STBY_RVERR_OVRD,  /* 2. ACC_STANDBY */
        ACC_ACTV,             /* 3. ACC_AKTIV */
        ACC_ACTV,             /* 4. ACC_OVERRIDE */
        ACC_OFF_INI,          /* 5. Reserved */
        ACC_STBY_RVERR_OVRD,  /* 6. ACC reversibler Error */
        ACC_IRVERR,           /* 7. ACC irreversibler Error */
    };

    /* ACC status mapping for ACC1_RX and ACC05 frame */
    const sint8 ACCSt_ACC1_Rx_ACC05_cs8[] =
    {
        ACC_OFF_INI,          /* 0. ACC_OFF */
        ACC_OFF_INI,          /* 1. ACC_INIT */
        ACC_OFF_INI,          /* 2. ACC_STANDBY */
        ACC_ACTV,             /* 3. ACC_AKTIV */
        ACC_STBY_RVERR_OVRD,  /* 4. ACC_OVERRIDE */
        ACC_OFF_INI,          /* 5. Reserved */
        ACC_OFF_INI,          /* 6. ACC reversibler Error */
        ACC_IRVERR,           /* 7. ACC irreversibler Error */
    };

    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_ACCSt,
                                        FALSE,
                                        NULL);

    /* Set ASW messages depending on the signal quality DSQ_ACCSt */
    switch(stSigQual)
    {
        /* If the Signal quality is OK then update the ASW messages with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Check if ACC01 frame is selected */
            if (FrmBitIdx == COM_RXFRM_ACC01_BP)
            {
                /* Map 3 bit information Com_stACC into 2 bit information ACC_st for ASW. */
                ACC_st = ACCSt_ACC01_cs8[Com_stACC];

                /*Update application software message for Status of ACC Dynamic With COM message */
                ACC_stDyn = Com_stACCDyn;

                /* Update application software message for ACC Minimum Brake Requirement */
                ACC_bBrkMin = Com_stACCBrkMin;
                /* Update application software message for Status of ACC Stop With COM message */
                ACC_bStop = Com_stACCStop;
            }
            else if (FrmBitIdx == COM_RXFRM_ACCA_BP)
            {
                /* Status of ACC for application software */
                ACC_st = Com_stADR;

                /* Update the status of ACC overrun when status of ACC is active and ACC demand */
                if ( (Com_stADR == COM_ACC_ACTIVE) && (Com_stACCIntv != FALSE) )
                {
                    ACC_bDeclOvrRun = SrvB_GetBit(Com_stACCOvrRun, COM_STACCA_DECLOVRRUN_BP);
                }
                else
                {
                    ACC_bDeclOvrRun = FALSE;
                }

                /* Update the Overrun shutoff preventing status */
                ACC_bOvrRunPhd = SrvB_GetBit(Com_stACCOvrRun, COM_STACCA_OVRRUNPHD_BP);
                /* Update application software message for Status of ACC Stop With COM message */
                ACC_bStop = Com_stACCStop;
                /* Update application software message for ACC Type With COM message */
                ACC_stTyp = Com_stACCTyp;
                /*Update application software message for ACC Start Stop Info With COM message */
                ACC_stStrtStop = Com_stACCStrtStop;
            }
            else if (FrmBitIdx == COM_RXFRM_ACC1_RX_BP)
            {
                /* Map 3 bit information Com_stACC into 2 bit information ACC_st for ASW. */
                ACC_st = ACCSt_ACC1_Rx_ACC05_cs8[Com_stACC];
                /* Update the Overrun shutoff preventing status */
                ACC_bOvrRunPhd = SrvB_GetBit(Com_stACCOvrRun, COM_STACCA_OVRRUNPHD_BP);
            }
            else if (FrmBitIdx == COM_RXFRM_ACC05_BP)
            {
                /* Map 3 bit information Com_stACC into 2 bit information ACC_st for ASW. */
                ACC_st = ACCSt_ACC1_Rx_ACC05_cs8[Com_stACC];
                /* Update application software message for limited ACC drive off dynamic with COM message */
                ACC_bDODynLim = Com_stDODynLim;
                /*Update application software message for ACC Start Stop Info With COM message */
                ACC_stStrtStop = Com_stACCStrtStop;
                /* Update application software message for Status of ACC Stop With COM message */
                ACC_bStop = Com_stACCStop;
                /* Update the application software message for EPB actuator status info with COM messgae */
                ACC_bEPBActv = Com_stACCEPBActv;
            }
            else
            {
                /* NO Code */
            }

            /* update ACC torque intervention prevention status */
            ACC_bTrqIntvPrv = Com_stACCTrqIntvPrv;
            break;
        }

        /* If the Signal quality is preliminary frozen then freeze the values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* Do nothing - Freeze the values */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            ACC_st = 0;
            ACC_bDeclOvrRun = FALSE;
            ACC_bOvrRunPhd  = FALSE;
            ACC_stDyn       = 0;
            ACC_bStop       = FALSE;
            ACC_bBrkMin     = FALSE;
            ACC_bDODynLim   = FALSE;
            ACC_stStrtStop  = 0;
            ACC_bTrqIntvPrv = FALSE;
            ACC_bEPBActv    = 0;
            break;
        }
    }

    if (Com_swtACCTyp_C == 0)
    {
        /* value is not received via CAN so take application value */
        ACC_stTyp = Com_stACCTyp_C;
    }
    else
    {
        /* take value from CAN-Message */
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * ACCECU_ACC_NoPlaus_inl
 *
 * This function is used to update the ASW messages with COM messages of DSP1 frame based on
 * frame(DSP1) activation/ CAN frame error
 *
 * \param   void
 * \arg     None
 * \param   void
 * \arg     None
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */

static inline void ACCECU_ACC_NoPlaus_inl(void)
{
    /* Check if any prelimnary frame errors detected in DSP1 frame */
    if (DSM_GetDscPermission(FId_ComACCNoPlaus) != FALSE)
    {
        /* Update the ASW message if no frame errors in DSP1 frame */
        ACC_bNoPlaus = Com_stACCNoPlaus;
    }
    else
    {
        /* Do Nothing */
    }
}


/*
 ***************************************************************************************************
 * Function Name        : ACCECU_ACC_CheckFrmRx_inl
 * Function description : Check if ACCA frame has been received once.
 *                        This check is needed for CrCtl/ACC pausibility check.
 *
 * Input messages       : Name                 Description
 *
 * Output messages      : Name                 Description
 *                        ACC_bFrmRx           status ACCA frame received once
 *
 * Return value         : Name                 Description
 *
 ***************************************************************************************************
 */

static inline void ACCECU_ACC_CheckFrmRx_inl(void)
{
    uint8 rxstate_u8;                /* receive status of ACCA CAN frame */
    uint8 buffer_au8[8];             /* dummy buffer for Can_ReceiveMsg */
    uint8 msgdlc_u8;                 /* CAN DLC for ACCA frame */
    uint16 canhdl_u16;               /* CAN handle for ACCA frame */
    uint32 msgId_u32;                /* CAN ID of ACCA frame */

    /* if ACCA frame is defined and selected CAN version is v4.x */
    if ( (ComCIL_IsRxFrmHdlValid(COM_RXFRM_ACCA_BP) == COMCIL_FRMHDL_VALID) &&
         ((Com_stCANVer & COM_STCANVERMSK_V4) != 0) )
    {
        /* check if frame is enabled */
        if ( ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ACCA_BP) != FALSE )
        {
            /* get receive status from Frm Scheduler */
            ACC_bFrmRx = FrmSch_GetNewMsg(COM_GET_RXFRMHDL(COM_RXFRM_ACCA_BP));
        }
        /* scheduler for ACCA frame is disabled, so Can_Receive has to be called here */
        else
        {
            /* get CAN handle */
            canhdl_u16 = Frm_Ipdu_acs[COM_GET_RXFRMHDL(COM_RXFRM_ACCA_BP)].canhdl_u16;

            /* receive ACCA frame */
            rxstate_u8 = Can_ReceiveMsg(canhdl_u16, &msgId_u32, &msgdlc_u8, &buffer_au8[0]);

            /* check if ACCA frame is received */
            if ( (rxstate_u8 & (CAN_RX_OK | CAN_RX_OVRFLW) ) > 0 )
            {
                ACC_bFrmRx = TRUE;
            }
        }
    }
}
