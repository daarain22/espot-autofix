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

#include "common.h"
#include "eemecu_ign_inf.h"
#include "eemecu_ign_priv.h"


/*
 ***************************************************************************************************
 * EEMECU_Ign_Proc_Ini
 * Init process. Initializes send messages.
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EEMECU_Ign_Proc_Ini(void)
{
    /* initialize messages */
    Ign_bT15Ext = 0;
    Ign_bT15SVExt = 0;
    Ign_bT75 = FALSE;
    Ign_bT50 = FALSE;
    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_IgnT15);
    ComCIL_InitSignalQuality(DSQ_IgnT75);
    ComCIL_InitSignalQuality(DSQ_IgnT50);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * EEMECU_Ign_Proc
 * Start ignition process implementation
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EEMECU_Ign_Proc(void)
{
    /* Check if IGN frame is enabled */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_STIGN1_BP) != 0) )
    {
        /* get status of Ign_bT15Ext and Ign_bT15SVExt */
        EEMECU_Ign_T15_inl(COM_RXFRM_STIGN1_BP, FId_ComSTIGN1DefTmp,  FId_ComSTIGN1Def,  (bool)1);

        /* Check whether the source for T75 signal is from CAN frame STIGN1 */
        if ( Com_swtT75SrcSel_C == COM_SELT75STIGN1 )
        {
            /* Get the status of Klemme X (Ign_bT75) and set the Signal quality */
            EEMECU_Ign_T75_inl( COM_RXFRM_STIGN1_BP,
                                FId_ComSTIGN1DefTmp,
                                FId_ComSTIGN1Def,
                                SrvB_GetBit(Com_stIgn, COM_STIGN1_T75_BP));
        }
        else
        {
            /* Retain the init value for the signal quality DSQ_st.DSQ_IgnT75 */
        }

        /* Check whether the source for T50 signal is from CAN frame STIGN1 */
        if ( Com_swtT50SrcSel_C == COM_SELT50STIGN1 )
        {
            /* Get the status of T50 (Ign_bT50) from CAN frame STIGN1 and set the signal quality */
            EEMECU_Ign_T50_inl( COM_RXFRM_STIGN1_BP,
                                FId_ComSTIGN1DefTmp,
                                FId_ComSTIGN1Def,
                                SrvB_GetBit(Com_stIgn, COM_STIGN1_T50_BP));
        }
        else
        {
            /* Retain the init value for the signal quality DSQ_st.DSQ_IgnT50 */
        }
    }
    else if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_STIGN01_BP) != 0) )
    {
        /* get status of Ign_bT15Ext */
        EEMECU_Ign_T15_inl(COM_RXFRM_STIGN01_BP, FId_ComSTIGN01DefTmp, FId_ComSTIGN01Def, (bool)0);

        /* Get the status of T50 (Ign_bT50) from CAN frame STIGN01 and set the signal quality */
        EEMECU_Ign_T50_inl( COM_RXFRM_STIGN01_BP,
                            FId_ComSTIGN01DefTmp, FId_ComSTIGN01Def,
                            SrvB_GetBit(Com_stIgn, COM_STIGN1_T50_BP));
    }
    else
    {
    /* If none of STIGN1 and STIGN01 frame is enabled then set signal quality to
    default level, already done in the Initialisation process */
    }


    /* The enable can be only active if the right CAN matrix is selected */
    if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_ESCU_BP) != 0) )
    {
        /* Check whether the source for T75 signal is from CAN frame ESCU */
        if ( Com_swtT75SrcSel_C == COM_SELT75ESCU )
        {
            /* Get the status of Klemme X (Ign_bT75) and set the Signal quality */
            EEMECU_Ign_T75_inl( COM_RXFRM_ESCU_BP,
                                FId_ComESCUDefTmp,
                                FId_ComESCUDef,
                                SrvB_GetBit(Com_stESCU, COM_STESCU_T75_BP));
        }
        else
        {
            /* Retain the init value for the signal quality DSQ_st.DSQ_IgnT75 */
        }

        /* Check whether the source for T50 signal is from CAN frame ESCU */
        if ( Com_swtT50SrcSel_C == COM_SELT50ESCU )
        {
            /* Get the status of T50 (Ign_bT50) from CAN frame ESCU and set the signal quality */
            EEMECU_Ign_T50_inl( COM_RXFRM_ESCU_BP,
                                FId_ComESCUDefTmp,
                                FId_ComESCUDef,
                                SrvB_GetBit(Com_stESCU, COM_STESCU_T50_BP));
        }
        else
        {
            /* Retain the init value for the signal quality DSQ_st.DSQ_IgnT50 */
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * EEMECU_Ign_T15_inl
 * Report status of Ign_bT15Ext and Ign_bT15SVExt. Only Ign_bT15Ext is being updated for the AUDI
 * B8 Can Frame ( STIGN01 ), but both Ign_bT15Ext and Ign_bT15SVExt is being updated for the STIGN1
 * Can Frame. The values of both the variables are necessarily freezed at when any Temporary or
 * Permanent error occurs i.e the last valid value is the default value.
 * \param   DSM_FIdType, DSM_FIdType, bool
 * \arg     FIdDefTmp,   FIdDef,      STIGN1_Flag
 * \return  void
 * \retval  None
 * \seealso COM_STIGN1_T15EXT_BP, COM_STIGN1_T15SVEXT_BP
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void EEMECU_Ign_T15_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, bool STIGN1_Flag)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC) or error value of IGN frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_IgnT15,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* set bit for terminal 15 */
            Ign_bT15Ext = SrvB_GetBit(Com_stIgn, COM_STIGN1_T15EXT_BP);
            if (STIGN1_Flag != (bool)0)
            {
                /* set bit for terminal 15SV */
                Ign_bT15SVExt = SrvB_GetBit(Com_stIgn, COM_STIGN1_T15SVEXT_BP);
            }
            break;
        }
        /* signal quality is preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze Ign_bT15Ext, Ign_bT15SVExt */
            break;
        }
        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze Ign_bT15Ext, Ign_bT15SVExt */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/*
 ***************************************************************************************************
 * EEMECU_Ign_T75_inl
 * Report status of Ign_bT75. The values the variable are necessarily freezed when any Temporary or
 * Permanent error occurs.
 * \param   DSM_FIdType, DSM_FIdType, bool
 * \arg     FIdDefTmp,   FIdDef,      stT75
 * \return  void
 * \retval  None
 * \seealso COM_STIGN1_T75_BP, COM_STESCU_T75_BP
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void EEMECU_Ign_T75_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, bool stT75)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC) or error value of IGN frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_IgnT75,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            Ign_bT75 = !(stT75);
            break;
        }
        /* signal quality is preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing to freeze Ign_bT75 */
            break;
        }
        case COMCIL_QUAL_DEFAULT:
        {
            Ign_bT75 = FALSE;
            break;
        }
        case COMCIL_QUAL_INIT:
        default:
        {
            /* do nothing to freeze Ign_bT75 */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * EEMECU_Ign_T50_inl
 *
 * This inline function is used to update the status of T50 with COM messages of ESCU frame or 
 * STIGN1 frame based on the signal quality DSQ_st.DSQ_IgnT50.
 *
 * \param   FIdDefTmp
 * \arg     This FId will be inhibited by the preliminary frame errors of ESCU (or STIGN1) frame.
 * \param   FIdDef
 * \arg     This FId will be inhibited by the final frame errors of ESCU (or STIGN1) frame.
 * \param   stT50
 * \arg     Com_stESCU.5 for ESCU frame and Com_stIgn.1 for STIGN1 frame.
 * \return  void
 * \retval  None
 * \seealso ComCIL_SetSignalQual
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void EEMECU_Ign_T50_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, bool stT50)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC) or error value of IGN frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_IgnT50,
                                        FALSE,
                                        NULL);

    /* Set ASW messages depending on the signal quality DSQ_st.DSQ_IgnT50 */
    switch(stSigQual)
    {
        /* If the Signal quality is OK then update the ASW message with COM message */
        case COMCIL_QUAL_OK:
        {
            /* Update the status of T50 */
            Ign_bT50 = stT50;
            break;
        }

        /* If the Signal quality is preliminary frozen then freeze the values  */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing to freeze Ign_bT50 */
            break;
        }

        /* If the Signal quality is defective then set defect values */
        case COMCIL_QUAL_DEFAULT:
        {
            Ign_bT50 = FALSE;
            break;
        }

        /* signal quality is Init - set default values */
        case COMCIL_QUAL_INIT:
        default:
        {
            /* Do nothing to freeze Ign_bT50 */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END



