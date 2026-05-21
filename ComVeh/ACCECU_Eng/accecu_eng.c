/*<RBHead>
 **************************************************************************
 *                                                                        *
 *                       ROBERT BOSCH GMBH                                * 
 *                           STUTTGART                                    *
 *                                                                        *
 *           Alle Rechte vorbehalten - All rights reserved                *
 *                                                                        *
 **************************************************************************
 
 **************************************************************************
 *     Administrative Information (automatically filled in by eASEE)      *
 **************************************************************************
 *  
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 **************************************************************************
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
 **************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 **************************************************************************
 * List Of Changes
 *
 * $History$
 ***************************************************************************************************
 </RBHead>*/
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* global types */
#include "common.h"

/* module interface */
#include "accecu_eng_inf.h"
#include "accecu_eng_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * ACCECU_Eng_Proc_Ini.
 *
 * Initialisation of ACC1 frame messages which are sent over CAN.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void ACCECU_Eng_Proc_Ini(void)
{
    /* Initialise the ACC1 frame messages */
    initValueRAM(0, &Com_stACCDecDemTx);
    initValueRAM((sint16)ACC_ZERO, &Com_aACCDecDemTx);
    initValueRAM((sint16)ACC_ZERO, &Com_aACCGbxDesTx);
    initValueRAM(0, &Com_stACCESPInflTx);

    /* Initialise the MT1 frame messages */
    initValueRAM(0, &Com_stGearInfoMT1);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * ACCECU_Eng_Proc
 *
 * This is a 20msec process, which updates the ACC1 frame messages which are sent over CAN.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_GetFrmEna
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void ACCECU_Eng_Proc(void)
{

    /* Check if CAN version V4x is selected */
    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)

    uint8 stACC1Sel;  /* variable to hold the status of the ACC message */

    if (ComCIL_GetFrmEna(Com_stFrmTxEna, COM_TXFRM_ACC1_TX_BP))
    {
        /* Get the type of ACC selected. GRA or GRA+
           Com_stACC1Sel_mp:  0 ACC1 Frame is not sent.
                              1 ACC1 Frame is sent with Init-Values
                              2 ACC1 Frame is sent with Break informations */
        stACC1Sel    = ACCECU_Eng_stACC1Sel_inl();
        /* update the measurement point */
        Com_stACC1Sel_mp    = stACC1Sel;
        /* Check the type of GRA selected */
        if (stACC1Sel == ACCECU_ENG_TXACCGRAPLUS)
        {
            /* Get Release demand information */
            Com_stACCDecDemTx   = ACCECU_Eng_stACCDecDemTx_inl();
            /* Get the ACC deceleration demand */
            Com_aACCDecDemTx    = ACCECU_Eng_aACCDecDemTx_inl();
            /* Get the ACC desired gearbox demand */
            Com_aACCGbxDesTx    = ACCECU_Eng_aACCGbxDesTx_inl();
            /* ESP-Influence information */
            Com_stACCESPInflTx  = ACCECU_Eng_stACCESPInflTx_inl();
        }
        else if (stACC1Sel == ACCECU_ENG_TXACCGRA)
        {
            Com_stACCDecDemTx   = 0;
            Com_aACCDecDemTx    = ACC_ZERO;
            Com_aACCGbxDesTx    = ACC_ZERO;
            Com_stACCESPInflTx  = 0;
        }
        else
        {
            /* Init values - ACCECU_ENG_TXACCDISBL, ACC1 frame not sent */
        }
    }
    /* load value for CAN frame MT1 */
    if (ComCIL_GetFrmEna(Com_stFrmTxEna, COM_TXFRM_MT1_BP))
    {
        Com_stGearInfoMT1 = ACCECU_Eng_stGearInfoMT1_inl();
    }

    /* Check if CAN version V6x is selected */
    #elif ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
    /* load value for CAN frame TSK05 */
    if (ComCIL_GetFrmEna(Com_stFrmTxEna, COM_TXFRM_TSK05_BP))
    {
        /* ESP-Influence information */
        Com_stACCESPInflTx = ACCECU_Eng_stACCESPInflTx_inl();
    }
    #endif
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * ACCECU_Eng_stACC1Sel_inl
 *
 * This function returns the type of ACC1 selected, GRA or GRA+.
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  ACCECU_ENG_TXACCDISBL   :0 ACC1 Frame is not sent(but may be recieved).
 *          ACCECU_ENG_TXACCGRA     :1 ACC1 Frame is sent with Init-Values
 *          ACCECU_ENG_TXACCGRAPLUS :2 ACC1 Frame is sent with Break informations
 * \seealso
 ***************************************************************************************************
 */

static inline uint8 ACCECU_Eng_stACC1Sel_inl(void)
{
    uint8 stACC1SelTmp;

    if (ComCIL_GetFrmEna(Com_stFrmTxEna, (uint8)COM_TXFRM_ACC1_TX_BP))
    {
        if(CoVMD_swtCCSel == 0)
        {
            /* GRA not selected. ACC1 frame sent with init values */
            stACC1SelTmp = (uint8)ACCECU_ENG_TXACCGRA;
        }
        else if(CoVMD_swtCCSel == (uint8)COVMD_CRCTL)
        {
            /* GRA is selected, ACC1 Frame is sent with Break informations */
            stACC1SelTmp = (uint8)ACCECU_ENG_TXACCGRAPLUS;
        }
        else
        {
            /* ACC1 frame not sent */
            stACC1SelTmp = ACCECU_ENG_TXACCDISBL;
        }
    }
    else
    {
        /* ACC1 frame not sent */
        stACC1SelTmp = (uint8)ACCECU_ENG_TXACCDISBL;
    }
    /* Return type of ACC1 selected, GRA or GRA+ */
    return (stACC1SelTmp);
}


/**
 ***************************************************************************************************
 * ACCECU_Eng_stACCDecDemTx_inl
 *
 * This function returns the Release demand information.
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  0                    : if Com_stACC1Sel_mp = 1 (Init-Values).
 *          MoF_stDemEnBrkDemRls.1   : if Com_stACC1Sel_mp = 2 (Break informations)
 * \seealso
 ***************************************************************************************************
 */

static inline uint8 ACCECU_Eng_stACCDecDemTx_inl(void)
{
    uint8 stACCDecDemTx;
    /* Release demand information */
    stACCDecDemTx = (uint8)SrvB_GetBit(MoF_stDemEnBrkDemRls, COM_DEMENBRKDEMRLS_BP);
    /* Return Release demand information */
    return (stACCDecDemTx);
}

/**
 ***************************************************************************************************
 * ACCECU_Eng_aACCDecDemTx_inl
 *
 * This function returns the ACC deceleration demand.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  ACC_ZERO          : if Com_stACC1Sel_mp = 1 (Init-Values).
 *          ACCI_aSetBrkDem   : if Com_stACC1Sel_mp = 2 (Break informations)
 * \seealso
 ***************************************************************************************************
 */

static inline sint16 ACCECU_Eng_aACCDecDemTx_inl(void)
{
    /* Return Release demand information */
    return (ACCI_aSetBrkDem);
}

/**
 ***************************************************************************************************
 * ACCECU_Eng_aACCGbxDesTx_inl
 *
 * This function returns the ACC desired gearbox demand.
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  ACC_ZERO          : if Com_stACC1Sel_mp = 1 (Init-Values).
 *          ACCI_aGbxSet      : if Com_stACC1Sel_mp = 2 (Break informations)
 * \seealso
 ***************************************************************************************************
 */

static inline sint16 ACCECU_Eng_aACCGbxDesTx_inl(void)
{
    /* Return Release demand information */
    return (ACCI_aGbxSet);
}

/**
 ***************************************************************************************************
 * ACCECU_Eng_stACCESPInflTx_inl
 *
 * This function returns the ESP-Influence information.
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  0                    : if Com_stACC1Sel_mp = 1 (Init-Values).
 *          ACCI_stActESP        : if Com_stACC1Sel_mp = 2 (Break informations)
 * \seealso
 ***************************************************************************************************
 */

static inline uint8 ACCECU_Eng_stACCESPInflTx_inl(void)
{
    /* Return ESP-Influence information */
    return (ACCI_stActESP != FALSE);
}


/**
 ***************************************************************************************************
 * ACCECU_Eng_stGearInfoMT1_inl
 *
 * This function returns the gear information. Gear0=0, gear1=1, max gear=2, rev gear=3, others=7
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  0                   : No gear selected. Open powertrain.
 *          1                   : Gear 1
 *          2                   : Max gear available ( means => Com_numGearMax_C)
 *          3                   : Reverse gear
 *          7                   : Every other state
 * \seealso
 ***************************************************************************************************
 */

static inline uint8 ACCECU_Eng_stGearInfoMT1_inl(void)
{
    uint8 stGearInfoMT1;  /* variable to hold the gear info of the MT1 message */
    uint8 indexGearInfo;  /* index in the lookup table */

    const uint8 Com_swtGearInfo_au8[] =
    {
        REVGEAR1,   3,
        GEAR1,      1,
        GEAR0,      0,
    };

    /* Check for switch for Gear Info of MT1 is TRUE */
    if(Com_swtGearInfoMT1_C != FALSE)
    {
        if (Tra_numGear < Com_numGearMax_C)
        {
            /* Use the lookup table to find the gear info */
            stGearInfoMT1 = 7;  /* if not found in the lookup table set value to unknown */
            indexGearInfo = 0;
            while ( indexGearInfo < (uint8)sizeof(Com_swtGearInfo_au8))
            {
                if (Com_swtGearInfo_au8[indexGearInfo] == Tra_numGear)
                {
                    stGearInfoMT1 = Com_swtGearInfo_au8[indexGearInfo + 1];
                    break;
                }
                indexGearInfo +=2;
            }
            /* Point in program addressed by the break above */
        }
        else    /* if max gear lever */
        {
            stGearInfoMT1 = 2;
        }

    }
    else
    {
        stGearInfoMT1 = ACCI_stGearInfoMT1;
    }

    return (stGearInfoMT1);

}


