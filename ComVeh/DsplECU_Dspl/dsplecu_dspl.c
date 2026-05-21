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
/* private module interface */
#include "dsplecu_dspl_inf.h"
#include "dsplecu_dspl_priv.h"


/*
***************************************************************************************************
* Variables
***************************************************************************************************
*/

/**
 ***************************************************************************************************
 * DsplECU_Dspl_Proc_Ini.
 *
 * Init process for DsplECU co-ordinator.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void DsplECU_Dspl_Proc_Ini(void)
{
    /* Initialize the display mileage information */
    /* MISRA RULE 43 VIOLATION: Destination type is too small for conversion of this signed integer.
       Since Dspl_lMlg is a sint32 message and 0xFFFFFFFF is beyond the valid range 0x7FFFFFFF */
    initValueRAM((sint32)DSPL_LMLG_DFLVAL,&Dspl_lMlg);

    /* Initialize the display time information */
    /* Check if DIA1 or DIA01 frame is enabled */
    if ( ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DIA1_BP)) != 0 ) ||
         ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DIA01_BP)) != 0 ) )
    {
        initValueRAM((uint16)DSPL_TITIME_DFLVAL, &Dspl_tiYear);
        initValueRAM((uint8)DSPL_TITIME_DFLVAL, &Dspl_tiMonth);
        initValueRAM((uint8)DSPL_TITIME_DFLVAL, &Dspl_tiDay);
        initValueRAM((uint8)DSPL_TITIME_DFLVAL, &Dspl_tiHour);
        initValueRAM((uint8)DSPL_TITIME_DFLVAL, &Dspl_tiMinute);
        initValueRAM((uint8)DSPL_TITIME_DFLVAL, &Dspl_tiScnd);
    }

    else
    {
        initValueRAM((uint16)DSPL_TITIME_NOTAVAIL, &Dspl_tiYear);
        initValueRAM((uint8)DSPL_TITIME_NOTAVAIL, &Dspl_tiMonth);
        initValueRAM((uint8)DSPL_TITIME_NOTAVAIL, &Dspl_tiDay);
        initValueRAM((uint8)DSPL_TITIME_NOTAVAIL, &Dspl_tiHour);
        initValueRAM((uint8)DSPL_TITIME_NOTAVAIL, &Dspl_tiMinute);
        initValueRAM((uint8)DSPL_TITIME_NOTAVAIL, &Dspl_tiScnd);
    }

    /* DSP1 & DSP02 interface message */
    initValueRAM(FL_L_MIN, &Dspl_volFlTnkQnt);

    /* DSP1  interface messages */
    Dspl_bFlTnk = FALSE;
    initValueRAM(VEL_MAX, &Dspl_vVeh);
    initValueRAM(FALSE, &Dspl_bVelInMiles);

    /* DSP01 interface messages */
    Dspl_bVelInMilesDrvSel = FALSE;
    initValueRAM(FALSE, &Dspl_stACCDsplErr);

    /* DSP2 Interface messages */
    Dspl_bCrCtlVelPrs = FALSE;

    /* DSP1, DSP2 and DSP01 interface messages */
    Dspl_bVelInMilesDrv = FALSE;
    Dspl_bVelInMilesMFA = FALSE;

    /*Initializing the Standing time message(DSP3 and DSP02 interface message) */
    initValueRAM(TIME_S_ZERO, &Dspl_tiT15Off);
    /* Dspl_bT15OffRst = FALSE; */

    /* Initializing the wheel circumference and the learned bit */
    Dspl_bWhlCircLrn = FALSE;
    initValueRAM(0, &Dspl_lWhlCirc);

    /* Dspl_bMlgDsplUn = FALSE */       /* Initialization of Dspl_bMlgDsplUn */

    /* Signal quality set to default value initially, will be updated later if frames are enabled */
    if ( ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DIA1_BP)) != 0 ) ||
         ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DIA01_BP)) != 0 ) ||
         ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP3_BP)) != 0 ))
    {
        DSM_RepSignalQuality(DSQ_DsplMlg , DSM_QUAL_10);
    }
    else
    {
        DSM_RepSignalQuality(DSQ_DsplMlg , DSM_QUAL_DEFAULT);
    }

    if ( ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DIA1_BP)) != 0 ) ||
         ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DIA01_BP)) != 0 ))
    {
        DSM_RepSignalQuality(DSQ_DsplDate , DSM_QUAL_10);
    }
    else
    {
        DSM_RepSignalQuality(DSQ_DsplDate , DSM_QUAL_DEFAULT);
    }


    /* init DSQs */
    ComCIL_InitSignalQuality(DSQ_DsplFlTnk);
    ComCIL_InitSignalQuality(DSQ_DsplVehV);
    ComCIL_InitSignalQuality(DSQ_DsplVelInMiles);
    ComCIL_InitSignalQuality(DSQ_DsplHiLine);
    ComCIL_InitSignalQuality(DSQ_DsplVelInMilesDrv);
    ComCIL_InitSignalQuality(DSQ_DsplVelInMilesMFA);
    ComCIL_InitSignalQuality(DSQ_DsplMlgDsplUn);
    ComCIL_InitSignalQuality(DSQ_DsplFlTnkQnt);
    ComCIL_InitSignalQuality(DSQ_DsplT15Off);
    ComCIL_InitSignalQuality(DSQ_DsplACCDsplErr);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * DsplECU_Dspl_Proc.
 *
 * Coordinator Process for Display messages.
 * This process takes care of updating the Mileage, Date and time information depending on which
 * frame is enabled - DIA1, DSP3, or DIA01.
 * Signal qualities are set to DEFAULT states if none of the frames mentioned are enabled, which is
 * already done in the initialisation stage.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void DsplECU_Dspl_Proc(void)
{
    /*===========================================================================================*/
    /* Frames DIA1, DSP3 and DIA01 are checked;  EXCEPTION is only for Mileage info calculation  */
    /*===========================================================================================*/
    /* Check if CAN version V4x is selected */
    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
    {
        /* Check if DIA1 frame is enabled */
        if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DIA1_BP)) != FALSE )
        {
            /* CAN interface for Mileage information */
            DsplECU_Dspl_DsplMlg(DFC_ComDIA1TO, FId_ComDIA1DefTmp,FId_ComDIA1Def,Com_lMlgDIA);

            /* CAN interface for Date and Time information */
            DsplECU_Dspl_DsplDate(DFC_ComDIA1TO, FId_ComDIA1DefTmp, FId_ComDIA1Def);
        }
        /* Check if DSP3 frame is enabled */
        else if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP3_BP)) != FALSE )
        {
            /* CAN interface for Mileage information */
            DsplECU_Dspl_DsplMlg(DFC_ComDSP3TO,FId_ComDSP3DefTmp,FId_ComDSP3Def,Com_lMlgDSP3);
        }
        else
        {
            /* Signal qualities are set to default values - Done during initialisation */
        }
    }
    #else
    {
        /* Do nothing */
    }
    #endif

    /* Check if CAN version V6x is selected */
    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
    {
        /* Check if DIA01 frame is enabled */
        if ( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DIA01_BP)) != FALSE )
        {
            /* CAN interface for Mileage information */
            DsplECU_Dspl_DsplMlg(DFC_ComDIA01TO,FId_ComDIA01DefTmp,FId_ComDIA01Def,Com_lMlgDIA);

            /* CAN interface for Date and Time information */
            DsplECU_Dspl_DsplDate(DFC_ComDIA01TO, FId_ComDIA01DefTmp, FId_ComDIA01Def);
        }
        else
        {
            /* Signal qualities are set to default values - Done during initialisation */
        }
    }
    #else
    {
        /* Do nothing */
    }
    #endif

    /*===========================================================================================*/
    /* --- Functions for TOS frame signals ----------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if TOS frame is enabled */
    if( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TOS_BP)) != FALSE )
    {
        /* CAN interface for oil level warning threshold */
        DsplECU_Dspl_OilWrnThresOfsExs_inl ();
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for DSP1 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if DSP1 frame is enabled */
    if( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP1_BP)) != FALSE )
    {
        /* CAN ASW interface for fuel quantity warning in tank */
        DsplECU_Dspl_DsplFlTnkWarn_inl(FId_ComDSP1DefTmp, FId_ComDSP1Def, COM_RXFRM_DSP1_BP);

        /* CAN ASW interface for vehicle velocity */
        DsplECU_Dspl_DsplVehV(FId_ComDSP1DefTmp, FId_ComDSP1Def, COM_RXFRM_DSP1_BP);

        /* CAN ASW interface for unit of displayed velocity */
        if (Com_swtDsplVelInMiles_C == 0)
        {
            DsplECU_Dspl_DsplVelInMiles(FId_ComDSP1DefTmp, FId_ComDSP1Def, COM_RXFRM_DSP1_BP);
        }
        /* CAN ASW interface for unit of displayed velocity for SCR */
        DsplECU_Dspl_DsplVelInMilesDrv(FId_ComDSP1DefTmp, FId_ComDSP1Def, COM_RXFRM_DSP1_BP);

        /* CAN ASW interface for fuel quantity in tank */
        DsplECU_Dspl_DsplFlTnkQnt(FId_ComDSP1DefTmp, FId_ComDSP1Def, COM_RXFRM_DSP1_BP);
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for DSP2 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if DSP2 frame is enabled */
    if( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP2_BP)) != FALSE )
    {
        /* CAN ASW interface for oil level warning threshold */
        DsplECU_Dspl_DsplHiLine_inl();

        /* CAN ASW interface for unit of displayed velocity */
        if (Com_swtDsplVelInMiles_C == 1)
        {
            DsplECU_Dspl_DsplVelInMiles(FId_ComDSP2DefTmp, FId_ComDSP2Def, COM_RXFRM_DSP2_BP);
        }
        /* CAN ASW interface for unit of displayed velocity for SCR */
        DsplECU_Dspl_DsplVelInMilesMFA(FId_ComDSP2DefTmp, FId_ComDSP2Def, COM_RXFRM_DSP2_BP);

        DsplECU_Dspl_MlgDsplUn_inl(FId_ComDSP2DefTmp, FId_ComDSP2Def, COM_RXFRM_DSP2_BP);
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for DSP3 frame signals ---------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if DSP3 frame is enabled */
    if( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP3_BP)) != FALSE )
    {
       /* CAN interface for Standing time information */
        DsplECU_Dspl_T15Off(FId_ComDSP3DefTmp, FId_ComDSP3Def, COM_RXFRM_DSP3_BP);

       /* CAN interface for wheel circumference */
        DsplECU_Dspl_WhlCirc();
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for DSP01 frame signals --------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if DSP01 frame is enabled */
    if( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP01_BP)) != FALSE )
    {
        /* CAN ASW interface for vehicle velocity */
        DsplECU_Dspl_DsplVehV(FId_ComDSP01DefTmp, FId_ComDSP01Def, COM_RXFRM_DSP01_BP);

        /* CAN ASW interface for unit of displayed velocity and driver selected unit */
        DsplECU_Dspl_DsplVelInMiles(FId_ComDSP01DefTmp, FId_ComDSP01Def, COM_RXFRM_DSP01_BP);

        /* CAN ASW interface for unit of displayed velocity for SCR */
        DsplECU_Dspl_DsplVelInMilesDrv(FId_ComDSP01DefTmp, FId_ComDSP01DefTmp, COM_RXFRM_DSP01_BP);

        /* CAN ASW interface for unit of displayed velocity for SCR */
        DsplECU_Dspl_DsplVelInMilesMFA(FId_ComDSP01DefTmp, FId_ComDSP01DefTmp, COM_RXFRM_DSP01_BP);

        /* CAN ASW interface for fuel quantity warning in tank */
        DsplECU_Dspl_DsplFlTnkWarn_inl(FId_ComDSP01DefTmp, FId_ComDSP01Def, COM_RXFRM_DSP01_BP);

        /* CAN ASW interface for indication error in ACC */
        DsplECU_Dspl_DsplACCDsplErr(FId_ComDSP01DefTmp, FId_ComDSP01Def, COM_RXFRM_DSP01_BP);
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for DSP02 frame signals --------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if DSP02 frame is enabled */
    if( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP02_BP)) != FALSE )
    {
        /* CAN interface for Standing time information */
        DsplECU_Dspl_T15Off(FId_ComDSP02DefTmp, FId_ComDSP02Def, COM_RXFRM_DSP02_BP);

        /* CAN ASW interface for fuel quantity in tank */
        DsplECU_Dspl_DsplFlTnkQnt(FId_ComDSP02DefTmp, FId_ComDSP02Def, COM_RXFRM_DSP02_BP);
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for DSP03 frame signals --------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if DSP03 frame is enabled */
    if( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP03_BP)) != FALSE )
    {
       /* CAN interface for wheel circumference */
        DsplECU_Dspl_WhlCirc();
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

    /*===========================================================================================*/
    /* --- Functions for EINH01 frame signals --------------------------------------------------- */
    /*===========================================================================================*/

    /* Check if EINH01 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_EINH01_BP) != FALSE)
    {
        /* Update the ASW message Dspl_bTransptMode for transport mode info*/
        DsplECU_Dspl_MlgDsplUn_inl(FId_ComEINH01DefTmp, FId_ComEINH01Def, COM_RXFRM_EINH01_BP);
    }
    else
    {
        /* Signal qualities are set to default values - Done during initialisation */
    }

}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * DsplECU_Dspl_DsplMlg.
 *
 * The function checks the DIA1 or DIA01 or DSP3 frame for prelimnary, final errors, and updates
 * the signal quality for mileage information, sent to ASW. The ASW messages take upon the values
 * recieved over CAN only if none of the TO,DLC,NOCom,Hwe errors are present.
 * The mileage information Dspl_lMlg will be udated with information recieved (over CAN) from
 * DsplECU(Com_lMlgDSP3) or from GateWayECU (Com_lMlgDIA) for mileage. The mileage information sent
 * by GateWayECU is given priority over the DsplECU information. In case error pattern recieved or
 * frame errors(Pleminary/final), a suitable error value will be updated.
 * Based on frame errors, the signal quality DSQ_DsplMlg will be set to
 * DSM_QUAL_DEFAULT(12), DSM_QUAL_PREMFROZEN(3),or DSM_QUAL_ALL_OK(0) levels.
 *
 * \param   DSM_DFCType, DSM_FIdType, DSM_FIdType, sint32
 * \arg     DFCTO,       FIdDefTmp,   FIdDef,      Com_MlgInfo
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void DsplECU_Dspl_DsplMlg(DSM_DFCType DFCTO, DSM_FIdType FIdDefTmp,
                          DSM_FIdType FIdDef, sint32 Com_MlgInfo)
{

    uint8 stDsplDSQ; /* status of DSQ */

    /* Never received a frame in the current driving cycle and debouncing not finished */
    if(( DSM_GetSFCErr( DSM_GetCheckStatus( DFCTO )) == DSM_FAULT_PERCENT_100 )
        &&( DSM_GetSFCDeb( DSM_GetCheckStatus( DFCTO )) < DSM_DEBOUNCE_PERCENT_100 ))
    {
        DSM_RepSignalQuality( DSQ_DsplMlg, DSM_QUAL_10 );
    }

    /* Frame received or debouncing finished */
    else
    {
        /* Set the signal quality for message Com_lMlgDIA */
        stDsplDSQ = ComCIL_SetSignalQual((uint8)COMCIL_SWTDEF_PREMFROZEN,
                                         &FIdDefTmp,
                                         &FIdDef,
                                         &DSQ_DsplMlg,
                                         (bool)((Com_MlgInfo == MAXSINT32) ||
                                                (Com_MlgInfo == MINSINT32)),
                                         NULL);
        switch (stDsplDSQ)
        {
            /* If the signal quality is O.K, then update with COM message */
            case DSM_QUAL_ALL_OK:
            {
                /* Update the Interface message for Mileage information with COM message */
                Dspl_lMlg  =  Com_MlgInfo;
                break;
            }

            case DSM_QUAL_PREMFROZEN:
            {
                /* Do nothing for freeze values */
                break;
            }

            /* If the signal quality is defective then update with the error value */
            case DSM_QUAL_DEFAULT:
            default:
            {
                /* Set the error value for Mileage information */
                Dspl_lMlg  =  (sint32)DSPL_LMLG_DFLVAL;
/*the MISRA warning occurs because Dspl_lMlg is a signed 32bit message and 0xFFFFFFFF is beyond
the valid range 0x7FFFFFFF */

                break;
            }
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * DsplECU_Dspl_DsplDate.
 *
 * The function checks the DIA1 or DIA01 or DSP3 frame for prelimnary, final errors, and updates
 * the signal quality for date information, sent to ASW. The ASW messages take upon the values
 * recieved over CAN only if none of the TO,DLC,NOCom,Hwe errors are present.
 * Based on frame errors, the signal quality DSQ_DsplDate will be set to
 * DSM_QUAL_DEFAULT(12), DSM_QUAL_PREMFROZEN(3),or DSM_QUAL_ALL_OK(0) levels.
 *
 * \param   DSM_DFCType, DSM_FIdType, DSM_FIdType
 * \arg     DFCTO,       FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void DsplECU_Dspl_DsplDate(DSM_DFCType DFCTO, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef)
{
    uint8 stSigQual;

    /* Never received a frame in the current driving cycle and debouncing not finished */
    if(( DSM_GetSFCErr( DSM_GetCheckStatus( DFCTO )) == DSM_FAULT_PERCENT_100 )
        &&( DSM_GetSFCDeb( DSM_GetCheckStatus( DFCTO )) < DSM_DEBOUNCE_PERCENT_100 ))
    {
        DSM_RepSignalQuality( DSQ_DsplDate, DSM_QUAL_10 );
    }

    /* Frame received or debouncing finished */
    else
    {
        /* Examine if there is a preliminary error (TO, DLC) or error value of DIA1 frame */
        stSigQual = ComCIL_SetSignalQual( (uint8)COMCIL_SWTDEF_PREMFROZEN,
                                          &FIdDefTmp,
                                          &FIdDef,
                                          &DSQ_DsplDate,
                                          FALSE,
                                          NULL);

        /* Set messages for ASW depending on signal quality */
        switch(stSigQual)
        {
            /* signal quality is OK - update with COM messages */
            case DSM_QUAL_ALL_OK:
            {
                /* Information about current Year */
                Dspl_tiYear   = Com_tiYear;
                /* Information about current month */
                Dspl_tiMonth  = Com_tiMonth;
                /* Information about current day */
                Dspl_tiDay    = Com_tiDay;
                /* Information about current time (x Hrs) */
                Dspl_tiHour   = Com_tiHour;
                /* Information about current time (Y Min) */
                Dspl_tiMinute = Com_tiMinute;
                /* Information about current time (Z second) */
                Dspl_tiScnd   = Com_tiScnd;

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
                Dspl_tiYear   = (uint16)DSPL_TITIME_DFLVAL;
                Dspl_tiMonth  = (uint8) DSPL_TITIME_DFLVAL;
                Dspl_tiDay    = (uint8) DSPL_TITIME_DFLVAL;
                Dspl_tiHour   = (uint8) DSPL_TITIME_DFLVAL;
                Dspl_tiMinute = (uint8) DSPL_TITIME_DFLVAL;
                Dspl_tiScnd   = (uint8) DSPL_TITIME_DFLVAL;

                break;
            }

        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * DsplECU_Dspl_OilWrnThresOfsExs_inl.
 *
 * The function provides the information pertaining to the oil level threshold exceeded information
 * Com_stTOS.1 to the application software through Dspl_bOilWrnThresOfsExs.
 *
 * \param   None
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvB_GetBit
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void DsplECU_Dspl_OilWrnThresOfsExs_inl(void)
{
    /* No additional signal quality handling is necessary here. since the Com_stTOS is freezed
       upon prelimnary error */
    Dspl_bOilWrnThresOfsExs = SrvB_GetBit(Com_stTOS, COM_STTOS_WARNTHRES_BP);
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * DsplECU_Dspl_DsplFlTnkQnt.
 *
 * The function checks the DSP1& DSP02 frame for prelimnary, final errors, and updates the signal
 * quality for fuel quantity in tank information, sent to ASW. The ASW messages take upon the values
 * recieved over CAN only if none of the TO,DLC,NOCom,Hwe errors are present and if no error pattern
 * received. Based on frame errors, the signal quality DSQ_DsplFlTnkQnt will be set to
 * COMCIL_QUAL_DEFAULT(12), COMCIL_QUAL_PREMFROZEN(3),COMCIL_QUAL_INIT(1)
 * or COMCIL_QUAL_ALL_OK(0) levels.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void DsplECU_Dspl_DsplFlTnkQnt(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of DSP1 or DSP02 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplFlTnkQnt,
                                        (bool)((Com_volFlTnkQnt==FRM_ERRVAL_S16)||
                                            (Com_stFlTnkErr != FALSE)),
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Set the Fuel quantity in tank infomation */
            Dspl_volFlTnkQnt = Com_volFlTnkQnt;
            break;
        }

        /* signal quality is preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            break;
        }
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* update the substitute value */
            Dspl_volFlTnkQnt = FL_L_MIN;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * DsplECU_Dspl_DsplFlTnkWarn_inl.
 *
 * The function checks the DSP1 or DSP01 frame for prelimnary, final errors, and updates the signal
 * quality for fuel warning information, sent to ASW. The ASW messages take upon the values
 * recieved over CAN only if none of the TO,DLC,NOCom,Hwe errors are present and if no error pattern
 * received. Based on frame errors, the signal quality DSQ_DsplFlTnk will be set to
 * DSM_QUAL_DEFAULT(12), DSM_QUAL_PREMFROZEN(3),or DSM_QUAL_ALL_OK(0) levels.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void DsplECU_Dspl_DsplFlTnkWarn_inl (DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of DSP1 or DSP01 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplFlTnk,
                                        FALSE,
                                        NULL);
    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Set the Fuel quantity in tank infomation */
            Dspl_bFlTnk = Com_stFlTnkWarn;
            break;
        }

        /* signal quality is preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* update the substitute value */
            Dspl_bFlTnk = FALSE;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * DsplECU_Dspl_DsplVehV.
 *
 * The function checks the DSP1 or DSP01 frame for prelimnary, final errors, and updates the signal
 * quality for vehicle velocity information, sent to ASW. The ASW messages take upon the values
 * recieved over CAN only if none of the TO, DLC, NOCom, Hwe errors are present and if no error
 * pattern received. Based on frame errors, the signal quality DSQ_DsplVehV will be set to
 * DSM_QUAL_DEFAULT(12), DSM_QUAL_PREMFROZEN(3),or DSM_QUAL_ALL_OK(0) levels.
 * Error pattern is not sent for DSP01 frame for vehicle velocity information, hence Com_vVehDspl
 * will never have FRM_ERRVAL_S16 value, as a result, the upation of Dspl_vVeh is not affected when
 * DSP01 frame is selected
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void DsplECU_Dspl_DsplVehV(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of DSP2 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplVehV,
                                        (bool)(Com_vVehDspl == FRM_ERRVAL_S16),
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Set the vehicle velocity infomation */
            Dspl_vVeh = Com_vVehDspl;
            break;
        }

        /* signal quality is preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* update the substitute value */
            Dspl_vVeh = VEL_MAX;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * DsplECU_Dspl_DsplVelInMiles.
 *
 * The function checks the DSP1 or DSP01 frame for prelimnary, final errors, and updates the signal
 * quality for unit of displayed velocity information, sent to ASW. The ASW messages take upon the
 * values recieved over CAN only if none of the TO, DLC, NOCom, Hwe errors are present
 * Based on frame errors, the signal quality DSQ_DsplVelInMiles will be set to
 * DSM_QUAL_DEFAULT(12), DSM_QUAL_PREMFROZEN(3),or DSM_QUAL_ALL_OK(0) levels.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void DsplECU_Dspl_DsplVelInMiles(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of DSP2 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplVelInMiles,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Set unit of displayed velocity... */
            if (Com_swtDsplVelInMiles_C == 0)
            {
                /* ...for DSP1 */
                Dspl_bVelInMiles = (uint8)SrvB_GetBit(Com_stVelInMiles, 0);
            }
            else
            {
                /* ...for DSP2 */
                Dspl_bVelInMiles = (uint8)SrvB_GetBit(Com_stVelInMiles, 1);
            }

            /* Set driver selected Car menu velocity display unit (valid only for DSP01)*/
            Dspl_bVelInMilesDrvSel = Com_stVelInMilesDrvSel;
            break;
        }

        /* signal quality is init or preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Freeze Dspl_bVelInMiles, Dspl_bVelInMilesDrvSel */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * DsplECU_Dspl_DsplVelInMilesDrv.
 *
 * The function checks the DSP1 frame for prelimnary, final errors, and updates the signal
 * quality for unit of displayed velocity information, sent to ASW. The ASW messages take upon the
 * values recieved over CAN only if none of the TO, DLC, NOCom, Hwe errors are present
 * Based on frame errors, the signal quality DSQ_DsplVelInMilesDrv will be set to
 * DSM_QUAL_DEFAULT(12), DSM_QUAL_PREMFROZEN(3),or DSM_QUAL_ALL_OK(0) levels.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void DsplECU_Dspl_DsplVelInMilesDrv(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of DSP1 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplVelInMilesDrv,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* ...for DSP1 */
            Dspl_bVelInMilesDrv = (uint8)SrvB_GetBit(Com_stVelInMiles, 0);
            break;
        }

        /* signal quality is preliminary frozen or init or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Freeze Dspl_bVelInMilesDrv */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * DsplECU_Dspl_DsplVelInMilesMFA.
 *
 * The function checks the DSP1 frame for prelimnary, final errors, and updates the signal
 * quality for unit of displayed velocity information, sent to ASW. The ASW messages take upon the
 * values recieved over CAN only if none of the TO, DLC, NOCom, Hwe errors are present
 * Based on frame errors, the signal quality DSQ_DsplVelInMilesMFA will be set to
 * DSM_QUAL_DEFAULT(12), DSM_QUAL_PREMFROZEN(3),or DSM_QUAL_ALL_OK(0) levels.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void DsplECU_Dspl_DsplVelInMilesMFA(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of DSP2 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplVelInMilesMFA,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* Signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            if( (ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_DSP2_BP)) != FALSE )
            {
                /* ...for DSP2 */
                Dspl_bVelInMilesMFA = (uint8)SrvB_GetBit(Com_stVelInMiles, 1);
            }
            else
            {
                /* ...for DSP01 */
                Dspl_bVelInMilesMFA = Com_stVelInMilesDrvSel;
            }
            break;
        }

        /* signal quality is preliminary frozen or init or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* Freeze Dspl_bVelInMilesMFA */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * DsplECU_Dspl_DsplHiLine_inl.
 *
 * The function checks the DSP2 frame for prelimnary, final errors, and updates the signal
 * quality for CrCtl highline display support information, sent to ASW. The ASW messages take
 * upon the values recieved over CAN only if none of the TO, DLC, NOCom, Hwe errors are present
 * Based on frame errors, the signal quality DSQ_DsplHiLine will be set to
 * DSM_QUAL_DEFAULT(12), DSM_QUAL_PREMFROZEN(3),or DSM_QUAL_ALL_OK(0) levels.
 *
 * \param   None
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static inline void DsplECU_Dspl_DsplHiLine_inl(void)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of DSP2 frame */
    stSigQual = ComCIL_RepSignalQuality(COM_RXFRM_DSP2_BP,
                                        BusDiag_bTDiagStrt,
                                        &FId_ComDSP2DefTmp,
                                        &FId_ComDSP2Def,
                                        &DSQ_DsplHiLine,
                                        FALSE,
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* CrCtl highline display is supported */
            Dspl_bCrCtlVelPrs = Com_stDsplHiLine ;

            break;
        }

        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze Dspl_bCrCtlVelPrs */
            break;
        }

        /* signal quality is defect or init - set default values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze Dspl_bCrCtlVelPrs */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
/**
 ***************************************************************************************************
 * DsplECU_Dspl_T15Off.
 *
 * The function checks the DSP3 or DSP02 frame for prelimnary, final errors, and updates the signal
 * quality for Standing time information, sent to ASW. The ASW messages take upon the values
 * recieved over CAN only if none of the TO, DLC, NOCom, Hwe errors are present and if no error
 * pattern received. Based on frame errors, the signal quality DSQ_DsplT15Off will be set to
 * COMCIL_QUAL_DEFAULT(12), COMCIL_QUAL_PREMFROZEN(3),COMCIL_QUAL_INIT(1)
 * or COMCIL_QUAL_OK(0) levels.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void DsplECU_Dspl_T15Off(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT) or error value of DSP3 and DSP02 frame */
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplT15Off,
                                        (bool)(FALSE),
                                        NULL);

    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Set ASW message With COM message */
            Dspl_tiT15Off = Com_tiT15Off;
            Dspl_bT15OffRst = Com_stT15Off;
            break;
        }

        /* signal quality is preliminary frozen or defect - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {   /*do nothing freeze Dspl_tiT15Off */
            break;
        }
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* update the substitute value */
            Dspl_tiT15Off = TIME_S_ZERO;
            Dspl_bT15OffRst = FALSE;
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * DsplECU_Dspl_WhlCirc.
 *
 * The function sets the value from the Frm to the Dspl message for the ASW, no DSQ has
 * to be set
 *
 * \param   none
 * \arg     none
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void DsplECU_Dspl_WhlCirc()
{
    /* if a value has been written on the Com message, set learned Bit to TRUE */
    if (Com_lWhlCirc > 0)
    {
        Dspl_bWhlCircLrn = TRUE;
    }

    /* check for learned bit or application parameter */
    if ((Com_swtWhlCircSel_C != 0) || (Dspl_bWhlCircLrn == FALSE))
    {
        /* set ASW message with application parameter */
        Dspl_lWhlCirc = Com_lWhlCirc_C;
    }
    else
    {
        /* Set ASW message With COM message */
        Dspl_lWhlCirc = Com_lWhlCirc;
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * DsplECU_Dspl_MlgDsplUn_inl
 * Checks if frame/hardware errors present and updates the application software message with the
 * appropriate values. In case if no errors present, the application software message take upon
 * the values sent over CAN. Also reports signal quality DSQ_DsplMlgDsplUn based on the error
 * conditions.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 ***************************************************************************************************
 */

static inline void DsplECU_Dspl_MlgDsplUn_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value*/
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplMlgDsplUn,
                                        FALSE,
                                        NULL);
    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Tracking system signals  */
            Dspl_bMlgDsplUn = (Com_stMlgDsplUn != 0);
            break;
        }
        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }
        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze values */
            break;
        }
    }
}

/**
 ***************************************************************************************************
 * DsplECU_Dspl_DsplACCDsplErr
 *
 * The function checks the DSP01 frame for preliminary, final errors, and updates the signal
 * quality for indication error in ACC, sent to ASW. The ASW messages take upon the values
 * received over CAN only if none of the TO, DLC, NOCom, Hwe errors are present and if no error
 * pattern is received. Based on frame errors, the signal quality DSQ_DsplT15Off will be set to
 * COMCIL_QUAL_DEFAULT(12), COMCIL_QUAL_PREMFROZEN(3),COMCIL_QUAL_INIT(1)
 * or COMCIL_QUAL_OK(0) levels.
 *
 * \param   DSM_FIdType, DSM_FIdType
 * \arg     FIdDefTmp,   FIdDef
 * \return  void
 * \retval  None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static void DsplECU_Dspl_DsplACCDsplErr(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)
{
    uint8 stSigQual;

    /* Examine if there is a preliminary error (TO, DLC, CNT, CS) or error value*/
    stSigQual = ComCIL_RepSignalQuality(FrmBitIdx,
                                        BusDiag_bTDiagStrt,
                                        &FIdDefTmp,
                                        &FIdDef,
                                        &DSQ_DsplACCDsplErr,
                                        FALSE,
                                        NULL);
    /* Set messages for ASW depending on signal quality */
    switch(stSigQual)
    {
        /* signal quality is OK - update with COM messages */
        case COMCIL_QUAL_OK:
        {
            /* Tracking system signals  */
            Dspl_stACCDsplErr = (Com_stACCDsplErr != 0);
            break;
        }
        /* signal quality is preliminary frozen - freeze values */
        case COMCIL_QUAL_PREMFROZEN:
        {
            /* do nothing freeze values */
            break;
        }
        /* signal quality is defect - set defect values */
        case COMCIL_QUAL_INIT:
        case COMCIL_QUAL_DEFAULT:
        default:
        {
            /* do nothing freeze values */
            break;
        }
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END
